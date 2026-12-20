import { Clock } from './Clock';
import {
  CHAIN_SEQUENCES,
  ChainMode,
  DivisionId,
  EnvelopeShapeId,
  MAX_STEPS,
  PackedPattern,
  PatternBankId,
  StereoModeId,
  Step,
  clamp,
  copyPackedPattern,
  createPackedPattern,
  packStepsInto,
} from './DspTypes';
import { normalizePackedPattern } from './PatternEngine';
import { StereoEngine } from './StereoEngine';

/**
 * Sample-accurate dual-bank (A/B) rhythmic sequencer with pattern chaining,
 * quantized bank switching, and stereo envelope generation.
 */
export class Sequencer {
  public readonly clock: Clock;
  public readonly stereo: StereoEngine;

  // Fixed-size pre-allocated pattern banks (Bank A: L/R, Bank B: L/R)
  private readonly bankAL: PackedPattern = createPackedPattern();
  private readonly bankAR: PackedPattern = createPackedPattern();
  private readonly bankBL: PackedPattern = createPackedPattern();
  private readonly bankBR: PackedPattern = createPackedPattern();

  private playingBank: 0 | 1 = 0; // 0 = A, 1 = B
  private pendingBank: -1 | 0 | 1 = -1;
  private chainMode: ChainMode = 'A';
  private chainPosition = 0;
  private quantizeBankSwitch = true;

  private globalGate = 0.75;
  private attackSec = 0.002;
  private releaseSec = 0.004;
  private shape: EnvelopeShapeId = EnvelopeShapeId.Smooth;

  constructor(sampleRate = 48000) {
    this.clock = new Clock(sampleRate, 120, '1/16', 16, 0.5);
    this.stereo = new StereoEngine();
  }

  public setSampleRate(sampleRate: number): void {
    this.clock.setSampleRate(sampleRate);
  }

  public setBpm(bpm: number): void {
    this.clock.setBpm(bpm);
  }

  public setDivision(division: DivisionId): void {
    this.clock.setDivision(division);
  }

  public setLength(length: number): void {
    const safeLen = Math.round(clamp(length, 1, MAX_STEPS));
    if (safeLen === this.clock.getLength()) return;
    this.clock.setLength(safeLen);
    normalizePackedPattern(this.bankAL, safeLen);
    normalizePackedPattern(this.bankAR, safeLen);
    normalizePackedPattern(this.bankBL, safeLen);
    normalizePackedPattern(this.bankBR, safeLen);
  }

  public setSwing(swing: number): void {
    this.clock.setSwing(swing);
  }

  public setGlobalGate(gate: number): void {
    this.globalGate = clamp(gate, 0.01, 1.0);
  }

  public setAttackMs(ms: number): void {
    this.attackSec = clamp(ms, 0.1, 150.0) * 0.001;
  }

  public setReleaseMs(ms: number): void {
    this.releaseSec = clamp(ms, 0.1, 250.0) * 0.001;
  }

  public setShape(shape: EnvelopeShapeId): void {
    this.shape = shape;
  }

  public setStereoMode(mode: StereoModeId): void {
    this.stereo.setMode(mode);
  }

  public setStereoOffset(offset: number): void {
    this.stereo.setOffsetSteps(offset);
  }

  /**
   * Sets the A/B pattern chain mode.
   * Strictly idempotent when `mode` equals the active chainMode so unrelated
   * full-parameter updates never reset `chainPosition`, `playingBank`, or `pendingBank`.
   */
  public setChainMode(mode: ChainMode): void {
    if (mode === this.chainMode) return;
    this.chainMode = mode;
    this.chainPosition = 0;
    const seq = CHAIN_SEQUENCES[mode];
    if (seq && seq.length > 0) {
      if (mode === 'A' || mode === 'B') {
        this.requestBankSwitch(mode === 'A' ? 'A' : 'B');
      } else {
        this.playingBank = seq[0];
        this.pendingBank = -1;
      }
    }
  }

  public getChainMode(): ChainMode {
    return this.chainMode;
  }

  public getChainPosition(): number {
    return this.chainPosition;
  }

  public resetChain(): void {
    this.chainPosition = 0;
    const seq = CHAIN_SEQUENCES[this.chainMode];
    if (seq && seq.length > 0) {
      this.playingBank = seq[0];
    }
    this.pendingBank = -1;
  }

  public setQuantizeBankSwitch(quantize: boolean): void {
    this.quantizeBankSwitch = quantize;
  }

  public requestBankSwitch(bank: PatternBankId, forceImmediate = false): void {
    const target: 0 | 1 = bank === 'A' ? 0 : 1;
    if (forceImmediate || !this.quantizeBankSwitch) {
      this.playingBank = target;
      this.pendingBank = -1;
      const seq = CHAIN_SEQUENCES[this.chainMode];
      if (seq && seq.length > 1) {
        for (let i = 0; i < seq.length; i++) {
          if (seq[i] === target) {
            this.chainPosition = i;
            break;
          }
        }
      }
    } else if (target !== this.playingBank) {
      this.pendingBank = target;
    } else {
      this.pendingBank = -1;
    }
  }

  public getPlayingBank(): PatternBankId {
    return this.playingBank === 0 ? 'A' : 'B';
  }

  public getPendingBank(): PatternBankId | null {
    if (this.pendingBank === -1) return null;
    return this.pendingBank === 0 ? 'A' : 'B';
  }

  public getBankPattern(bank: PatternBankId, channel: 'L' | 'R'): PackedPattern {
    if (bank === 'A') {
      return channel === 'L' ? this.bankAL : this.bankAR;
    }
    return channel === 'L' ? this.bankBL : this.bankBR;
  }

  public setBankSteps(
    bank: PatternBankId,
    channel: 'L' | 'R',
    steps: readonly Step[]
  ): void {
    const dst = this.getBankPattern(bank, channel);
    packStepsInto(steps, dst);
    normalizePackedPattern(dst, this.clock.getLength());
  }

  public setBankPacked(
    bank: PatternBankId,
    channel: 'L' | 'R',
    src: PackedPattern
  ): void {
    const dst = this.getBankPattern(bank, channel);
    copyPackedPattern(src, dst);
    normalizePackedPattern(dst, this.clock.getLength());
  }

  public reset(): void {
    this.clock.reset();
    this.chainPosition = 0;
    const seq = CHAIN_SEQUENCES[this.chainMode];
    if (seq && seq.length > 0) {
      this.playingBank = seq[0];
    }
    this.pendingBank = -1;
  }

  public restartPattern(): void {
    this.clock.restartPattern();
  }

  /**
   * Evaluates current sample's stereo normalized envelopes (0..1) into `outEnvelopes`
   * WITHOUT advancing the clock yet.
   */
  public evaluateCurrentSample(outEnvelopes: Float32Array): void {
    const patL = this.playingBank === 0 ? this.bankAL : this.bankBL;
    const patR = this.playingBank === 0 ? this.bankAR : this.bankBR;
    const stepIdx = this.clock.getCurrentStep();
    const len = this.clock.getLength();
    const localTime = this.clock.getStepLocalTimeSeconds();
    const stepDur = this.clock.getStepDurationSeconds(stepIdx);

    this.stereo.evaluate(
      outEnvelopes,
      patL,
      patR,
      stepIdx,
      len,
      localTime,
      stepDur,
      this.globalGate,
      this.attackSec,
      this.releaseSec,
      this.shape
    );
  }

  /**
   * Advances the internal clock by 1 sample and handles quantized bank/chain switching
   * at exact pattern cycle boundaries.
   */
  public advanceSample(): boolean {
    const wrapped = this.clock.advanceSample();
    if (wrapped) {
      const seq = CHAIN_SEQUENCES[this.chainMode];
      if (seq && seq.length > 1) {
        this.chainPosition = (this.chainPosition + 1) % seq.length;
        this.playingBank = seq[this.chainPosition];
        this.pendingBank = -1;
      } else if (this.pendingBank !== -1) {
        this.playingBank = this.pendingBank;
        this.pendingBank = -1;
      }
    }
    return wrapped;
  }
}
