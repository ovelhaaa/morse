import {
  EnvelopeShapeId,
  MAX_STEPS,
  PackedPattern,
  StereoModeId,
  clamp,
} from './DspTypes';
import { evaluateStepEnvelope } from './Envelope';

/**
 * Allocation-free stereo envelope evaluator supporting Linked, Offset, Inverse, and Independent modes.
 * Writes normalized [0..1] envelopes into `outEnvelopes[0]` (L) and `outEnvelopes[1]` (R).
 */
export class StereoEngine {
  private mode: StereoModeId = StereoModeId.Linked;
  private offsetSteps = 0;

  public setMode(mode: StereoModeId): void {
    this.mode = mode;
  }

  public getMode(): StereoModeId {
    return this.mode;
  }

  public setOffsetSteps(offset: number): void {
    this.offsetSteps = Math.round(clamp(offset, 0, MAX_STEPS - 1));
  }

  public getOffsetSteps(): number {
    return this.offsetSteps;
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

    switch (this.mode) {
      case StereoModeId.Linked:
        envR = envL;
        break;
      case StereoModeId.Offset: {
        const effOffset = this.offsetSteps % len;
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
}
