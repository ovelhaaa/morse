/**
 * MORSE M3.0 — Canonical Rhythm Envelope Preview Evaluator (GeaStack-strict)
 *
 * Implements the EXACT IEEE-754 mathematical model from `src/dsp/Envelope.ts`
 * (`sampleCycleEnvelopeCurve`, `evaluateStepEnvelope`, `evaluateAttackCurve`,
 * `evaluateReleaseCurve`, `applyEnvelopeDepth`) and `src/dsp/Clock.ts`
 * (`computeStepDurationSeconds`) on flat pre-allocated typed arrays.
 *
 * Zero heap allocations per evaluation; cached by `envelopeRevision` so
 * playhead movement NEVER recomputes the curve.
 */

import { clamp01, clampRange } from '../geapanel/Geometry';

export const ENVELOPE_CURVE_POINTS = 256;
export const ENVELOPE_MAX_STEPS = 32;

const EXP_K = 4.5;
const EXP_DENOM = 1.0 - Math.exp(-EXP_K);
const EXP_NEG_K = Math.exp(-EXP_K);

export function divisionMultiplier(divIdx: number): number {
  const i = divIdx | 0;
  if (i === 0) return 4.0;
  if (i === 1) return 2.0;
  if (i === 2) return 1.0;
  if (i === 3) return 0.5;
  if (i === 4) return 0.25;
  if (i === 5) return 0.125;
  if (i === 6) return 0.0625;
  if (i === 7) return 1.0 * (2.0 / 3.0);
  if (i === 8) return 0.5 * (2.0 / 3.0);
  if (i === 9) return 0.25 * (2.0 / 3.0);
  if (i === 10) return 0.125 * (2.0 / 3.0);
  if (i === 11) return 1.5;
  if (i === 12) return 0.75;
  if (i === 13) return 0.375;
  return 0.25;
}

export function computeCanonicalStepDurationSec(
  stepIndex: number,
  length: number,
  bpm: number,
  divIdx: number,
  swingPlain: number
): number {
  const safeBpm = clampRange(bpm, 30.0, 300.0);
  const mult = divisionMultiplier(divIdx);
  const nominal = (60.0 / safeBpm) * mult;
  const safeLen = clampRange(Math.round(length), 1, ENVELOPE_MAX_STEPS);
  const safeSwing = clampRange(swingPlain, 0.5, 0.75);

  if ((safeLen % 2) === 1 && stepIndex === safeLen - 1) {
    return nominal;
  }
  return (stepIndex & 1) === 0
    ? 2.0 * nominal * safeSwing
    : 2.0 * nominal * (1.0 - safeSwing);
}

function evalAttack(t: number, shapeId: number): number {
  const x = clamp01(t);
  if (x <= 0.0) return 0.0;
  if (x >= 1.0) return 1.0;
  if (shapeId === 0) return x; // Linear
  if (shapeId === 1) return 0.5 * (1.0 - Math.cos(Math.PI * x)); // Smooth
  if (shapeId === 2) return (1.0 - Math.exp(-EXP_K * x)) / EXP_DENOM; // Exponential
  if (shapeId === 3) {
    const cosRise = 0.5 * (1.0 - Math.cos(Math.PI * x));
    return Math.pow(cosRise, 0.72); // Optical
  }
  return x;
}

function evalRelease(t: number, shapeId: number): number {
  const x = clamp01(t);
  if (x <= 0.0) return 1.0;
  if (x >= 1.0) return 0.0;
  if (shapeId === 0) return 1.0 - x; // Linear
  if (shapeId === 1) return 0.5 * (1.0 + Math.cos(Math.PI * x)); // Smooth
  if (shapeId === 2) return (Math.exp(-EXP_K * x) - EXP_NEG_K) / EXP_DENOM; // Exponential
  if (shapeId === 3) {
    const u = 1.0 - x;
    const smooth = u * u * (3.0 - 2.0 * u);
    return Math.pow(smooth, 1.45); // Optical
  }
  return 1.0 - x;
}

function evalArticulationWindow(
  localTimeSec: number,
  sliceDurSec: number,
  gateFraction: number,
  attackSec: number,
  releaseSec: number,
  shapeId: number
): number {
  if (sliceDurSec <= 0.0) return 0.0;
  const gateDur = sliceDurSec * clampRange(gateFraction, 0.01, 1.0);
  if (localTimeSec < 0.0 || localTimeSec >= gateDur) {
    return 0.0;
  }

  let effAttack = attackSec > 0.0 ? attackSec : 0.0;
  let effRelease = releaseSec > 0.0 ? releaseSec : 0.0;
  const sum = effAttack + effRelease;
  if (sum > gateDur && sum > 0.0) {
    const scale = gateDur / sum;
    effAttack *= scale;
    effRelease *= scale;
  }

  if (effAttack > 0.0 && localTimeSec < effAttack) {
    return evalAttack(localTimeSec / effAttack, shapeId);
  }

  const releaseStart = gateDur - effRelease;
  if (effRelease > 0.0 && localTimeSec >= releaseStart) {
    return evalRelease((localTimeSec - releaseStart) / effRelease, shapeId);
  }

  return 1.0;
}

function isTiedOut(
  stepEnabled: Uint8Array,
  stepTie: Uint8Array,
  stepRatchet: Uint8Array,
  baseOff: number,
  stepIdx: number,
  len: number
): boolean {
  const idx = ((stepIdx % len) + len) % len;
  const nextIdx = (idx + 1) % len;
  return (
    stepEnabled[baseOff + idx] !== 0 &&
    stepEnabled[baseOff + nextIdx] !== 0 &&
    stepTie[baseOff + idx] !== 0 &&
    stepRatchet[baseOff + idx] <= 1 &&
    stepRatchet[baseOff + nextIdx] <= 1
  );
}

function isTiedIn(
  stepEnabled: Uint8Array,
  stepTie: Uint8Array,
  stepRatchet: Uint8Array,
  baseOff: number,
  stepIdx: number,
  len: number
): boolean {
  const idx = ((stepIdx % len) + len) % len;
  const prevIdx = (idx - 1 + len) % len;
  return isTiedOut(stepEnabled, stepTie, stepRatchet, baseOff, prevIdx, len);
}

function evalStepEnvelope(
  stepEnabled: Uint8Array,
  stepTie: Uint8Array,
  stepRatchet: Uint8Array,
  stepLevel: Float64Array,
  stepGateOverride: Float64Array,
  baseOff: number,
  stepIndex: number,
  len: number,
  localTimeSec: number,
  stepDurationSec: number,
  globalGate: number,
  attackSec: number,
  releaseSec: number,
  shapeId: number
): number {
  const idx = ((stepIndex % len) + len) % len;
  const off = baseOff + idx;

  if (stepEnabled[off] === 0 || stepDurationSec <= 0.0) {
    return 0.0;
  }

  const level = clamp01(stepLevel[off]);
  const ratchet = clampRange(Math.round(stepRatchet[off]), 1, 4);
  const rawGate = stepGateOverride[off];
  const gateFraction = rawGate >= 0.0
    ? clampRange(rawGate, 0.01, 1.0)
    : clampRange(globalGate, 0.01, 1.0);

  if (ratchet > 1) {
    const subDur = stepDurationSec / ratchet;
    let subIdx = Math.floor(localTimeSec / subDur);
    if (subIdx < 0) subIdx = 0;
    if (subIdx >= ratchet) subIdx = ratchet - 1;
    const subTime = localTimeSec - subIdx * subDur;
    const env = evalArticulationWindow(subTime, subDur, gateFraction, attackSec, releaseSec, shapeId);
    return env * level;
  }

  const tiedIn = isTiedIn(stepEnabled, stepTie, stepRatchet, baseOff, idx, len);
  const tiedOut = isTiedOut(stepEnabled, stepTie, stepRatchet, baseOff, idx, len);

  // Case A: Standalone articulated step
  if (!tiedIn && !tiedOut) {
    const env = evalArticulationWindow(localTimeSec, stepDurationSec, gateFraction, attackSec, releaseSec, shapeId);
    return env * level;
  }

  // Case B: Start of tied phrase
  if (!tiedIn && tiedOut) {
    const rawAtk = attackSec > 0.0 ? attackSec : 0.0;
    const effAttack = rawAtk < stepDurationSec ? rawAtk : stepDurationSec;
    if (effAttack > 0.0 && localTimeSec < effAttack) {
      return evalAttack(localTimeSec / effAttack, shapeId) * level;
    }
    return level;
  }

  const prevIdx = (idx - 1 + len) % len;
  const prevLevel = clamp01(stepLevel[baseOff + prevIdx]);

  // Case C: Middle of tied phrase
  if (tiedIn && tiedOut) {
    if (Math.abs(level - prevLevel) < 1e-6) {
      return level;
    }
    const maxG = stepDurationSec * 0.35;
    const clampedAtk = clampRange(attackSec, 0.006, 0.04);
    const glideDur = maxG < clampedAtk ? maxG : clampedAtk;
    if (glideDur > 0.0 && localTimeSec < glideDur) {
      const t = localTimeSec / glideDur;
      const smooth = t * t * (3.0 - 2.0 * t);
      return prevLevel + (level - prevLevel) * smooth;
    }
    return level;
  }

  // Case D: End of tied phrase
  const gateDur = stepDurationSec * gateFraction;
  if (localTimeSec >= gateDur) {
    return 0.0;
  }

  const rawRel = releaseSec > 0.0 ? releaseSec : 0.0;
  const effRelease = rawRel < gateDur ? rawRel : gateDur;
  const releaseStart = gateDur - effRelease;

  let currentLevel = level;
  if (Math.abs(level - prevLevel) >= 1e-6) {
    const stepLim = stepDurationSec * 0.35;
    const minLim = stepLim < releaseStart ? stepLim : releaseStart;
    const maxGlide = minLim > 0.001 ? minLim : 0.001;
    const clampedAtk = clampRange(attackSec, 0.006, 0.04);
    const glideDur = maxGlide < clampedAtk ? maxGlide : clampedAtk;
    if (glideDur > 0.0 && localTimeSec < glideDur) {
      const t = localTimeSec / glideDur;
      const smooth = t * t * (3.0 - 2.0 * t);
      currentLevel = prevLevel + (level - prevLevel) * smooth;
    }
  }

  if (effRelease > 0.0 && localTimeSec >= releaseStart) {
    const rel = evalRelease((localTimeSec - releaseStart) / effRelease, shapeId);
    return currentLevel * rel;
  }

  return currentLevel;
}

/**
 * Cached cycle-wide envelope preview matching `src/dsp/Envelope.ts::sampleCycleEnvelopeCurve()`.
 * Only recomputed when `envelopeRevision` changes (never on playhead movement).
 */
export class MorseEnvelopePreviewCache {
  public readonly curveL: Float64Array = new Float64Array(ENVELOPE_CURVE_POINTS);
  public readonly curveR: Float64Array = new Float64Array(ENVELOPE_CURVE_POINTS);
  public readonly stepGridFractions: Float64Array = new Float64Array(ENVELOPE_MAX_STEPS + 1);

  private readonly stepDurs: Float64Array = new Float64Array(ENVELOPE_MAX_STEPS);
  private readonly stepStarts: Float64Array = new Float64Array(ENVELOPE_MAX_STEPS + 1);

  public cachedRevision: number = -1;
  public computeCount: number = 0;

  public ensureUpToDate(
    envelopeRevision: number,
    stepEnabled: Uint8Array,
    stepTie: Uint8Array,
    stepRatchet: Uint8Array,
    stepLevel: Float64Array,
    stepGateOverride: Float64Array,
    baseOffL: number,
    baseOffR: number,
    length: number,
    bpm: number,
    divIdx: number,
    swingPlain: number,
    globalGate: number,
    attackMs: number,
    releaseMs: number,
    shapeId: number,
    depth: number,
    stereoMode: number,
    stereoOffset: number
  ): void {
    if (this.cachedRevision === envelopeRevision) {
      return;
    }
    this.cachedRevision = envelopeRevision;
    this.computeCount += 1;

    const len = clampRange(Math.round(length), 1, ENVELOPE_MAX_STEPS);
    const attackSec = clampRange(attackMs, 0.1, 150.0) * 0.001;
    const releaseSec = clampRange(releaseMs, 0.1, 250.0) * 0.001;
    const safeDepth = clamp01(depth);

    let totalSec = 0.0;
    for (let i = 0; i < len; i++) {
      this.stepStarts[i] = totalSec;
      const d = computeCanonicalStepDurationSec(i, len, bpm, divIdx, swingPlain);
      this.stepDurs[i] = d;
      totalSec += d;
    }
    this.stepStarts[len] = totalSec;

    const invTotal = totalSec > 0.0 ? 1.0 / totalSec : 0.0;
    for (let i = 0; i <= len; i++) {
      this.stepGridFractions[i] = this.stepStarts[i] * invTotal;
    }

    const rStepOffset = stereoMode === 1 ? ((Math.round(stereoOffset) % len) + len) % len : 0;
    const rInvert = stereoMode === 2;
    const rUseIndependent = stereoMode === 3;
    const needR = stereoMode !== 0;

    let stepCursor = 0;
    for (let p = 0; p < ENVELOPE_CURVE_POINTS; p++) {
      const tSec = (p / ENVELOPE_CURVE_POINTS) * totalSec;
      while (stepCursor < len - 1 && tSec >= this.stepStarts[stepCursor + 1]) {
        stepCursor += 1;
      }
      const dur = this.stepDurs[stepCursor];
      const localTime = tSec > this.stepStarts[stepCursor] ? tSec - this.stepStarts[stepCursor] : 0.0;

      const envL = evalStepEnvelope(
        stepEnabled, stepTie, stepRatchet, stepLevel, stepGateOverride,
        baseOffL, stepCursor, len, localTime, dur,
        globalGate, attackSec, releaseSec, shapeId
      );
      this.curveL[p] = 1.0 - safeDepth + safeDepth * clamp01(envL);

      if (needR) {
        const evalIdxR = (stepCursor + rStepOffset) % len;
        const baseR = rUseIndependent ? baseOffR : baseOffL;
        let envR = evalStepEnvelope(
          stepEnabled, stepTie, stepRatchet, stepLevel, stepGateOverride,
          baseR, evalIdxR, len, localTime, dur,
          globalGate, attackSec, releaseSec, shapeId
        );
        if (rInvert) {
          envR = 1.0 - envR;
        }
        this.curveR[p] = 1.0 - safeDepth + safeDepth * clamp01(envR);
      } else {
        this.curveR[p] = this.curveL[p];
      }
    }
  }
}
