import {
  ChainModeId,
  DspParameters,
  EnvelopeShapeId,
  MAX_STEPS,
  MeteringModeId,
  PackedPattern,
  PatternBankId,
  Step,
  StereoModeId,
  TransportState,
  TransportStateId,
  chainModeToId,
  clamp,
  dbToLinear,
  divisionToIndex,
  idToTransportState,
  shapeToId,
  stereoModeToId,
} from './DspTypes';
import {
  clockGetCycleProgress,
  clockGetStepPhase,
  clockRestartPattern,
  clockSetBpm,
  clockSetDivisionIndex,
  clockSetSwing,
} from './Clock';
import {
  PREPARED_MODE_MUTED,
  PREPARED_MODE_STANDALONE,
  PREPARED_MODE_TIE_END,
  PREPARED_MODE_TIE_MID,
  PREPARED_MODE_TIE_START,
  evaluateStepEnvelope,
} from './Envelope';
import {
  GainSmoother,
  setGainSmootherTarget,
  snapGainSmoother,
} from './GainSmoother';
import {
  Sequencer,
  sequencerEnsurePrepared,
  sequencerHandleStepWrap,
  sequencerRequestBankSwitchId,
  sequencerReset,
  sequencerSetBankPackedById,
  sequencerSetChainModeId,
  sequencerSetLength,
  sequencerSetMusicalPosition,
} from './Sequencer';

export const SCOPE_SIZE = 128;

export interface MutableTelemetryBuffer {
  stepIndex: number;
  stepPhase: number;
  cycleProgress: number;
  playingBank: PatternBankId;
  pendingBank: PatternBankId | null;
  chainPosition: number;
  cycleCount: number;
  transportState: TransportState;
  inPeakL: number;
  inPeakR: number;
  inRmsL: number;
  inRmsR: number;
  outPeakL: number;
  outPeakR: number;
  outRmsL: number;
  outRmsR: number;
  envL: number;
  envR: number;
}

export function createMutableTelemetryBuffer(): MutableTelemetryBuffer {
  return {
    stepIndex: 0,
    stepPhase: 0,
    cycleProgress: 0,
    playingBank: 'A',
    pendingBank: null,
    chainPosition: 0,
    cycleCount: 0,
    transportState: 'stopped',
    inPeakL: 0,
    inPeakR: 0,
    inRmsL: 0,
    inRmsR: 0,
    outPeakL: 0,
    outPeakR: 0,
    outRmsL: 0,
    outRmsR: 0,
    envL: 0,
    envR: 0,
  };
}

/**
 * Complete MORSE real-time stereo DSP processor.
 * Framework-agnostic, zero-allocation inside processBlock(), C++/WASM portable.
 *
 * Processing equation per channel:
 *   envelopeGain = (1 - depth) + depth * envelope
 *   wet          = input * envelopeGain
 *   processed    = ((1 - mix) * input + mix * wet) * outputGain
 *   output       = (1 - activeMix) * input + activeMix * processed
 *
 * Linear dry/wet interpolation is strictly used because dry and wet signals are phase-correlated.
 * No hidden compression, saturation, or limiting is placed in the signal path.
 */
export class MorseProcessor {
  public readonly sequencer: Sequencer;

  /** @internal Direct fields for zero-dispatch free-function DSP helpers */
  public _sampleRate: number;
  public _transportStateId: TransportStateId = TransportStateId.Stopped;
  public _bypass = false;
  public _monoToStereo = false;
  public _meteringEnabled = true;
  public _meteringMode: MeteringModeId = MeteringModeId.FullWithScope;

  // Per-sample parameter smoothers (click-free automation)
  public readonly _depthSmoother: GainSmoother;
  public readonly _mixSmoother: GainSmoother;
  public readonly _outputGainSmoother: GainSmoother;
  public readonly _activeMixSmoother: GainSmoother;
  public readonly _panicMuteSmoother: GainSmoother;

  // Pre-allocated scratch buffers (zero heap allocation in processBlock)
  public readonly _envScratch = new Float32Array(2);
  public _lastEnvL = 0;
  public _lastEnvR = 0;

  // Metering accumulators (reset after each telemetry pull)
  public _inPeakL = 0;
  public _inPeakR = 0;
  public _inSumSqL = 0;
  public _inSumSqR = 0;
  public _outPeakL = 0;
  public _outPeakR = 0;
  public _outSumSqL = 0;
  public _outSumSqR = 0;
  public _meterSampleCount = 0;

  // Pre-allocated output waveform scope snapshot
  public readonly _scopeL = new Float32Array(SCOPE_SIZE);
  public readonly _scopeR = new Float32Array(SCOPE_SIZE);
  public _scopeWritePos = 0;
  public _scopeDecimCounter = 0;
  public _scopeDecimFactor = 8;

  constructor(sampleRate = 48000) {
    this._sampleRate = clamp(sampleRate, 8000, 384000);
    this.sequencer = new Sequencer(this._sampleRate);

    this._depthSmoother = new GainSmoother(1.0, 5.0, this._sampleRate);
    this._mixSmoother = new GainSmoother(1.0, 5.0, this._sampleRate);
    this._outputGainSmoother = new GainSmoother(1.0, 5.0, this._sampleRate);
    this._activeMixSmoother = new GainSmoother(0.0, 8.0, this._sampleRate);
    this._panicMuteSmoother = new GainSmoother(1.0, 3.0, this._sampleRate);

    this._scopeDecimFactor = Math.max(1, Math.round(this._sampleRate / 6000));
  }

  public setSampleRate(sampleRate: number): void {
    const sr = clamp(sampleRate, 8000, 384000);
    if (sr === this._sampleRate) return;
    this._sampleRate = sr;
    this.sequencer.setSampleRate(sr);
    this._depthSmoother.setSampleRate(sr);
    this._mixSmoother.setSampleRate(sr);
    this._outputGainSmoother.setSampleRate(sr);
    this._activeMixSmoother.setSampleRate(sr);
    this._panicMuteSmoother.setSampleRate(sr);
    this._scopeDecimFactor = Math.max(1, Math.round(sr / 6000));
  }

  public getSampleRate(): number {
    return this._sampleRate;
  }

  public setMeteringEnabled(enabled: boolean): void {
    const on = Boolean(enabled);
    this._meteringEnabled = on;
    this._meteringMode = on ? MeteringModeId.FullWithScope : MeteringModeId.Off;
  }

  public isMeteringEnabled(): boolean {
    return this._meteringEnabled;
  }

  public setMeteringMode(mode: MeteringModeId): void {
    morseSetMeteringModeId(this, mode);
  }

  public getMeteringMode(): MeteringModeId {
    return this._meteringMode;
  }

  public getTransportStateId(): TransportStateId {
    return this._transportStateId;
  }

  public getTransportState(): TransportState {
    return idToTransportState(this._transportStateId);
  }

  public play(): void {
    morsePlay(this);
  }

  public pause(): void {
    morsePause(this);
  }

  public stop(): void {
    morseStop(this);
  }

  public restartPattern(): void {
    clockRestartPattern(this.sequencer.clock);
  }

  public reset(): void {
    sequencerReset(this.sequencer);
  }

  public triggerPanic(): void {
    morseTriggerPanic(this);
  }

  public releasePanic(): void {
    setGainSmootherTarget(this._panicMuteSmoother, 1.0);
  }

  // Specialized numeric setters (zero temporary objects / zero string conversion)
  public setBpm(bpm: number): void {
    clockSetBpm(this.sequencer.clock, bpm);
  }

  public setDivisionIndex(divisionIndex: number): void {
    clockSetDivisionIndex(this.sequencer.clock, divisionIndex);
  }

  public setLength(length: number): void {
    sequencerSetLength(this.sequencer, length);
  }

  public setSwing(swing: number): void {
    clockSetSwing(this.sequencer.clock, swing);
  }

  public setGlobalGate(gate: number): void {
    const next = clamp(gate, 0.01, 1.0);
    if (next !== this.sequencer._globalGate) {
      this.sequencer._globalGate = next;
      this.sequencer._preparedDirty = true;
    }
  }

  public setAttackMs(ms: number): void {
    const next = clamp(ms, 0.1, 150.0) * 0.001;
    if (next !== this.sequencer._attackSec) {
      this.sequencer._attackSec = next;
      this.sequencer._preparedDirty = true;
    }
  }

  public setReleaseMs(ms: number): void {
    const next = clamp(ms, 0.1, 250.0) * 0.001;
    if (next !== this.sequencer._releaseSec) {
      this.sequencer._releaseSec = next;
      this.sequencer._preparedDirty = true;
    }
  }

  public setDepth(depth: number): void {
    setGainSmootherTarget(this._depthSmoother, clamp(depth, 0.0, 1.0));
  }

  public setShapeId(shapeId: EnvelopeShapeId): void {
    morseSetShapeId(this, shapeId);
  }

  public setOutputDb(outputDb: number): void {
    setGainSmootherTarget(
      this._outputGainSmoother,
      dbToLinear(clamp(outputDb, -24.0, 12.0))
    );
  }

  public setMix(mix: number): void {
    setGainSmootherTarget(this._mixSmoother, clamp(mix, 0.0, 1.0));
  }

  public setStereoModeId(modeId: StereoModeId): void {
    morseSetStereoModeId(this, modeId);
  }

  public setStereoOffset(offset: number): void {
    this.sequencer.stereo._offsetSteps = Math.round(clamp(offset, 0, MAX_STEPS - 1));
  }

  public setBypass(bypass: boolean): void {
    morseSetBypass(this, bypass);
  }

  public setMonoToStereo(monoToStereo: boolean): void {
    this._monoToStereo = Boolean(monoToStereo);
  }

  public setChainModeId(modeId: ChainModeId): void {
    morseSetChainModeId(this, modeId);
  }

  public setQuantizeBankSwitch(quantize: boolean): void {
    this.sequencer._quantizeBankSwitch = Boolean(quantize);
  }

  public applyParameters(params: Partial<DspParameters>): void {
    if (params.bpm !== undefined) {
      clockSetBpm(this.sequencer.clock, params.bpm);
    }
    if (params.division !== undefined) {
      clockSetDivisionIndex(this.sequencer.clock, divisionToIndex(params.division));
    }
    if (params.length !== undefined) {
      sequencerSetLength(this.sequencer, params.length);
    }
    if (params.swing !== undefined) {
      clockSetSwing(this.sequencer.clock, params.swing);
    }
    if (params.gate !== undefined) {
      const next = clamp(params.gate, 0.01, 1.0);
      if (next !== this.sequencer._globalGate) {
        this.sequencer._globalGate = next;
        this.sequencer._preparedDirty = true;
      }
    }
    if (params.attackMs !== undefined) {
      const next = clamp(params.attackMs, 0.1, 150.0) * 0.001;
      if (next !== this.sequencer._attackSec) {
        this.sequencer._attackSec = next;
        this.sequencer._preparedDirty = true;
      }
    }
    if (params.releaseMs !== undefined) {
      const next = clamp(params.releaseMs, 0.1, 250.0) * 0.001;
      if (next !== this.sequencer._releaseSec) {
        this.sequencer._releaseSec = next;
        this.sequencer._preparedDirty = true;
      }
    }
    if (params.depth !== undefined) {
      setGainSmootherTarget(this._depthSmoother, clamp(params.depth, 0.0, 1.0));
    }
    if (params.shape !== undefined) {
      this.sequencer._shape = shapeToId(params.shape);
    }
    if (params.outputDb !== undefined) {
      setGainSmootherTarget(
        this._outputGainSmoother,
        dbToLinear(clamp(params.outputDb, -24.0, 12.0))
      );
    }
    if (params.mix !== undefined) {
      setGainSmootherTarget(this._mixSmoother, clamp(params.mix, 0.0, 1.0));
    }
    if (params.stereoMode !== undefined) {
      this.sequencer.stereo._mode = stereoModeToId(params.stereoMode);
    }
    if (params.stereoOffset !== undefined) {
      this.sequencer.stereo._offsetSteps = Math.round(
        clamp(params.stereoOffset, 0, MAX_STEPS - 1)
      );
    }
    if (params.bypass !== undefined) {
      morseSetBypass(this, params.bypass);
    }
    if (params.monoToStereo !== undefined) {
      this._monoToStereo = Boolean(params.monoToStereo);
    }
    if (params.chainMode !== undefined) {
      sequencerSetChainModeId(this.sequencer, chainModeToId(params.chainMode));
    }
    if (params.quantizeBankSwitch !== undefined) {
      this.sequencer._quantizeBankSwitch = Boolean(params.quantizeBankSwitch);
    }
  }

  public setPatternSteps(
    bank: PatternBankId,
    channel: 'L' | 'R',
    steps: readonly Step[]
  ): void {
    this.sequencer.setBankSteps(bank, channel, steps);
  }

  public setPatternPackedById(
    bankIdx: 0 | 1,
    channelIdx: 0 | 1,
    packed: PackedPattern
  ): void {
    sequencerSetBankPackedById(this.sequencer, bankIdx, channelIdx, packed);
  }

  public setPatternPacked(
    bank: PatternBankId,
    channel: 'L' | 'R',
    packed: PackedPattern
  ): void {
    sequencerSetBankPackedById(
      this.sequencer,
      bank === 'B' ? 1 : 0,
      channel === 'R' ? 1 : 0,
      packed
    );
  }

  public selectBankId(bankIdx: 0 | 1, forceImmediate = false): void {
    morseSelectBankId(this, bankIdx, forceImmediate);
  }

  public selectBank(bank: PatternBankId, forceImmediate = false): void {
    morseSelectBankId(this, bank === 'B' ? 1 : 0, forceImmediate);
  }

  public snapSmoothers(): void {
    morseSnapSmoothers(this);
  }

  public processBlock(
    inL: Float32Array | null,
    inR: Float32Array | null,
    outL: Float32Array,
    outR: Float32Array | null,
    numSamples: number
  ): void {
    morseProcessBlock(this, inL, inR, outL, outR, numSamples);
  }

  public fillTelemetry(
    target: MutableTelemetryBuffer,
    outScopeL: Float32Array,
    outScopeR: Float32Array
  ): void {
    morseFillTelemetry(this, target, outScopeL, outScopeR);
  }

  public consumeTelemetry(
    outScopeL: Float32Array,
    outScopeR: Float32Array
  ): MutableTelemetryBuffer {
    const snap = createMutableTelemetryBuffer();
    morseFillTelemetry(this, snap, outScopeL, outScopeR);
    return snap;
  }
}

// ---------------------------------------------------------------------------
// Zero-dispatch free functions for MORSE DSP (GeaStack / C++20 friendly)
// ---------------------------------------------------------------------------

function updateMorseActiveMixTarget(dsp: MorseProcessor): void {
  const shouldProcess =
    dsp._transportStateId === TransportStateId.Playing && !dsp._bypass;
  setGainSmootherTarget(dsp._activeMixSmoother, shouldProcess ? 1.0 : 0.0);
}

export function morsePlay(dsp: MorseProcessor): void {
  dsp._transportStateId = TransportStateId.Playing;
  setGainSmootherTarget(dsp._panicMuteSmoother, 1.0);
  updateMorseActiveMixTarget(dsp);
}

export function morsePause(dsp: MorseProcessor): void {
  dsp._transportStateId = TransportStateId.Paused;
  updateMorseActiveMixTarget(dsp);
}

export function morseStop(dsp: MorseProcessor): void {
  dsp._transportStateId = TransportStateId.Stopped;
  sequencerReset(dsp.sequencer);
  updateMorseActiveMixTarget(dsp);
}

export function morseReset(dsp: MorseProcessor): void {
  sequencerReset(dsp.sequencer);
}

export function morseRestart(dsp: MorseProcessor): void {
  clockRestartPattern(dsp.sequencer.clock);
}

export function morseTriggerPanic(dsp: MorseProcessor): void {
  dsp._transportStateId = TransportStateId.Stopped;
  sequencerReset(dsp.sequencer);
  setGainSmootherTarget(dsp._panicMuteSmoother, 0.0);
  updateMorseActiveMixTarget(dsp);
}

export function morseReleasePanic(dsp: MorseProcessor): void {
  setGainSmootherTarget(dsp._panicMuteSmoother, 1.0);
}

export function morseSnapSmoothers(dsp: MorseProcessor): void {
  snapGainSmoother(dsp._depthSmoother);
  snapGainSmoother(dsp._mixSmoother);
  snapGainSmoother(dsp._outputGainSmoother);
  snapGainSmoother(dsp._activeMixSmoother);
  snapGainSmoother(dsp._panicMuteSmoother);
}

export function morseSelectBankId(
  dsp: MorseProcessor,
  bankIdx: 0 | 1,
  forceImmediate: boolean
): void {
  const immediate =
    forceImmediate || dsp._transportStateId !== TransportStateId.Playing;
  sequencerRequestBankSwitchId(dsp.sequencer, bankIdx, immediate);
}

export function morseSetShapeId(dsp: MorseProcessor, shapeId: number): void {
  const id = shapeId | 0;
  dsp.sequencer._shape =
    id === 0
      ? EnvelopeShapeId.Linear
      : id === 1
        ? EnvelopeShapeId.Smooth
        : id === 2
          ? EnvelopeShapeId.Exponential
          : id === 3
            ? EnvelopeShapeId.Optical
            : EnvelopeShapeId.Smooth;
}

export function morseSetStereoModeId(dsp: MorseProcessor, modeId: number): void {
  const id = modeId | 0;
  dsp.sequencer.stereo._mode =
    id === 0
      ? StereoModeId.Linked
      : id === 1
        ? StereoModeId.Offset
        : id === 2
          ? StereoModeId.Inverse
          : id === 3
            ? StereoModeId.Independent
            : StereoModeId.Linked;
}

export function morseSetBypass(dsp: MorseProcessor, bypass: boolean): void {
  const nextBypass = Boolean(bypass);
  if (nextBypass !== dsp._bypass) {
    dsp._bypass = nextBypass;
    updateMorseActiveMixTarget(dsp);
  }
}

export function morseSetChainModeId(dsp: MorseProcessor, modeId: number): void {
  const id = modeId | 0;
  const safe: ChainModeId =
    id >= 0 && id <= 5 ? (id as ChainModeId) : ChainModeId.A;
  sequencerSetChainModeId(dsp.sequencer, safe);
}

export function morseSetMeteringModeId(dsp: MorseProcessor, modeId: number): void {
  const id = modeId | 0;
  const safe: MeteringModeId =
    id <= 0
      ? MeteringModeId.Off
      : id === 1
        ? MeteringModeId.PeakOnly
        : id === 2
          ? MeteringModeId.PeakAndRms
          : MeteringModeId.FullWithScope;
  dsp._meteringMode = safe;
  dsp._meteringEnabled = safe !== MeteringModeId.Off;
}

const LOCAL_EXP_K = 4.5;
const LOCAL_EXP_DENOM = 1.0 - Math.exp(-LOCAL_EXP_K);

function evalAttackLocal(t: number, shape: EnvelopeShapeId): number {
  const x = t < 0.0 ? 0.0 : t > 1.0 ? 1.0 : t;
  if (x <= 0.0) return 0.0;
  if (x >= 1.0) return 1.0;

  if (shape === EnvelopeShapeId.Smooth) {
    return 0.5 * (1.0 - Math.cos(Math.PI * x));
  }
  if (shape === EnvelopeShapeId.Linear) {
    return x;
  }
  if (shape === EnvelopeShapeId.Exponential) {
    return (1.0 - Math.exp(-LOCAL_EXP_K * x)) / LOCAL_EXP_DENOM;
  }
  if (shape === EnvelopeShapeId.Optical) {
    const cosRise = 0.5 * (1.0 - Math.cos(Math.PI * x));
    return Math.pow(cosRise, 0.72);
  }
  return x;
}

function evalReleaseLocal(t: number, shape: EnvelopeShapeId): number {
  const x = t < 0.0 ? 0.0 : t > 1.0 ? 1.0 : t;
  if (x <= 0.0) return 1.0;
  if (x >= 1.0) return 0.0;

  if (shape === EnvelopeShapeId.Smooth) {
    return 0.5 * (1.0 + Math.cos(Math.PI * x));
  }
  if (shape === EnvelopeShapeId.Linear) {
    return 1.0 - x;
  }
  if (shape === EnvelopeShapeId.Exponential) {
    return (Math.exp(-LOCAL_EXP_K * x) - Math.exp(-LOCAL_EXP_K)) / LOCAL_EXP_DENOM;
  }
  if (shape === EnvelopeShapeId.Optical) {
    const u = 1.0 - x;
    const smooth = u * u * (3.0 - 2.0 * u);
    return Math.pow(smooth, 1.45);
  }
  return 1.0 - x;
}

function evalPreparedScalarsLocal(
  mode: number,
  level: number,
  gateDur: number,
  effAttack: number,
  effRelease: number,
  releaseStart: number,
  glideDur: number,
  prevLevel: number,
  subDur: number,
  ratchet: number,
  localTimeSec: number,
  shape: EnvelopeShapeId
): number {
  if (mode === PREPARED_MODE_MUTED) {
    return 0.0;
  }

  if (mode === PREPARED_MODE_STANDALONE) {
    if (localTimeSec < 0.0 || localTimeSec >= gateDur) {
      return 0.0;
    }
    if (effAttack > 0.0 && localTimeSec < effAttack) {
      return evalAttackLocal(localTimeSec / effAttack, shape) * level;
    }
    if (effRelease > 0.0 && localTimeSec >= releaseStart) {
      return evalReleaseLocal((localTimeSec - releaseStart) / effRelease, shape) * level;
    }
    return level;
  }

  if (mode === PREPARED_MODE_TIE_START) {
    if (effAttack > 0.0 && localTimeSec < effAttack) {
      return evalAttackLocal(localTimeSec / effAttack, shape) * level;
    }
    return level;
  }

  if (mode === PREPARED_MODE_TIE_MID) {
    if (glideDur > 0.0 && localTimeSec < glideDur) {
      const t = localTimeSec / glideDur;
      const smooth = t * t * (3.0 - 2.0 * t);
      return prevLevel + (level - prevLevel) * smooth;
    }
    return level;
  }

  if (mode === PREPARED_MODE_TIE_END) {
    if (localTimeSec >= gateDur) {
      return 0.0;
    }
    let currentLevel = level;
    if (glideDur > 0.0 && localTimeSec < glideDur) {
      const t = localTimeSec / glideDur;
      const smooth = t * t * (3.0 - 2.0 * t);
      currentLevel = prevLevel + (level - prevLevel) * smooth;
    }
    if (effRelease > 0.0 && localTimeSec >= releaseStart) {
      return currentLevel * evalReleaseLocal((localTimeSec - releaseStart) / effRelease, shape);
    }
    return currentLevel;
  }

  // PREPARED_MODE_RATCHET
  let subIdx = Math.floor(localTimeSec / subDur);
  if (subIdx < 0) subIdx = 0;
  if (subIdx >= ratchet) subIdx = ratchet - 1;
  const subTime = localTimeSec - subIdx * subDur;
  if (subTime < 0.0 || subTime >= gateDur) {
    return 0.0;
  }
  if (effAttack > 0.0 && subTime < effAttack) {
    return evalAttackLocal(subTime / effAttack, shape) * level;
  }
  if (effRelease > 0.0 && subTime >= releaseStart) {
    return evalReleaseLocal((subTime - releaseStart) / effRelease, shape) * level;
  }
  return level;
}

export function morseProcessBlock(
  dsp: MorseProcessor,
  inL: Float32Array | null,
  inR: Float32Array | null,
  outL: Float32Array,
  outR: Float32Array | null,
  numSamples: number
): void {
  if (numSamples <= 0) return;

  const isPlaying = dsp._transportStateId === TransportStateId.Playing;
  const useMonoDup = dsp._monoToStereo || inR === null;
  const meteringMode = dsp._meteringEnabled ? dsp._meteringMode : MeteringModeId.Off;
  const collectPeak = meteringMode >= MeteringModeId.PeakOnly;
  const collectRms = meteringMode >= MeteringModeId.PeakAndRms;
  const collectScope = meteringMode >= MeteringModeId.FullWithScope;

  const seq = dsp.sequencer;
  sequencerEnsurePrepared(seq);
  const clk = seq.clock;

  // Hoist smoother states into block-local scalar registers (written back after loop)
  const depthSm = dsp._depthSmoother;
  const mixSm = dsp._mixSmoother;
  const outGainSm = dsp._outputGainSmoother;
  const activeMixSm = dsp._activeMixSmoother;
  const panicSm = dsp._panicMuteSmoother;

  let depthCur = depthSm._current;
  const depthTgt = depthSm._target;
  const depthCoeff = depthSm._coeff;

  let mixCur = mixSm._current;
  const mixTgt = mixSm._target;
  const mixCoeff = mixSm._coeff;

  let outCur = outGainSm._current;
  const outTgt = outGainSm._target;
  const outCoeff = outGainSm._coeff;

  let actCur = activeMixSm._current;
  const actTgt = activeMixSm._target;
  const actCoeff = activeMixSm._coeff;

  let panicCur = panicSm._current;
  const panicTgt = panicSm._target;
  const panicCoeff = panicSm._coeff;

  // Hoist clock & sequencer scalars
  const sampleRate = clk._sampleRate;
  const seqLen = clk._length;
  const shape = seq._shape;
  const stereoMode = seq.stereo._mode;
  const stereoOffset = seq.stereo._offsetSteps;

  let stepIdx = clk._currentStep;
  let stepCursor = clk._stepSampleCursor;
  let stepDurSamples = clk._currentStepDurSamples;
  let stepDurSec = clk._currentStepDurSec;
  let totalSamples = clk._totalSamplesElapsed;

  let playingBank = seq._playingBank;
  let prepL = playingBank === 0 ? seq._prepAL : seq._prepBL;
  let prepR = playingBank === 0 ? seq._prepAR : seq._prepBR;
  let patL = playingBank === 0 ? seq._bankAL : seq._bankBL;

  // Hoist active step's prepared envelope parameters (reloaded only on rare step wrap)
  let modeL = prepL.mode[stepIdx];
  let levelL = prepL.level[stepIdx];
  let gateDurL = prepL.gateDur[stepIdx];
  let effAttL = prepL.effAttack[stepIdx];
  let effRelL = prepL.effRelease[stepIdx];
  let relStartL = prepL.releaseStart[stepIdx];
  let glideDurL = prepL.glideDur[stepIdx];
  let prevLevelL = prepL.prevLevel[stepIdx];
  let subDurL = prepL.subDur[stepIdx];
  let ratchetL = prepL.ratchet[stepIdx];

  const needSeparateR =
    stereoMode === StereoModeId.Independent || stereoMode === StereoModeId.Offset;
  let modeR = PREPARED_MODE_MUTED;
  let levelR = 0.0;
  let gateDurR = 0.0;
  let effAttR = 0.0;
  let effRelR = 0.0;
  let relStartR = 0.0;
  let glideDurR = 0.0;
  let prevLevelR = 0.0;
  let subDurR = 0.0;
  let ratchetR = 1;
  let stepR = stepIdx;
  let useFallbackR = false;

  if (needSeparateR) {
    if (stereoMode === StereoModeId.Independent) {
      modeR = prepR.mode[stepIdx];
      levelR = prepR.level[stepIdx];
      gateDurR = prepR.gateDur[stepIdx];
      effAttR = prepR.effAttack[stepIdx];
      effRelR = prepR.effRelease[stepIdx];
      relStartR = prepR.releaseStart[stepIdx];
      glideDurR = prepR.glideDur[stepIdx];
      prevLevelR = prepR.prevLevel[stepIdx];
      subDurR = prepR.subDur[stepIdx];
      ratchetR = prepR.ratchet[stepIdx];
    } else {
      stepR = (stepIdx + stereoOffset) % seqLen;
      if (prepL.stepDur[stepR] === stepDurSec) {
        modeR = prepL.mode[stepR];
        levelR = prepL.level[stepR];
        gateDurR = prepL.gateDur[stepR];
        effAttR = prepL.effAttack[stepR];
        effRelR = prepL.effRelease[stepR];
        relStartR = prepL.releaseStart[stepR];
        glideDurR = prepL.glideDur[stepR];
        prevLevelR = prepL.prevLevel[stepR];
        subDurR = prepL.subDur[stepR];
        ratchetR = prepL.ratchet[stepR];
      } else {
        useFallbackR = true;
      }
    }
  }

  // Hoist metering & scope accumulators
  let inPeakL = dsp._inPeakL;
  let inPeakR = dsp._inPeakR;
  let inSumSqL = dsp._inSumSqL;
  let inSumSqR = dsp._inSumSqR;
  let outPeakL = dsp._outPeakL;
  let outPeakR = dsp._outPeakR;
  let outSumSqL = dsp._outSumSqL;
  let outSumSqR = dsp._outSumSqR;
  let meterCount = dsp._meterSampleCount;

  const scopeL = dsp._scopeL;
  const scopeR = dsp._scopeR;
  let scopeWritePos = dsp._scopeWritePos;
  let scopeDecimCounter = dsp._scopeDecimCounter;
  const scopeDecimFactor = dsp._scopeDecimFactor;

  let lastEnvL = dsp._lastEnvL;
  let lastEnvR = dsp._lastEnvR;

  for (let i = 0; i < numSamples; i++) {
    let rawInL = 0.0;
    if (inL !== null) {
      const vL = inL[i];
      if (Number.isFinite(vL)) rawInL = vL;
    }

    let rawInR = rawInL;
    if (!useMonoDup && inR !== null) {
      const vR = inR[i];
      rawInR = Number.isFinite(vR) ? vR : 0.0;
    }

    if (collectPeak) {
      const absInL = rawInL < 0 ? -rawInL : rawInL;
      const absInR = rawInR < 0 ? -rawInR : rawInR;
      if (absInL > inPeakL) inPeakL = absInL;
      if (absInR > inPeakR) inPeakR = absInR;
      if (collectRms) {
        inSumSqL += rawInL * rawInL;
        inSumSqR += rawInR * rawInR;
      }
    }

    // Evaluate envelope at current sample cursor (Math.fround matches M1 Float32 scratch boundary)
    const localTime = stepCursor / sampleRate;
    const envLRaw = evalPreparedScalarsLocal(
      modeL,
      levelL,
      gateDurL,
      effAttL,
      effRelL,
      relStartL,
      glideDurL,
      prevLevelL,
      subDurL,
      ratchetL,
      localTime,
      shape
    );
    const envL = Math.fround(envLRaw);

    let envR = envL;
    if (stereoMode === StereoModeId.Inverse) {
      envR = Math.fround(1.0 - envLRaw);
    } else if (needSeparateR) {
      if (useFallbackR) {
        envR = Math.fround(
          evaluateStepEnvelope(
            patL,
            stepR,
            seqLen,
            localTime,
            stepDurSec,
            seq._globalGate,
            seq._attackSec,
            seq._releaseSec,
            shape
          )
        );
      } else {
        envR = Math.fround(
          evalPreparedScalarsLocal(
            modeR,
            levelR,
            gateDurR,
            effAttR,
            effRelR,
            relStartR,
            glideDurR,
            prevLevelR,
            subDurR,
            ratchetR,
            localTime,
            shape
          )
        );
      }
    }

    lastEnvL = envL;
    lastEnvR = envR;

    // Advance clock if playing (99.98% fast path: single add + compare)
    if (isPlaying) {
      totalSamples += 1;
      stepCursor += 1.0;
      if (stepCursor >= stepDurSamples && stepDurSamples > 0.0) {
        clk._stepSampleCursor = stepCursor;
        clk._totalSamplesElapsed = totalSamples;
        sequencerHandleStepWrap(seq);
        stepIdx = clk._currentStep;
        stepCursor = clk._stepSampleCursor;
        stepDurSamples = clk._currentStepDurSamples;
        stepDurSec = clk._currentStepDurSec;

        const nextBank = seq._playingBank;
        if (nextBank !== playingBank) {
          playingBank = nextBank;
          prepL = playingBank === 0 ? seq._prepAL : seq._prepBL;
          prepR = playingBank === 0 ? seq._prepAR : seq._prepBR;
          patL = playingBank === 0 ? seq._bankAL : seq._bankBL;
        }

        modeL = prepL.mode[stepIdx];
        levelL = prepL.level[stepIdx];
        gateDurL = prepL.gateDur[stepIdx];
        effAttL = prepL.effAttack[stepIdx];
        effRelL = prepL.effRelease[stepIdx];
        relStartL = prepL.releaseStart[stepIdx];
        glideDurL = prepL.glideDur[stepIdx];
        prevLevelL = prepL.prevLevel[stepIdx];
        subDurL = prepL.subDur[stepIdx];
        ratchetL = prepL.ratchet[stepIdx];

        if (needSeparateR) {
          if (stereoMode === StereoModeId.Independent) {
            modeR = prepR.mode[stepIdx];
            levelR = prepR.level[stepIdx];
            gateDurR = prepR.gateDur[stepIdx];
            effAttR = prepR.effAttack[stepIdx];
            effRelR = prepR.effRelease[stepIdx];
            relStartR = prepR.releaseStart[stepIdx];
            glideDurR = prepR.glideDur[stepIdx];
            prevLevelR = prepR.prevLevel[stepIdx];
            subDurR = prepR.subDur[stepIdx];
            ratchetR = prepR.ratchet[stepIdx];
            useFallbackR = false;
          } else {
            stepR = (stepIdx + stereoOffset) % seqLen;
            if (prepL.stepDur[stepR] === stepDurSec) {
              modeR = prepL.mode[stepR];
              levelR = prepL.level[stepR];
              gateDurR = prepL.gateDur[stepR];
              effAttR = prepL.effAttack[stepR];
              effRelR = prepL.effRelease[stepR];
              relStartR = prepL.releaseStart[stepR];
              glideDurR = prepL.glideDur[stepR];
              prevLevelR = prepL.prevLevel[stepR];
              subDurR = prepL.subDur[stepR];
              ratchetR = prepL.ratchet[stepR];
              useFallbackR = false;
            } else {
              useFallbackR = true;
            }
          }
        }
      }
    }

    // Inline one-pole smoothers (exact IEEE-754 equivalent to stepGainSmoother)
    if (depthCur !== depthTgt) {
      const diff = depthTgt - depthCur;
      if (diff > -1e-7 && diff < 1e-7) depthCur = depthTgt;
      else depthCur += diff * depthCoeff;
    }
    if (mixCur !== mixTgt) {
      const diff = mixTgt - mixCur;
      if (diff > -1e-7 && diff < 1e-7) mixCur = mixTgt;
      else mixCur += diff * mixCoeff;
    }
    if (outCur !== outTgt) {
      const diff = outTgt - outCur;
      if (diff > -1e-7 && diff < 1e-7) outCur = outTgt;
      else outCur += diff * outCoeff;
    }
    if (actCur !== actTgt) {
      const diff = actTgt - actCur;
      if (diff > -1e-7 && diff < 1e-7) actCur = actTgt;
      else actCur += diff * actCoeff;
    }
    if (panicCur !== panicTgt) {
      const diff = panicTgt - panicCur;
      if (diff > -1e-7 && diff < 1e-7) panicCur = panicTgt;
      else panicCur += diff * panicCoeff;
    }

    const envGainL = 1.0 - depthCur + depthCur * envL;
    const envGainR = 1.0 - depthCur + depthCur * envR;

    const wetL = rawInL * envGainL;
    const wetR = rawInR * envGainR;

    const processedL = ((1.0 - mixCur) * rawInL + mixCur * wetL) * outCur;
    const processedR = ((1.0 - mixCur) * rawInR + mixCur * wetR) * outCur;

    let finalL = ((1.0 - actCur) * rawInL + actCur * processedL) * panicCur;
    let finalR = ((1.0 - actCur) * rawInR + actCur * processedR) * panicCur;

    if (!Number.isFinite(finalL)) finalL = 0.0;
    if (!Number.isFinite(finalR)) finalR = 0.0;

    outL[i] = finalL;
    if (outR !== null) {
      outR[i] = finalR;
    }

    if (collectPeak) {
      const absOutL = finalL < 0 ? -finalL : finalL;
      const absOutR = finalR < 0 ? -finalR : finalR;
      if (absOutL > outPeakL) outPeakL = absOutL;
      if (absOutR > outPeakR) outPeakR = absOutR;
      if (collectRms) {
        outSumSqL += finalL * finalL;
        outSumSqR += finalR * finalR;
        meterCount += 1;
      }
      if (collectScope) {
        scopeDecimCounter += 1;
        if (scopeDecimCounter >= scopeDecimFactor) {
          scopeDecimCounter = 0;
          scopeL[scopeWritePos] = finalL;
          scopeR[scopeWritePos] = finalR;
          scopeWritePos = (scopeWritePos + 1) & (SCOPE_SIZE - 1);
        }
      }
    }
  }

  // Write back hoisted scalars once per block
  clk._stepSampleCursor = stepCursor;
  clk._totalSamplesElapsed = totalSamples;
  dsp._lastEnvL = lastEnvL;
  dsp._lastEnvR = lastEnvR;

  depthSm._current = depthCur;
  mixSm._current = mixCur;
  outGainSm._current = outCur;
  activeMixSm._current = actCur;
  panicSm._current = panicCur;

  if (collectPeak) {
    dsp._inPeakL = inPeakL;
    dsp._inPeakR = inPeakR;
    dsp._outPeakL = outPeakL;
    dsp._outPeakR = outPeakR;
    if (collectRms) {
      dsp._inSumSqL = inSumSqL;
      dsp._inSumSqR = inSumSqR;
      dsp._outSumSqL = outSumSqL;
      dsp._outSumSqR = outSumSqR;
      dsp._meterSampleCount = meterCount;
    }
    if (collectScope) {
      dsp._scopeWritePos = scopeWritePos;
      dsp._scopeDecimCounter = scopeDecimCounter;
    }
  }
}

export function morseFillTelemetry(
  dsp: MorseProcessor,
  target: MutableTelemetryBuffer,
  outScopeL: Float32Array,
  outScopeR: Float32Array
): void {
  const n = dsp._meterSampleCount > 0 ? dsp._meterSampleCount : 1;
  const seq = dsp.sequencer;
  const clk = seq.clock;
  target.stepIndex = clk._currentStep;
  target.stepPhase = clockGetStepPhase(clk);
  target.cycleProgress = clockGetCycleProgress(clk);
  target.playingBank = seq._playingBank === 0 ? 'A' : 'B';
  target.pendingBank =
    seq._pendingBank === -1 ? null : seq._pendingBank === 0 ? 'A' : 'B';
  target.chainPosition = seq._chainPosition;
  target.cycleCount = clk._cycleCount;
  target.transportState = idToTransportState(dsp._transportStateId);
  target.inPeakL = dsp._inPeakL;
  target.inPeakR = dsp._inPeakR;
  target.inRmsL = Math.sqrt(dsp._inSumSqL / n);
  target.inRmsR = Math.sqrt(dsp._inSumSqR / n);
  target.outPeakL = dsp._outPeakL;
  target.outPeakR = dsp._outPeakR;
  target.outRmsL = Math.sqrt(dsp._outSumSqL / n);
  target.outRmsR = Math.sqrt(dsp._outSumSqR / n);
  target.envL = dsp._lastEnvL;
  target.envR = dsp._lastEnvR;

  for (let i = 0; i < SCOPE_SIZE; i++) {
    const idx = (dsp._scopeWritePos + i) & (SCOPE_SIZE - 1);
    outScopeL[i] = dsp._scopeL[idx];
    outScopeR[i] = dsp._scopeR[idx];
  }

  dsp._inPeakL = 0;
  dsp._inPeakR = 0;
  dsp._inSumSqL = 0;
  dsp._inSumSqR = 0;
  dsp._outPeakL = 0;
  dsp._outPeakR = 0;
  dsp._outSumSqL = 0;
  dsp._outSumSqR = 0;
  dsp._meterSampleCount = 0;
}

export function morseSetMusicalPosition(
  dsp: MorseProcessor,
  stepIndex: number,
  stepSampleCursor: number,
  cycleCount: number,
  playingBankId: number,
  chainPosition: number
): void {
  sequencerSetMusicalPosition(
    dsp.sequencer,
    stepIndex,
    stepSampleCursor,
    cycleCount,
    playingBankId,
    chainPosition
  );
}
