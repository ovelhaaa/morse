import {
  DivisionId,
  EnvelopeShapeId,
  MAX_STEPS,
  PackedPattern,
  clamp,
} from './DspTypes';
import { computeStepDurationSeconds } from './Clock';
import { isStepTiedIn, isStepTiedOut } from './PatternEngine';

const EXP_K = 4.5;
const EXP_DENOM = 1.0 - Math.exp(-EXP_K);

/**
 * Pure normalized attack curve on t in [0, 1], returning [0, 1] with exact endpoints.
 */
export function evaluateAttackCurve(t: number, shape: EnvelopeShapeId): number {
  const x = clamp(t, 0.0, 1.0);
  if (x <= 0.0) return 0.0;
  if (x >= 1.0) return 1.0;

  switch (shape) {
    case EnvelopeShapeId.Linear:
      return x;
    case EnvelopeShapeId.Smooth:
      // Raised half-cosine
      return 0.5 * (1.0 - Math.cos(Math.PI * x));
    case EnvelopeShapeId.Exponential:
      // Normalized exponential with exact 0 and 1 endpoints
      return (1.0 - Math.exp(-EXP_K * x)) / EXP_DENOM;
    case EnvelopeShapeId.Optical: {
      // Soft opto-inspired asymmetric opening: rounded knee with gentle shoulder
      const cosRise = 0.5 * (1.0 - Math.cos(Math.PI * x));
      return Math.pow(cosRise, 0.72);
    }
    default:
      return x;
  }
}

/**
 * Pure normalized release curve on t in [0, 1], returning [1, 0] with exact endpoints.
 */
export function evaluateReleaseCurve(t: number, shape: EnvelopeShapeId): number {
  const x = clamp(t, 0.0, 1.0);
  if (x <= 0.0) return 1.0;
  if (x >= 1.0) return 0.0;

  switch (shape) {
    case EnvelopeShapeId.Linear:
      return 1.0 - x;
    case EnvelopeShapeId.Smooth:
      return 0.5 * (1.0 + Math.cos(Math.PI * x));
    case EnvelopeShapeId.Exponential:
      return (Math.exp(-EXP_K * x) - Math.exp(-EXP_K)) / EXP_DENOM;
    case EnvelopeShapeId.Optical: {
      // Slower lingering organic release tail inspired by optical tremolo response
      const u = 1.0 - x;
      const smooth = u * u * (3.0 - 2.0 * u);
      return Math.pow(smooth, 1.45);
    }
    default:
      return 1.0 - x;
  }
}

/**
 * Evaluates a single non-tied articulation window [0, gateDur] inside a slice of duration sliceDur.
 * Attack and release fit strictly inside gateDur; if attack + release > gateDur, they are scaled proportionally.
 */
export function evaluateArticulationWindow(
  localTimeSec: number,
  sliceDurSec: number,
  gateFraction: number,
  attackSec: number,
  releaseSec: number,
  shape: EnvelopeShapeId
): number {
  if (sliceDurSec <= 0) return 0.0;
  const gateDur = sliceDurSec * clamp(gateFraction, 0.01, 1.0);
  if (localTimeSec < 0.0 || localTimeSec >= gateDur) {
    return 0.0;
  }

  let effAttack = Math.max(0.0, attackSec);
  let effRelease = Math.max(0.0, releaseSec);
  const sum = effAttack + effRelease;
  if (sum > gateDur && sum > 0) {
    const scale = gateDur / sum;
    effAttack *= scale;
    effRelease *= scale;
  }

  if (effAttack > 0 && localTimeSec < effAttack) {
    return evaluateAttackCurve(localTimeSec / effAttack, shape);
  }

  const releaseStart = gateDur - effRelease;
  if (effRelease > 0 && localTimeSec >= releaseStart) {
    return evaluateReleaseCurve((localTimeSec - releaseStart) / effRelease, shape);
  }

  return 1.0;
}

/**
 * Evaluates the normalized envelope amplitude (0.0 .. 1.0) for a single channel pattern
 * at a given step index and local time within that step.
 * Shared verbatim by the real-time AudioWorklet DSP and the EnvelopeDisplay renderer.
 */
export function evaluateStepEnvelope(
  pattern: PackedPattern,
  stepIndex: number,
  length: number,
  localTimeSec: number,
  stepDurationSec: number,
  globalGate: number,
  attackSec: number,
  releaseSec: number,
  shape: EnvelopeShapeId
): number {
  const len = Math.round(clamp(length, 1, MAX_STEPS));
  const idx = ((stepIndex % len) + len) % len;

  if (pattern.enabled[idx] === 0 || stepDurationSec <= 0) {
    return 0.0;
  }

  const level = clamp(pattern.level[idx], 0.0, 1.0);
  const ratchet = Math.round(clamp(pattern.ratchet[idx], 1, 4));
  const rawGateOverride = pattern.gateOverride[idx];
  const gateFraction =
    rawGateOverride >= 0 ? clamp(rawGateOverride, 0.01, 1.0) : clamp(globalGate, 0.01, 1.0);

  // Ratchet > 1: independent internal subdivisions (never tied)
  if (ratchet > 1) {
    const subDur = stepDurationSec / ratchet;
    let subIdx = Math.floor(localTimeSec / subDur);
    if (subIdx < 0) subIdx = 0;
    if (subIdx >= ratchet) subIdx = ratchet - 1;
    const subTime = localTimeSec - subIdx * subDur;
    const env = evaluateArticulationWindow(
      subTime,
      subDur,
      gateFraction,
      attackSec,
      releaseSec,
      shape
    );
    return env * level;
  }

  const tiedIn = isStepTiedIn(pattern, idx, len);
  const tiedOut = isStepTiedOut(pattern, idx, len);

  // Case A: Standalone articulated step (neither tied in nor tied out)
  if (!tiedIn && !tiedOut) {
    const env = evaluateArticulationWindow(
      localTimeSec,
      stepDurationSec,
      gateFraction,
      attackSec,
      releaseSec,
      shape
    );
    return env * level;
  }

  // Case B: Start of a tied phrase (Attack only, stays fully open through step end)
  if (!tiedIn && tiedOut) {
    const effAttack = Math.min(Math.max(0.0, attackSec), stepDurationSec);
    if (effAttack > 0 && localTimeSec < effAttack) {
      return evaluateAttackCurve(localTimeSec / effAttack, shape) * level;
    }
    return level;
  }

  // Compute smooth level glide when tied from a previous step with a different level
  const prevIdx = (idx - 1 + len) % len;
  const prevLevel = clamp(pattern.level[prevIdx], 0.0, 1.0);

  // Case C: Middle of a tied phrase (or circularly tied loop) — no Attack, no Release
  if (tiedIn && tiedOut) {
    if (Math.abs(level - prevLevel) < 1e-6) {
      return level;
    }
    const glideDur = Math.min(stepDurationSec * 0.35, clamp(attackSec, 0.006, 0.04));
    if (glideDur > 0 && localTimeSec < glideDur) {
      const t = localTimeSec / glideDur;
      const smooth = t * t * (3.0 - 2.0 * t);
      return prevLevel + (level - prevLevel) * smooth;
    }
    return level;
  }

  // Case D: End of a tied phrase (tiedIn && !tiedOut) — starts open, closes at this step's gate
  const gateDur = stepDurationSec * gateFraction;
  if (localTimeSec >= gateDur) {
    return 0.0;
  }

  const effRelease = Math.min(Math.max(0.0, releaseSec), gateDur);
  const releaseStart = gateDur - effRelease;

  let currentLevel = level;
  if (Math.abs(level - prevLevel) >= 1e-6) {
    const maxGlide = Math.max(0.001, Math.min(stepDurationSec * 0.35, releaseStart));
    const glideDur = Math.min(maxGlide, clamp(attackSec, 0.006, 0.04));
    if (glideDur > 0 && localTimeSec < glideDur) {
      const t = localTimeSec / glideDur;
      const smooth = t * t * (3.0 - 2.0 * t);
      currentLevel = prevLevel + (level - prevLevel) * smooth;
    }
  }

  if (effRelease > 0 && localTimeSec >= releaseStart) {
    const rel = evaluateReleaseCurve((localTimeSec - releaseStart) / effRelease, shape);
    return currentLevel * rel;
  }

  return currentLevel;
}

export const PREPARED_MODE_MUTED = 0;
export const PREPARED_MODE_RATCHET = 1;
export const PREPARED_MODE_STANDALONE = 2;
export const PREPARED_MODE_TIE_START = 3;
export const PREPARED_MODE_TIE_MID = 4;
export const PREPARED_MODE_TIE_END = 5;

/**
 * E04: Pre-allocated, fixed-size per-step envelope parameter table (32 steps).
 * Precomputes ties, ratchets, gate durations, proportionally scaled attack/release,
 * release start times, and tie-glide durations on pattern/parameter/clock changes
 * rather than re-deriving them on every audio sample.
 */
export interface PreparedPattern {
  mode: Uint8Array;
  ratchet: Uint8Array;
  level: Float64Array;
  prevLevel: Float64Array;
  stepDur: Float64Array;
  subDur: Float64Array;
  gateDur: Float64Array;
  effAttack: Float64Array;
  effRelease: Float64Array;
  releaseStart: Float64Array;
  glideDur: Float64Array;
}

export function createPreparedPattern(): PreparedPattern {
  return {
    mode: new Uint8Array(MAX_STEPS),
    ratchet: new Uint8Array(MAX_STEPS),
    level: new Float64Array(MAX_STEPS),
    prevLevel: new Float64Array(MAX_STEPS),
    stepDur: new Float64Array(MAX_STEPS),
    subDur: new Float64Array(MAX_STEPS),
    gateDur: new Float64Array(MAX_STEPS),
    effAttack: new Float64Array(MAX_STEPS),
    effRelease: new Float64Array(MAX_STEPS),
    releaseStart: new Float64Array(MAX_STEPS),
    glideDur: new Float64Array(MAX_STEPS),
  };
}

export function preparePatternEnvelopes(
  dst: PreparedPattern,
  pattern: PackedPattern,
  length: number,
  nominalStepSec: number,
  evenStepSec: number,
  oddStepSec: number,
  globalGate: number,
  attackSec: number,
  releaseSec: number
): void {
  const len = Math.round(clamp(length, 1, MAX_STEPS));
  const isOddLen = (len & 1) === 1;
  const lastIdx = len - 1;
  const clampedGlobalGate = clamp(globalGate, 0.01, 1.0);
  const rawAttack = attackSec > 0.0 ? attackSec : 0.0;
  const rawRelease = releaseSec > 0.0 ? releaseSec : 0.0;
  const clampedGlideAttack = clamp(attackSec, 0.006, 0.04);

  for (let idx = 0; idx < len; idx++) {
    const stepDurationSec =
      isOddLen && idx === lastIdx
        ? nominalStepSec
        : (idx & 1) === 0
          ? evenStepSec
          : oddStepSec;

    dst.stepDur[idx] = stepDurationSec;

    if (pattern.enabled[idx] === 0 || stepDurationSec <= 0) {
      dst.mode[idx] = PREPARED_MODE_MUTED;
      dst.level[idx] = 0.0;
      continue;
    }

    const level = clamp(pattern.level[idx], 0.0, 1.0);
    const ratchet = Math.round(clamp(pattern.ratchet[idx], 1, 4));
    const rawGateOverride = pattern.gateOverride[idx];
    const gateFraction =
      rawGateOverride >= 0 ? clamp(rawGateOverride, 0.01, 1.0) : clampedGlobalGate;

    dst.level[idx] = level;
    dst.ratchet[idx] = ratchet;

    if (ratchet > 1) {
      const subDur = stepDurationSec / ratchet;
      const gateDur = subDur * gateFraction;
      let effAttack = rawAttack;
      let effRelease = rawRelease;
      const sum = effAttack + effRelease;
      if (sum > gateDur && sum > 0) {
        const scale = gateDur / sum;
        effAttack *= scale;
        effRelease *= scale;
      }
      dst.mode[idx] = PREPARED_MODE_RATCHET;
      dst.subDur[idx] = subDur;
      dst.gateDur[idx] = gateDur;
      dst.effAttack[idx] = effAttack;
      dst.effRelease[idx] = effRelease;
      dst.releaseStart[idx] = gateDur - effRelease;
      continue;
    }

    const tiedIn = isStepTiedIn(pattern, idx, len);
    const tiedOut = isStepTiedOut(pattern, idx, len);

    if (!tiedIn && !tiedOut) {
      const gateDur = stepDurationSec * gateFraction;
      let effAttack = rawAttack;
      let effRelease = rawRelease;
      const sum = effAttack + effRelease;
      if (sum > gateDur && sum > 0) {
        const scale = gateDur / sum;
        effAttack *= scale;
        effRelease *= scale;
      }
      dst.mode[idx] = PREPARED_MODE_STANDALONE;
      dst.gateDur[idx] = gateDur;
      dst.effAttack[idx] = effAttack;
      dst.effRelease[idx] = effRelease;
      dst.releaseStart[idx] = gateDur - effRelease;
      continue;
    }

    if (!tiedIn && tiedOut) {
      const effAttack = rawAttack < stepDurationSec ? rawAttack : stepDurationSec;
      dst.mode[idx] = PREPARED_MODE_TIE_START;
      dst.effAttack[idx] = effAttack;
      continue;
    }

    const prevIdx = (idx - 1 + len) % len;
    const prevLevel = clamp(pattern.level[prevIdx], 0.0, 1.0);
    dst.prevLevel[idx] = prevLevel;
    const levelDiff = level - prevLevel;
    const hasGlide = levelDiff >= 1e-6 || levelDiff <= -1e-6;

    if (tiedIn && tiedOut) {
      dst.mode[idx] = PREPARED_MODE_TIE_MID;
      dst.glideDur[idx] = hasGlide
        ? Math.min(stepDurationSec * 0.35, clampedGlideAttack)
        : 0.0;
      continue;
    }

    // Case D: End of a tied phrase (tiedIn && !tiedOut)
    const gateDur = stepDurationSec * gateFraction;
    const effRelease = rawRelease < gateDur ? rawRelease : gateDur;
    const releaseStart = gateDur - effRelease;
    let glideDur = 0.0;
    if (hasGlide) {
      const maxGlide = Math.max(0.001, Math.min(stepDurationSec * 0.35, releaseStart));
      glideDur = Math.min(maxGlide, clampedGlideAttack);
    }
    dst.mode[idx] = PREPARED_MODE_TIE_END;
    dst.gateDur[idx] = gateDur;
    dst.effRelease[idx] = effRelease;
    dst.releaseStart[idx] = releaseStart;
    dst.glideDur[idx] = glideDur;
  }
}

/**
 * Fast, allocation-free envelope evaluation using precomputed per-step parameters.
 * Preserves exact IEEE-754 curve math (zero curve approximations or LUTs).
 */
export function evaluatePreparedStepEnvelope(
  prep: PreparedPattern,
  idx: number,
  localTimeSec: number,
  shape: EnvelopeShapeId
): number {
  const mode = prep.mode[idx];
  if (mode === PREPARED_MODE_MUTED) {
    return 0.0;
  }

  const level = prep.level[idx];

  if (mode === PREPARED_MODE_STANDALONE) {
    const gateDur = prep.gateDur[idx];
    if (localTimeSec < 0.0 || localTimeSec >= gateDur) {
      return 0.0;
    }
    const effAttack = prep.effAttack[idx];
    if (effAttack > 0.0 && localTimeSec < effAttack) {
      return evaluateAttackCurve(localTimeSec / effAttack, shape) * level;
    }
    const effRelease = prep.effRelease[idx];
    const releaseStart = prep.releaseStart[idx];
    if (effRelease > 0.0 && localTimeSec >= releaseStart) {
      return evaluateReleaseCurve((localTimeSec - releaseStart) / effRelease, shape) * level;
    }
    return level;
  }

  if (mode === PREPARED_MODE_TIE_START) {
    const effAttack = prep.effAttack[idx];
    if (effAttack > 0.0 && localTimeSec < effAttack) {
      return evaluateAttackCurve(localTimeSec / effAttack, shape) * level;
    }
    return level;
  }

  if (mode === PREPARED_MODE_TIE_MID) {
    const glideDur = prep.glideDur[idx];
    if (glideDur > 0.0 && localTimeSec < glideDur) {
      const prevLevel = prep.prevLevel[idx];
      const t = localTimeSec / glideDur;
      const smooth = t * t * (3.0 - 2.0 * t);
      return prevLevel + (level - prevLevel) * smooth;
    }
    return level;
  }

  if (mode === PREPARED_MODE_TIE_END) {
    const gateDur = prep.gateDur[idx];
    if (localTimeSec >= gateDur) {
      return 0.0;
    }
    let currentLevel = level;
    const glideDur = prep.glideDur[idx];
    if (glideDur > 0.0 && localTimeSec < glideDur) {
      const prevLevel = prep.prevLevel[idx];
      const t = localTimeSec / glideDur;
      const smooth = t * t * (3.0 - 2.0 * t);
      currentLevel = prevLevel + (level - prevLevel) * smooth;
    }
    const effRelease = prep.effRelease[idx];
    const releaseStart = prep.releaseStart[idx];
    if (effRelease > 0.0 && localTimeSec >= releaseStart) {
      return currentLevel * evaluateReleaseCurve((localTimeSec - releaseStart) / effRelease, shape);
    }
    return currentLevel;
  }

  // PREPARED_MODE_RATCHET
  const ratchet = prep.ratchet[idx];
  const subDur = prep.subDur[idx];
  let subIdx = Math.floor(localTimeSec / subDur);
  if (subIdx < 0) subIdx = 0;
  if (subIdx >= ratchet) subIdx = ratchet - 1;
  const subTime = localTimeSec - subIdx * subDur;
  const gateDur = prep.gateDur[idx];
  if (subTime < 0.0 || subTime >= gateDur) {
    return 0.0;
  }
  const effAttack = prep.effAttack[idx];
  if (effAttack > 0.0 && subTime < effAttack) {
    return evaluateAttackCurve(subTime / effAttack, shape) * level;
  }
  const effRelease = prep.effRelease[idx];
  const releaseStart = prep.releaseStart[idx];
  if (effRelease > 0.0 && subTime >= releaseStart) {
    return evaluateReleaseCurve((subTime - releaseStart) / effRelease, shape) * level;
  }
  return level;
}

/**
 * Computes the final depth-scaled envelope gain:
 *   envelopeGain = (1 - depth) + depth * envelope
 */
export function applyEnvelopeDepth(normalizedEnvelope: number, depth: number): number {
  const d = clamp(depth, 0.0, 1.0);
  const e = clamp(normalizedEnvelope, 0.0, 1.0);
  return 1.0 - d + d * e;
}

/**
 * Generates an exact cycle-wide gain preview array using the exact same DSP math
 * (reflecting Swing, Ties, Ratchets, Gate overrides, Attack, Release, Shape, and Depth).
 */
export function sampleCycleEnvelopeCurve(
  outCurve: Float32Array,
  pattern: PackedPattern,
  length: number,
  bpm: number,
  division: DivisionId,
  swing: number,
  globalGate: number,
  attackMs: number,
  releaseMs: number,
  shape: EnvelopeShapeId,
  depth: number,
  invertBeforeDepth = false,
  stepOffset = 0
): void {
  const numPoints = outCurve.length;
  if (numPoints === 0) return;

  const len = Math.round(clamp(length, 1, MAX_STEPS));
  const attackSec = clamp(attackMs, 0.1, 150) * 0.001;
  const releaseSec = clamp(releaseMs, 0.1, 250) * 0.001;
  const offset = ((Math.round(stepOffset) % len) + len) % len;

  // Precompute cumulative step start times for swing-accurate horizontal mapping
  const stepDurs = new Float64Array(len);
  const stepStarts = new Float64Array(len + 1);
  let totalSec = 0;
  for (let i = 0; i < len; i++) {
    stepStarts[i] = totalSec;
    const d = computeStepDurationSeconds(i, len, bpm, division, swing);
    stepDurs[i] = d;
    totalSec += d;
  }
  stepStarts[len] = totalSec;

  let stepCursor = 0;
  for (let p = 0; p < numPoints; p++) {
    const tSec = (p / numPoints) * totalSec;
    while (stepCursor < len - 1 && tSec >= stepStarts[stepCursor + 1]) {
      stepCursor++;
    }
    const dur = stepDurs[stepCursor];
    const localTime = Math.max(0, tSec - stepStarts[stepCursor]);
    const evalStep = (stepCursor + offset) % len;
    let env = evaluateStepEnvelope(
      pattern,
      evalStep,
      len,
      localTime,
      dur,
      globalGate,
      attackSec,
      releaseSec,
      shape
    );
    if (invertBeforeDepth) {
      env = 1.0 - env;
    }
    outCurve[p] = applyEnvelopeDepth(env, depth);
  }
}
