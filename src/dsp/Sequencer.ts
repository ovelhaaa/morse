import {
  Clock,
  clockAdvanceSample,
  clockHandleStepWrap,
  clockReset,
  clockRestartPattern,
  clockSetBpm,
  clockSetDivisionIndex,
  clockSetLength,
  clockSetMusicalPosition,
  clockSetSwing,
} from './Clock';
import {
  ChainMode,
  ChainModeId,
  DivisionId,
  EnvelopeShapeId,
  MAX_STEPS,
  PackedPattern,
  PatternBankId,
  StereoModeId,
  Step,
  chainModeToId,
  clamp,
  copyPackedPattern,
  createPackedPattern,
  divisionToIndex,
  idToChainMode,
  packStepsInto,
} from './DspTypes';
import {
  PreparedPattern,
  createPreparedPattern,
  preparePatternEnvelopes,
} from './Envelope';
import { normalizePackedPattern } from './PatternEngine';
import { StereoEngine, evaluatePreparedStereoEnvelopes } from './StereoEngine';

/**
 * Sample-accurate dual-bank (A/B) rhythmic sequencer with pattern chaining,
 * quantized bank switching, and stereo envelope generation.
 */
export class Sequencer {
  public readonly clock: Clock;
  public readonly stereo: StereoEngine;

  /** @internal Fixed-size pre-allocated pattern banks (Bank A: L/R, Bank B: L/R) */
  public readonly _bankAL: PackedPattern = createPackedPattern();
  public readonly _bankAR: PackedPattern = createPackedPattern();
  public readonly _bankBL: PackedPattern = createPackedPattern();
  public readonly _bankBR: PackedPattern = createPackedPattern();

  /** @internal E04: Pre-allocated prepared per-step envelope caches (zero RT alloc) */
  public readonly _prepAL: PreparedPattern = createPreparedPattern();
  public readonly _prepAR: PreparedPattern = createPreparedPattern();
  public readonly _prepBL: PreparedPattern = createPreparedPattern();
  public readonly _prepBR: PreparedPattern = createPreparedPattern();
  public _preparedTimingRev = -1;
  public _preparedDirty = true;

  public _playingBank: 0 | 1 = 0; // 0 = A, 1 = B
  public _pendingBank: -1 | 0 | 1 = -1;
  public _chainModeId: ChainModeId = ChainModeId.A;
  public _chainPosition = 0;
  public _chainLength = 1;
  public _chainSeq0: 0 | 1 = 0;
  public _chainSeq1: 0 | 1 = 0;
  public _chainSeq2: 0 | 1 = 0;
  public _chainSeq3: 0 | 1 = 0;
  public _quantizeBankSwitch = true;

  public _globalGate = 0.75;
  public _attackSec = 0.002;
  public _releaseSec = 0.004;
  public _shape: EnvelopeShapeId = EnvelopeShapeId.Smooth;

  constructor(sampleRate = 48000) {
    this.clock = new Clock(sampleRate, 120, '1/16', 16, 0.5);
    this.stereo = new StereoEngine();
    sequencerEnsurePrepared(this);
  }

  public setSampleRate(sampleRate: number): void {
    this.clock.setSampleRate(sampleRate);
    this._preparedDirty = true;
  }

  public setBpm(bpm: number): void {
    clockSetBpm(this.clock, bpm);
  }

  public setDivisionIndex(divisionIndex: number): void {
    clockSetDivisionIndex(this.clock, divisionIndex);
  }

  public setDivision(division: DivisionId): void {
    clockSetDivisionIndex(this.clock, divisionToIndex(division));
  }

  public setLength(length: number): void {
    sequencerSetLength(this, length);
  }

  public setSwing(swing: number): void {
    clockSetSwing(this.clock, swing);
  }

  public setGlobalGate(gate: number): void {
    const next = clamp(gate, 0.01, 1.0);
    if (next !== this._globalGate) {
      this._globalGate = next;
      this._preparedDirty = true;
    }
  }

  public setAttackMs(ms: number): void {
    const next = clamp(ms, 0.1, 150.0) * 0.001;
    if (next !== this._attackSec) {
      this._attackSec = next;
      this._preparedDirty = true;
    }
  }

  public setReleaseMs(ms: number): void {
    const next = clamp(ms, 0.1, 250.0) * 0.001;
    if (next !== this._releaseSec) {
      this._releaseSec = next;
      this._preparedDirty = true;
    }
  }

  public setShape(shape: EnvelopeShapeId): void {
    this._shape = shape;
  }

  public setStereoMode(mode: StereoModeId): void {
    this.stereo._mode = mode;
  }

  public setStereoOffset(offset: number): void {
    this.stereo._offsetSteps = Math.round(clamp(offset, 0, MAX_STEPS - 1));
  }

  public setChainModeId(modeId: ChainModeId): void {
    sequencerSetChainModeId(this, modeId);
  }

  public setChainMode(mode: ChainMode): void {
    sequencerSetChainModeId(this, chainModeToId(mode));
  }

  public getChainModeId(): ChainModeId {
    return this._chainModeId;
  }

  public getChainMode(): ChainMode {
    return idToChainMode(this._chainModeId);
  }

  public getChainPosition(): number {
    return this._chainPosition;
  }

  public resetChain(): void {
    this._chainPosition = 0;
    this._playingBank = this._chainSeq0;
    this._pendingBank = -1;
  }

  public setQuantizeBankSwitch(quantize: boolean): void {
    this._quantizeBankSwitch = quantize;
  }

  public requestBankSwitchId(bankIdx: 0 | 1, forceImmediate = false): void {
    sequencerRequestBankSwitchId(this, bankIdx, forceImmediate);
  }

  public requestBankSwitch(bank: PatternBankId, forceImmediate = false): void {
    sequencerRequestBankSwitchId(this, bank === 'B' ? 1 : 0, forceImmediate);
  }

  public getPlayingBankId(): 0 | 1 {
    return this._playingBank;
  }

  public getPendingBankId(): -1 | 0 | 1 {
    return this._pendingBank;
  }

  public getPlayingBank(): PatternBankId {
    return this._playingBank === 0 ? 'A' : 'B';
  }

  public getPendingBank(): PatternBankId | null {
    if (this._pendingBank === -1) return null;
    return this._pendingBank === 0 ? 'A' : 'B';
  }

  public getBankPatternById(bankIdx: 0 | 1, channelIdx: 0 | 1): PackedPattern {
    if (bankIdx === 0) {
      return channelIdx === 0 ? this._bankAL : this._bankAR;
    }
    return channelIdx === 0 ? this._bankBL : this._bankBR;
  }

  public getBankPattern(bank: PatternBankId, channel: 'L' | 'R'): PackedPattern {
    return this.getBankPatternById(bank === 'B' ? 1 : 0, channel === 'R' ? 1 : 0);
  }

  public setBankSteps(
    bank: PatternBankId,
    channel: 'L' | 'R',
    steps: readonly Step[]
  ): void {
    const dst = this.getBankPattern(bank, channel);
    packStepsInto(steps, dst);
    normalizePackedPattern(dst, this.clock._length);
    this._preparedDirty = true;
  }

  public setBankPackedById(
    bankIdx: 0 | 1,
    channelIdx: 0 | 1,
    src: PackedPattern
  ): void {
    sequencerSetBankPackedById(this, bankIdx, channelIdx, src);
  }

  public setBankPacked(
    bank: PatternBankId,
    channel: 'L' | 'R',
    src: PackedPattern
  ): void {
    sequencerSetBankPackedById(this, bank === 'B' ? 1 : 0, channel === 'R' ? 1 : 0, src);
  }

  public reset(): void {
    sequencerReset(this);
  }

  public restartPattern(): void {
    clockRestartPattern(this.clock);
  }

  public evaluateCurrentSample(outEnvelopes: Float32Array): void {
    sequencerEnsurePrepared(this);
    sequencerEvaluateCurrentSample(this, outEnvelopes);
  }

  public advanceSample(): boolean {
    return sequencerAdvanceSample(this);
  }
}

export function sequencerEnsurePrepared(seq: Sequencer): void {
  const clk = seq.clock;
  if (!seq._preparedDirty && seq._preparedTimingRev === clk._timingRevision) {
    return;
  }
  const len = clk._length;
  const nom = clk._nominalStepSec;
  const even = clk._evenStepSec;
  const odd = clk._oddStepSec;
  const gate = seq._globalGate;
  const att = seq._attackSec;
  const rel = seq._releaseSec;

  preparePatternEnvelopes(seq._prepAL, seq._bankAL, len, nom, even, odd, gate, att, rel);
  preparePatternEnvelopes(seq._prepAR, seq._bankAR, len, nom, even, odd, gate, att, rel);
  preparePatternEnvelopes(seq._prepBL, seq._bankBL, len, nom, even, odd, gate, att, rel);
  preparePatternEnvelopes(seq._prepBR, seq._bankBR, len, nom, even, odd, gate, att, rel);

  seq._preparedTimingRev = clk._timingRevision;
  seq._preparedDirty = false;
}

function getSequencerChainBankAt(seq: Sequencer, pos: number): 0 | 1 {
  if (pos === 0) return seq._chainSeq0;
  if (pos === 1) return seq._chainSeq1;
  if (pos === 2) return seq._chainSeq2;
  return seq._chainSeq3;
}

function alignSequencerChainPosition(seq: Sequencer, bank: 0 | 1): void {
  if (seq._chainLength <= 1) return;
  for (let i = 0; i < seq._chainLength; i++) {
    if (getSequencerChainBankAt(seq, i) === bank) {
      seq._chainPosition = i;
      return;
    }
  }
}

export function sequencerSetLength(seq: Sequencer, length: number): void {
  const safeLen = Math.round(clamp(length, 1, MAX_STEPS));
  if (safeLen === seq.clock._length) return;
  clockSetLength(seq.clock, safeLen);
  normalizePackedPattern(seq._bankAL, safeLen);
  normalizePackedPattern(seq._bankAR, safeLen);
  normalizePackedPattern(seq._bankBL, safeLen);
  normalizePackedPattern(seq._bankBR, safeLen);
  seq._preparedDirty = true;
}

export function sequencerSetChainModeId(seq: Sequencer, modeId: ChainModeId): void {
  const safeId = (modeId | 0) as ChainModeId;
  if (safeId === seq._chainModeId) return;
  seq._chainModeId = safeId;
  seq._chainPosition = 0;

  if (safeId === ChainModeId.A) {
    seq._chainLength = 1;
    seq._chainSeq0 = 0;
    seq._chainSeq1 = 0;
    seq._chainSeq2 = 0;
    seq._chainSeq3 = 0;
    sequencerRequestBankSwitchId(seq, 0, false);
  } else if (safeId === ChainModeId.B) {
    seq._chainLength = 1;
    seq._chainSeq0 = 1;
    seq._chainSeq1 = 1;
    seq._chainSeq2 = 1;
    seq._chainSeq3 = 1;
    sequencerRequestBankSwitchId(seq, 1, false);
  } else if (safeId === ChainModeId.AB) {
    seq._chainLength = 2;
    seq._chainSeq0 = 0;
    seq._chainSeq1 = 1;
    seq._chainSeq2 = 0;
    seq._chainSeq3 = 1;
    seq._playingBank = 0;
    seq._pendingBank = -1;
  } else if (safeId === ChainModeId.AABB) {
    seq._chainLength = 4;
    seq._chainSeq0 = 0;
    seq._chainSeq1 = 0;
    seq._chainSeq2 = 1;
    seq._chainSeq3 = 1;
    seq._playingBank = 0;
    seq._pendingBank = -1;
  } else if (safeId === ChainModeId.AAAB) {
    seq._chainLength = 4;
    seq._chainSeq0 = 0;
    seq._chainSeq1 = 0;
    seq._chainSeq2 = 0;
    seq._chainSeq3 = 1;
    seq._playingBank = 0;
    seq._pendingBank = -1;
  } else if (safeId === ChainModeId.ABBA) {
    seq._chainLength = 4;
    seq._chainSeq0 = 0;
    seq._chainSeq1 = 1;
    seq._chainSeq2 = 1;
    seq._chainSeq3 = 0;
    seq._playingBank = 0;
    seq._pendingBank = -1;
  }
}

export function sequencerRequestBankSwitchId(
  seq: Sequencer,
  bankIdx: 0 | 1,
  forceImmediate: boolean
): void {
  const target: 0 | 1 = bankIdx === 1 ? 1 : 0;
  if (forceImmediate || !seq._quantizeBankSwitch) {
    seq._playingBank = target;
    seq._pendingBank = -1;
    alignSequencerChainPosition(seq, target);
  } else if (target !== seq._playingBank) {
    seq._pendingBank = target;
  } else {
    seq._pendingBank = -1;
  }
}

export function sequencerSetBankPackedById(
  seq: Sequencer,
  bankIdx: 0 | 1,
  channelIdx: 0 | 1,
  src: PackedPattern
): void {
  const dst =
    bankIdx === 0
      ? channelIdx === 0
        ? seq._bankAL
        : seq._bankAR
      : channelIdx === 0
        ? seq._bankBL
        : seq._bankBR;
  copyPackedPattern(src, dst);
  normalizePackedPattern(dst, seq.clock._length);
  seq._preparedDirty = true;
}

export function sequencerReset(seq: Sequencer): void {
  clockReset(seq.clock);
  seq._chainPosition = 0;
  seq._playingBank = seq._chainSeq0;
  seq._pendingBank = -1;
}

export function sequencerSetMusicalPosition(
  seq: Sequencer,
  stepIndex: number,
  stepSampleCursor: number,
  cycleCount: number,
  playingBankId: number,
  chainPosition: number
): void {
  clockSetMusicalPosition(seq.clock, stepIndex, stepSampleCursor, cycleCount);
  const chainLen = seq._chainLength > 0 ? seq._chainLength : 1;
  let safePos = chainPosition | 0;
  if (safePos < 0) safePos = 0;
  if (safePos >= chainLen) safePos = safePos % chainLen;
  seq._chainPosition = safePos;
  if (playingBankId === 0 || playingBankId === 1) {
    seq._playingBank = playingBankId;
  } else {
    seq._playingBank = getSequencerChainBankAt(seq, safePos);
  }
  seq._pendingBank = -1;
}

export function sequencerEvaluateCurrentSample(
  seq: Sequencer,
  outEnvelopes: Float32Array
): void {
  const isBankA = seq._playingBank === 0;
  const prepL = isBankA ? seq._prepAL : seq._prepBL;
  const prepR = isBankA ? seq._prepAR : seq._prepBR;
  const patL = isBankA ? seq._bankAL : seq._bankBL;
  const clk = seq.clock;
  const stepIdx = clk._currentStep;
  const localTime = clk._stepSampleCursor / clk._sampleRate;

  evaluatePreparedStereoEnvelopes(
    seq.stereo._mode,
    seq.stereo._offsetSteps,
    outEnvelopes,
    prepL,
    prepR,
    patL,
    stepIdx,
    clk._length,
    localTime,
    clk._currentStepDurSec,
    seq._globalGate,
    seq._attackSec,
    seq._releaseSec,
    seq._shape
  );
}

export function sequencerHandleStepWrap(seq: Sequencer): boolean {
  const wrapped = clockHandleStepWrap(seq.clock);
  if (wrapped) {
    if (seq._pendingBank !== -1) {
      seq._playingBank = seq._pendingBank;
      seq._pendingBank = -1;
      alignSequencerChainPosition(seq, seq._playingBank);
    } else if (seq._chainLength > 1) {
      const nextPos = seq._chainPosition + 1;
      seq._chainPosition = nextPos >= seq._chainLength ? 0 : nextPos;
      seq._playingBank = getSequencerChainBankAt(seq, seq._chainPosition);
    }
  }
  return wrapped;
}

export function sequencerAdvanceSample(seq: Sequencer): boolean {
  const wrapped = clockAdvanceSample(seq.clock);
  if (wrapped) {
    if (seq._pendingBank !== -1) {
      seq._playingBank = seq._pendingBank;
      seq._pendingBank = -1;
      alignSequencerChainPosition(seq, seq._playingBank);
    } else if (seq._chainLength > 1) {
      const nextPos = seq._chainPosition + 1;
      seq._chainPosition = nextPos >= seq._chainLength ? 0 : nextPos;
      seq._playingBank = getSequencerChainBankAt(seq, seq._chainPosition);
    }
  }
  return wrapped;
}
