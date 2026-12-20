import {
  DspParameters,
  PackedPattern,
  PatternBankId,
  Step,
  TransportState,
  clamp,
  dbToLinear,
  sanitizeFloat,
  shapeToId,
  stereoModeToId,
} from './DspTypes';
import { GainSmoother } from './GainSmoother';
import { Sequencer } from './Sequencer';

export const SCOPE_SIZE = 128;

export interface MutableTelemetryBuffer {
  stepIndex: number;
  stepPhase: number;
  cycleProgress: number;
  playingBank: PatternBankId;
  pendingBank: PatternBankId | null;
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

  private sampleRate: number;
  private transportState: TransportState = 'stopped';
  private bypass = false;
  private monoToStereo = false;
  private meteringEnabled = true;

  // Per-sample parameter smoothers (click-free automation)
  private readonly depthSmoother: GainSmoother;
  private readonly mixSmoother: GainSmoother;
  private readonly outputGainSmoother: GainSmoother;
  private readonly activeMixSmoother: GainSmoother;
  private readonly panicMuteSmoother: GainSmoother;

  // Pre-allocated scratch buffers (zero heap allocation in processBlock)
  private readonly envScratch = new Float32Array(2);
  private lastEnvL = 0;
  private lastEnvR = 0;

  // Metering accumulators (reset after each telemetry pull)
  private inPeakL = 0;
  private inPeakR = 0;
  private inSumSqL = 0;
  private inSumSqR = 0;
  private outPeakL = 0;
  private outPeakR = 0;
  private outSumSqL = 0;
  private outSumSqR = 0;
  private meterSampleCount = 0;

  // Pre-allocated output waveform scope snapshot
  private readonly scopeL = new Float32Array(SCOPE_SIZE);
  private readonly scopeR = new Float32Array(SCOPE_SIZE);
  private scopeWritePos = 0;
  private scopeDecimCounter = 0;
  private scopeDecimFactor = 8;

  constructor(sampleRate = 48000) {
    this.sampleRate = clamp(sampleRate, 8000, 384000);
    this.sequencer = new Sequencer(this.sampleRate);

    this.depthSmoother = new GainSmoother(1.0, 5.0, this.sampleRate);
    this.mixSmoother = new GainSmoother(1.0, 5.0, this.sampleRate);
    this.outputGainSmoother = new GainSmoother(1.0, 5.0, this.sampleRate);
    this.activeMixSmoother = new GainSmoother(0.0, 8.0, this.sampleRate);
    this.panicMuteSmoother = new GainSmoother(1.0, 3.0, this.sampleRate);

    this.scopeDecimFactor = Math.max(1, Math.round(this.sampleRate / 6000));
  }

  public setSampleRate(sampleRate: number): void {
    const sr = clamp(sampleRate, 8000, 384000);
    if (sr === this.sampleRate) return;
    this.sampleRate = sr;
    this.sequencer.setSampleRate(sr);
    this.depthSmoother.setSampleRate(sr);
    this.mixSmoother.setSampleRate(sr);
    this.outputGainSmoother.setSampleRate(sr);
    this.activeMixSmoother.setSampleRate(sr);
    this.panicMuteSmoother.setSampleRate(sr);
    this.scopeDecimFactor = Math.max(1, Math.round(sr / 6000));
  }

  public getSampleRate(): number {
    return this.sampleRate;
  }

  public setMeteringEnabled(enabled: boolean): void {
    this.meteringEnabled = Boolean(enabled);
  }

  public isMeteringEnabled(): boolean {
    return this.meteringEnabled;
  }

  public getTransportState(): TransportState {
    return this.transportState;
  }

  private updateActiveMixTarget(): void {
    const shouldProcess = this.transportState === 'playing' && !this.bypass;
    this.activeMixSmoother.setTarget(shouldProcess ? 1.0 : 0.0);
  }

  public play(): void {
    this.transportState = 'playing';
    this.panicMuteSmoother.setTarget(1.0);
    this.updateActiveMixTarget();
  }

  public pause(): void {
    this.transportState = 'paused';
    this.updateActiveMixTarget();
  }

  public stop(): void {
    this.transportState = 'stopped';
    this.sequencer.reset();
    this.updateActiveMixTarget();
  }

  public restartPattern(): void {
    this.sequencer.restartPattern();
  }

  public reset(): void {
    this.sequencer.reset();
  }

  public triggerPanic(): void {
    this.transportState = 'stopped';
    this.sequencer.reset();
    this.panicMuteSmoother.setTarget(0.0);
    this.updateActiveMixTarget();
  }

  public releasePanic(): void {
    this.panicMuteSmoother.setTarget(1.0);
  }

  public applyParameters(params: Partial<DspParameters>): void {
    if (params.bpm !== undefined) {
      this.sequencer.setBpm(params.bpm);
    }
    if (params.division !== undefined) {
      this.sequencer.setDivision(params.division);
    }
    if (params.length !== undefined) {
      this.sequencer.setLength(params.length);
    }
    if (params.swing !== undefined) {
      this.sequencer.setSwing(params.swing);
    }
    if (params.gate !== undefined) {
      this.sequencer.setGlobalGate(params.gate);
    }
    if (params.attackMs !== undefined) {
      this.sequencer.setAttackMs(params.attackMs);
    }
    if (params.releaseMs !== undefined) {
      this.sequencer.setReleaseMs(params.releaseMs);
    }
    if (params.depth !== undefined) {
      this.depthSmoother.setTarget(clamp(params.depth, 0.0, 1.0));
    }
    if (params.shape !== undefined) {
      this.sequencer.setShape(shapeToId(params.shape));
    }
    if (params.outputDb !== undefined) {
      this.outputGainSmoother.setTarget(dbToLinear(clamp(params.outputDb, -24.0, 12.0)));
    }
    if (params.mix !== undefined) {
      this.mixSmoother.setTarget(clamp(params.mix, 0.0, 1.0));
    }
    if (params.stereoMode !== undefined) {
      this.sequencer.setStereoMode(stereoModeToId(params.stereoMode));
    }
    if (params.stereoOffset !== undefined) {
      this.sequencer.setStereoOffset(params.stereoOffset);
    }
    if (params.bypass !== undefined) {
      const nextBypass = Boolean(params.bypass);
      if (nextBypass !== this.bypass) {
        this.bypass = nextBypass;
        this.updateActiveMixTarget();
      }
    }
    if (params.monoToStereo !== undefined) {
      this.monoToStereo = Boolean(params.monoToStereo);
    }
    if (params.chainMode !== undefined) {
      this.sequencer.setChainMode(params.chainMode);
    }
    if (params.quantizeBankSwitch !== undefined) {
      this.sequencer.setQuantizeBankSwitch(Boolean(params.quantizeBankSwitch));
    }
  }

  public setPatternSteps(
    bank: PatternBankId,
    channel: 'L' | 'R',
    steps: readonly Step[]
  ): void {
    this.sequencer.setBankSteps(bank, channel, steps);
  }

  public setPatternPacked(
    bank: PatternBankId,
    channel: 'L' | 'R',
    packed: PackedPattern
  ): void {
    this.sequencer.setBankPacked(bank, channel, packed);
  }

  public selectBank(bank: PatternBankId, forceImmediate = false): void {
    const immediate = forceImmediate || this.transportState !== 'playing';
    this.sequencer.requestBankSwitch(bank, immediate);
  }

  /**
   * Snaps all smoothers immediately to their current targets.
   * Useful for deterministic unit tests and initialization.
   */
  public snapSmoothers(): void {
    this.depthSmoother.snapTo(this.depthSmoother.getTarget());
    this.mixSmoother.snapTo(this.mixSmoother.getTarget());
    this.outputGainSmoother.snapTo(this.outputGainSmoother.getTarget());
    this.activeMixSmoother.snapTo(this.activeMixSmoother.getTarget());
    this.panicMuteSmoother.snapTo(this.panicMuteSmoother.getTarget());
  }

  /**
   * Processes a stereo block of `numSamples` frames with zero heap allocations.
   * If `inR` is null or `monoToStereo` is enabled, `inL` is duplicated to the right channel.
   */
  public processBlock(
    inL: Float32Array | null,
    inR: Float32Array | null,
    outL: Float32Array,
    outR: Float32Array | null,
    numSamples: number
  ): void {
    const isPlaying = this.transportState === 'playing';
    const useMonoDup = this.monoToStereo || inR === null;
    const collectMeters = this.meteringEnabled;
    const envBuf = this.envScratch;

    for (let i = 0; i < numSamples; i++) {
      const rawInL = inL ? sanitizeFloat(inL[i], 0.0) : 0.0;
      const rawInR = useMonoDup
        ? rawInL
        : inR
          ? sanitizeFloat(inR[i], 0.0)
          : rawInL;

      if (collectMeters) {
        const absInL = rawInL < 0 ? -rawInL : rawInL;
        const absInR = rawInR < 0 ? -rawInR : rawInR;
        if (absInL > this.inPeakL) this.inPeakL = absInL;
        if (absInR > this.inPeakR) this.inPeakR = absInR;
        this.inSumSqL += rawInL * rawInL;
        this.inSumSqR += rawInR * rawInR;
      }

      // Evaluate rhythmic envelope
      if (isPlaying) {
        this.sequencer.evaluateCurrentSample(envBuf);
        this.sequencer.advanceSample();
      } else {
        // Hold current envelope value cleanly while paused/stopped so fade-out is click-free
        this.sequencer.evaluateCurrentSample(envBuf);
      }

      const envL = envBuf[0];
      const envR = envBuf[1];
      this.lastEnvL = envL;
      this.lastEnvR = envR;

      const depth = this.depthSmoother.next();
      const mix = this.mixSmoother.next();
      const outGain = this.outputGainSmoother.next();
      const activeMix = this.activeMixSmoother.next();
      const panicGain = this.panicMuteSmoother.next();

      // Core MORSE amplitude equation (linear dry/wet interpolation for correlated signals)
      const envGainL = 1.0 - depth + depth * envL;
      const envGainR = 1.0 - depth + depth * envR;

      const wetL = rawInL * envGainL;
      const wetR = rawInR * envGainR;

      const processedL = ((1.0 - mix) * rawInL + mix * wetL) * outGain;
      const processedR = ((1.0 - mix) * rawInR + mix * wetR) * outGain;

      // Click-free bypass / transport crossfade
      let finalL = ((1.0 - activeMix) * rawInL + activeMix * processedL) * panicGain;
      let finalR = ((1.0 - activeMix) * rawInR + activeMix * processedR) * panicGain;

      // Final NaN/Infinity firewall
      if (!Number.isFinite(finalL)) finalL = 0.0;
      if (!Number.isFinite(finalR)) finalR = 0.0;

      outL[i] = finalL;
      if (outR) {
        outR[i] = finalR;
      }

      if (collectMeters) {
        const absOutL = finalL < 0 ? -finalL : finalL;
        const absOutR = finalR < 0 ? -finalR : finalR;
        if (absOutL > this.outPeakL) this.outPeakL = absOutL;
        if (absOutR > this.outPeakR) this.outPeakR = absOutR;
        this.outSumSqL += finalL * finalL;
        this.outSumSqR += finalR * finalR;
        this.meterSampleCount += 1;

        this.scopeDecimCounter += 1;
        if (this.scopeDecimCounter >= this.scopeDecimFactor) {
          this.scopeDecimCounter = 0;
          this.scopeL[this.scopeWritePos] = finalL;
          this.scopeR[this.scopeWritePos] = finalR;
          this.scopeWritePos = (this.scopeWritePos + 1) & (SCOPE_SIZE - 1);
        }
      }
    }
  }

  /**
   * Zero-allocation telemetry pull writing into caller-owned pre-allocated buffers.
   */
  public fillTelemetry(
    target: MutableTelemetryBuffer,
    outScopeL: Float32Array,
    outScopeR: Float32Array
  ): void {
    const n = this.meterSampleCount > 0 ? this.meterSampleCount : 1;
    target.stepIndex = this.sequencer.clock.getCurrentStep();
    target.stepPhase = this.sequencer.clock.getStepPhase();
    target.cycleProgress = this.sequencer.clock.getCycleProgress();
    target.playingBank = this.sequencer.getPlayingBank();
    target.pendingBank = this.sequencer.getPendingBank();
    target.cycleCount = this.sequencer.clock.getCycleCount();
    target.transportState = this.transportState;
    target.inPeakL = this.inPeakL;
    target.inPeakR = this.inPeakR;
    target.inRmsL = Math.sqrt(this.inSumSqL / n);
    target.inRmsR = Math.sqrt(this.inSumSqR / n);
    target.outPeakL = this.outPeakL;
    target.outPeakR = this.outPeakR;
    target.outRmsL = Math.sqrt(this.outSumSqL / n);
    target.outRmsR = Math.sqrt(this.outSumSqR / n);
    target.envL = this.lastEnvL;
    target.envR = this.lastEnvR;

    for (let i = 0; i < SCOPE_SIZE; i++) {
      const idx = (this.scopeWritePos + i) & (SCOPE_SIZE - 1);
      outScopeL[i] = this.scopeL[idx];
      outScopeR[i] = this.scopeR[idx];
    }

    this.inPeakL = 0;
    this.inPeakR = 0;
    this.inSumSqL = 0;
    this.inSumSqR = 0;
    this.outPeakL = 0;
    this.outPeakR = 0;
    this.outSumSqL = 0;
    this.outSumSqR = 0;
    this.meterSampleCount = 0;
  }

  /**
   * Consumes accumulated meter readings and writes ordered scope arrays into caller buffers.
   * Retained for backward compatibility with existing callers and tests.
   */
  public consumeTelemetry(
    outScopeL: Float32Array,
    outScopeR: Float32Array
  ): MutableTelemetryBuffer {
    const snap = createMutableTelemetryBuffer();
    this.fillTelemetry(snap, outScopeL, outScopeR);
    return snap;
  }
}
