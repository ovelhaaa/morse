import {
  EnvelopeShapeId,
  MAX_STEPS,
  PackedPattern,
  StereoModeId,
  clamp,
} from './DspTypes';
import {
  PreparedPattern,
  evaluatePreparedStepEnvelope,
  evaluateStepEnvelope,
} from './Envelope';

/**
 * Allocation-free stereo envelope evaluator supporting Linked, Offset, Inverse, and Independent modes.
 * Writes normalized [0..1] envelopes into `outEnvelopes[0]` (L) and `outEnvelopes[1]` (R).
 */
export class StereoEngine {
  /** @internal Direct numeric fields for zero-dispatch free-function DSP helpers */
  public _mode: StereoModeId = StereoModeId.Linked;
  public _offsetSteps = 0;

  public setMode(mode: StereoModeId): void {
    this._mode = mode;
  }

  public getMode(): StereoModeId {
    return this._mode;
  }

  public setOffsetSteps(offset: number): void {
    this._offsetSteps = Math.round(clamp(offset, 0, MAX_STEPS - 1));
  }

  public getOffsetSteps(): number {
    return this._offsetSteps;
  }

  public evaluate(
    outEnvelopes: Float32Array,
    patternL: PackedPattern,
    patternR: PackedPattern,
    stepIndex: number,
    length: number,
    localTimeSec: number,
    stepDurationSec: number,
    globalGate: number,
    attackSec: number,
    releaseSec: number,
    shape: EnvelopeShapeId
  ): void {
    evaluateStereoEnvelopes(
      this._mode,
      this._offsetSteps,
      outEnvelopes,
      patternL,
      patternR,
      stepIndex,
      length,
      localTimeSec,
      stepDurationSec,
      globalGate,
      attackSec,
      releaseSec,
      shape
    );
  }
}

export function evaluateStereoEnvelopes(
  mode: StereoModeId,
  offsetSteps: number,
  outEnvelopes: Float32Array,
  patternL: PackedPattern,
  patternR: PackedPattern,
  stepIndex: number,
  length: number,
  localTimeSec: number,
  stepDurationSec: number,
  globalGate: number,
  attackSec: number,
  releaseSec: number,
  shape: EnvelopeShapeId
): void {
  const len = Math.round(clamp(length, 1, MAX_STEPS));
  const envL = evaluateStepEnvelope(
    patternL,
    stepIndex,
    len,
    localTimeSec,
    stepDurationSec,
    globalGate,
    attackSec,
    releaseSec,
    shape
  );

  let envR = envL;

  switch (mode) {
    case StereoModeId.Linked:
      envR = envL;
      break;
    case StereoModeId.Offset: {
      const effOffset = offsetSteps % len;
      if (effOffset === 0) {
        envR = envL;
      } else {
        const stepR = (stepIndex + effOffset) % len;
        envR = evaluateStepEnvelope(
          patternL,
          stepR,
          len,
          localTimeSec,
          stepDurationSec,
          globalGate,
          attackSec,
          releaseSec,
          shape
        );
      }
      break;
    }
    case StereoModeId.Inverse:
      envR = 1.0 - envL;
      break;
    case StereoModeId.Independent:
      envR = evaluateStepEnvelope(
        patternR,
        stepIndex,
        len,
        localTimeSec,
        stepDurationSec,
        globalGate,
        attackSec,
        releaseSec,
        shape
      );
      break;
  }

  outEnvelopes[0] = clamp(envL, 0.0, 1.0);
  outEnvelopes[1] = clamp(envR, 0.0, 1.0);
}

/**
 * E04 prepared stereo evaluation: uses precomputed per-step envelope tables when step durations match,
 * and falls back cleanly only for Offset mode when swing/odd-length causes stepR duration != stepIndex duration.
 */
export function evaluatePreparedStereoEnvelopes(
  mode: StereoModeId,
  offsetSteps: number,
  outEnvelopes: Float32Array,
  prepL: PreparedPattern,
  prepR: PreparedPattern,
  patternL: PackedPattern,
  stepIndex: number,
  length: number,
  localTimeSec: number,
  stepDurationSec: number,
  globalGate: number,
  attackSec: number,
  releaseSec: number,
  shape: EnvelopeShapeId
): void {
  const envL = evaluatePreparedStepEnvelope(prepL, stepIndex, localTimeSec, shape);
  let envR = envL;

  if (mode === StereoModeId.Inverse) {
    envR = 1.0 - envL;
  } else if (mode === StereoModeId.Independent) {
    envR = evaluatePreparedStepEnvelope(prepR, stepIndex, localTimeSec, shape);
  } else if (mode === StereoModeId.Offset) {
    const effOffset = offsetSteps % length;
    if (effOffset !== 0) {
      let stepR = stepIndex + effOffset;
      if (stepR >= length) stepR -= length;
      if (prepL.stepDur[stepR] === stepDurationSec) {
        envR = evaluatePreparedStepEnvelope(prepL, stepR, localTimeSec, shape);
      } else {
        envR = evaluateStepEnvelope(
          patternL,
          stepR,
          length,
          localTimeSec,
          stepDurationSec,
          globalGate,
          attackSec,
          releaseSec,
          shape
        );
      }
    }
  }

  outEnvelopes[0] = envL < 0.0 ? 0.0 : envL > 1.0 ? 1.0 : envL;
  outEnvelopes[1] = envR < 0.0 ? 0.0 : envR > 1.0 ? 1.0 : envR;
}
