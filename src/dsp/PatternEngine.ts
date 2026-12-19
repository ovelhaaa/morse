import { MAX_STEPS, PackedPattern, Step, clamp } from './DspTypes';

/**
 * Normalizes a PackedPattern in-place for an active pattern length without destroying
 * steps beyond `length`, enforcing all MORSE tie consistency rules:
 * - A tie cannot originate from or enter a muted step.
 * - A step with ratchet > 1 cannot have an incoming or outgoing tie.
 * - Levels, ratchets, and gate overrides are clamped to safe numeric ranges.
 */
export function normalizePackedPattern(pattern: PackedPattern, length: number): void {
  const len = Math.round(clamp(length, 1, MAX_STEPS));

  for (let i = 0; i < MAX_STEPS; i++) {
    pattern.enabled[i] = pattern.enabled[i] !== 0 ? 1 : 0;
    pattern.level[i] = clamp(pattern.level[i], 0.0, 1.0);
    pattern.ratchet[i] = Math.round(clamp(pattern.ratchet[i], 1, 4));
    if (pattern.gateOverride[i] >= 0) {
      pattern.gateOverride[i] = clamp(pattern.gateOverride[i], 0.01, 1.0);
    } else {
      pattern.gateOverride[i] = -1.0;
    }
  }

  for (let i = 0; i < len; i++) {
    const next = (i + 1) % len;
    if (pattern.tieToNext[i] !== 0) {
      const valid =
        pattern.enabled[i] !== 0 &&
        pattern.enabled[next] !== 0 &&
        pattern.ratchet[i] === 1 &&
        pattern.ratchet[next] === 1;
      if (!valid) {
        pattern.tieToNext[i] = 0;
      }
    }
  }
}

/**
 * Pure check for whether step `i` has an active valid outgoing tie to `(i + 1) % length`.
 */
export function isStepTiedOut(
  pattern: PackedPattern,
  stepIndex: number,
  length: number
): boolean {
  const len = Math.round(clamp(length, 1, MAX_STEPS));
  const i = ((stepIndex % len) + len) % len;
  const next = (i + 1) % len;
  return (
    pattern.tieToNext[i] !== 0 &&
    pattern.enabled[i] !== 0 &&
    pattern.enabled[next] !== 0 &&
    pattern.ratchet[i] === 1 &&
    pattern.ratchet[next] === 1
  );
}

/**
 * Pure check for whether step `i` has an active valid incoming tie from `(i - 1 + length) % length`.
 */
export function isStepTiedIn(
  pattern: PackedPattern,
  stepIndex: number,
  length: number
): boolean {
  const len = Math.round(clamp(length, 1, MAX_STEPS));
  const prev = ((stepIndex - 1) % len + len) % len;
  return isStepTiedOut(pattern, prev, len);
}

/**
 * Immutable UI-level step normalization enforcing the exact same tie rules.
 * Preserves steps beyond `length`.
 */
export function normalizeSteps(steps: readonly Step[], length: number): Step[] {
  const len = Math.round(clamp(length, 1, MAX_STEPS));
  const out: Step[] = new Array(MAX_STEPS);

  for (let i = 0; i < MAX_STEPS; i++) {
    const src = steps[i];
    out[i] = src
      ? {
          enabled: Boolean(src.enabled),
          tieToNext: Boolean(src.tieToNext),
          level: clamp(src.level, 0.0, 1.0),
          ratchet: Math.round(clamp(src.ratchet, 1, 4)),
          gateOverride:
            src.gateOverride === null || !Number.isFinite(src.gateOverride)
              ? null
              : clamp(src.gateOverride, 0.01, 1.0),
        }
      : {
          enabled: false,
          tieToNext: false,
          level: 1.0,
          ratchet: 1,
          gateOverride: null,
        };
  }

  for (let i = 0; i < len; i++) {
    const next = (i + 1) % len;
    if (out[i].tieToNext) {
      const valid =
        out[i].enabled &&
        out[next].enabled &&
        out[i].ratchet === 1 &&
        out[next].ratchet === 1;
      if (!valid) {
        out[i] = { ...out[i], tieToNext: false };
      }
    }
  }

  return out;
}

/**
 * Toggle step enabled state and automatically clean up dependent incoming/outgoing ties.
 */
export function setStepEnabled(
  steps: readonly Step[],
  index: number,
  enabled: boolean,
  length: number
): Step[] {
  const nextSteps = normalizeSteps(steps, length);
  if (index < 0 || index >= MAX_STEPS) return nextSteps;
  nextSteps[index] = {
    ...nextSteps[index],
    enabled,
    tieToNext: enabled ? nextSteps[index].tieToNext : false,
  };
  if (!enabled && index < length) {
    const prev = (index - 1 + length) % length;
    nextSteps[prev] = { ...nextSteps[prev], tieToNext: false };
  }
  return normalizeSteps(nextSteps, length);
}

/**
 * Toggle tie between step `index` and `(index + 1) % length`.
 * When creating a tie, both involved steps are ensured enabled (only if already enabled;
 * ties cannot span muted steps) and their ratchets are normalized to 1.
 */
export function setStepTie(
  steps: readonly Step[],
  index: number,
  tie: boolean,
  length: number
): Step[] {
  const len = Math.round(clamp(length, 1, MAX_STEPS));
  const nextSteps = normalizeSteps(steps, len);
  if (index < 0 || index >= len) return nextSteps;
  const nextIdx = (index + 1) % len;

  if (!tie) {
    nextSteps[index] = { ...nextSteps[index], tieToNext: false };
    return normalizeSteps(nextSteps, len);
  }

  // Cannot create a tie across muted steps
  if (!nextSteps[index].enabled || !nextSteps[nextIdx].enabled) {
    return nextSteps;
  }

  // Normalize ratchet to 1 for both tied steps
  nextSteps[index] = { ...nextSteps[index], ratchet: 1, tieToNext: true };
  nextSteps[nextIdx] = { ...nextSteps[nextIdx], ratchet: 1 };
  return normalizeSteps(nextSteps, len);
}

/**
 * Set ratchet on a step (1..4). If ratchet > 1, removes incoming and outgoing ties.
 */
export function setStepRatchet(
  steps: readonly Step[],
  index: number,
  ratchet: number,
  length: number
): Step[] {
  const len = Math.round(clamp(length, 1, MAX_STEPS));
  const nextSteps = normalizeSteps(steps, len);
  if (index < 0 || index >= MAX_STEPS) return nextSteps;
  const clampedRatchet = Math.round(clamp(ratchet, 1, 4));
  nextSteps[index] = {
    ...nextSteps[index],
    ratchet: clampedRatchet,
    tieToNext: clampedRatchet > 1 ? false : nextSteps[index].tieToNext,
  };
  if (clampedRatchet > 1 && index < len) {
    const prev = (index - 1 + len) % len;
    nextSteps[prev] = { ...nextSteps[prev], tieToNext: false };
  }
  return normalizeSteps(nextSteps, len);
}

/**
 * Rotate active pattern steps left or right while preserving ties cleanly.
 */
export function shiftPatternSteps(
  steps: readonly Step[],
  delta: number,
  length: number
): Step[] {
  const len = Math.round(clamp(length, 1, MAX_STEPS));
  const base = normalizeSteps(steps, len);
  const out = base.slice();
  const shift = ((delta % len) + len) % len;

  for (let i = 0; i < len; i++) {
    const srcIdx = (i - shift + len) % len;
    out[i] = { ...base[srcIdx] };
  }
  return normalizeSteps(out, len);
}

/**
 * Reverse active pattern steps temporally, recalculating tieToNext links so
 * originally connected adjacent pairs remain connected after reversal.
 */
export function reversePatternSteps(steps: readonly Step[], length: number): Step[] {
  const len = Math.round(clamp(length, 1, MAX_STEPS));
  const base = normalizeSteps(steps, len);
  const out = base.slice();

  // Reverse step bodies first (clearing ties temporarily)
  for (let i = 0; i < len; i++) {
    const srcIdx = len - 1 - i;
    out[i] = { ...base[srcIdx], tieToNext: false };
  }

  // An original tie between `k` and `(k + 1) % len` maps to a tie between
  // `newA = len - 1 - k` and `newB = len - 1 - ((k + 1) % len)`.
  // For k < len - 1: newB = newA - 1, so newB ties forward to newA!
  // For wrap tie k = len - 1 (connecting len-1 -> 0): maps to 0 <-> len-1,
  // which is again the wrap tie at index len - 1!
  for (let k = 0; k < len; k++) {
    if (base[k].tieToNext) {
      if (k < len - 1) {
        const targetTieStart = len - 2 - k;
        out[targetTieStart] = { ...out[targetTieStart], tieToNext: true };
      } else {
        out[len - 1] = { ...out[len - 1], tieToNext: true };
      }
    }
  }

  return normalizeSteps(out, len);
}

/**
 * Bjorklund Euclidean rhythm generator.
 * Distributes `pulses` as evenly as possible across `steps`, then rotates by `rotation`.
 */
export function generateEuclideanRhythm(
  steps: number,
  pulses: number,
  rotation = 0
): boolean[] {
  const n = Math.round(clamp(steps, 1, MAX_STEPS));
  const k = Math.round(clamp(pulses, 0, n));

  if (k === 0) return new Array<boolean>(n).fill(false);
  if (k === n) return new Array<boolean>(n).fill(true);

  let groups: boolean[][] = [];
  for (let i = 0; i < k; i++) groups.push([true]);
  let remainders: boolean[][] = [];
  for (let i = 0; i < n - k; i++) remainders.push([false]);

  while (remainders.length > 1) {
    const minLen = Math.min(groups.length, remainders.length);
    const nextGroups: boolean[][] = [];
    for (let i = 0; i < minLen; i++) {
      nextGroups.push([...groups[i], ...remainders[i]]);
    }
    const leftover =
      groups.length > remainders.length
        ? groups.slice(minLen)
        : remainders.slice(minLen);
    groups = nextGroups;
    remainders = leftover;
  }

  const flat: boolean[] = [];
  for (const g of groups) flat.push(...g);
  for (const r of remainders) flat.push(...r);

  const rot = ((Math.round(rotation) % n) + n) % n;
  if (rot === 0) return flat;

  const rotated = new Array<boolean>(n);
  for (let i = 0; i < n; i++) {
    rotated[(i + rot) % n] = flat[i];
  }
  return rotated;
}

export interface RandomizeOptions {
  density: number; // 0.0 .. 1.0
  tieProbability: number; // 0.0 .. 1.0
  accentVariation: number; // 0.0 .. 1.0
  ratchetProbability: number; // 0.0 .. 1.0
  preserveFirstStep: boolean;
  preserveDownbeats: boolean;
  preserveLevels: boolean;
  seed?: number;
}

/** Mulberry32 deterministic PRNG for optional seeded randomization. */
function createRng(seed?: number): () => number {
  let state =
    seed !== undefined && Number.isFinite(seed)
      ? Math.floor(seed) >>> 0
      : (Math.random() * 0xffffffff) >>> 0;
  return () => {
    state = (state + 0x6d2b79f5) >>> 0;
    let t = Math.imul(state ^ (state >>> 15), 1 | state);
    t = (t + Math.imul(t ^ (t >>> 7), 61 | t)) ^ t;
    return ((t ^ (t >>> 14)) >>> 0) / 4294967296;
  };
}

/**
 * Musical controlled pattern randomizer that obeys all tie/ratchet consistency rules
 * and avoids completely silent results when density > 0.
 */
export function randomizePatternSteps(
  currentSteps: readonly Step[],
  length: number,
  options: RandomizeOptions
): Step[] {
  const len = Math.round(clamp(length, 1, MAX_STEPS));
  const base = normalizeSteps(currentSteps, len);
  const rand = createRng(options.seed);
  const density = clamp(options.density, 0, 1);
  const tieProb = clamp(options.tieProbability, 0, 1);
  const accentVar = clamp(options.accentVariation, 0, 1);
  const ratchetProb = clamp(options.ratchetProbability, 0, 1);

  const out = base.slice();
  let activeCount = 0;

  for (let i = 0; i < len; i++) {
    const keepFirst = options.preserveFirstStep && i === 0;
    const keepDownbeat = options.preserveDownbeats && i % 4 === 0;
    const enabled = keepFirst || keepDownbeat ? base[i].enabled : rand() < density;
    if (enabled) activeCount++;

    let level = base[i].level;
    if (!options.preserveLevels) {
      const baseAccent = i % 4 === 0 ? 0.95 : 0.78;
      const jitter = (rand() * 2 - 1) * 0.45 * accentVar;
      level = clamp(baseAccent + jitter, 0.2, 1.0);
    }

    let ratchet = 1;
    if (enabled && rand() < ratchetProb) {
      const r = rand();
      ratchet = r < 0.55 ? 2 : r < 0.82 ? 3 : 4;
    }

    out[i] = {
      enabled,
      tieToNext: false,
      level: Math.round(level * 100) / 100,
      ratchet,
      gateOverride: null,
    };
  }

  // Prevent all-silent pattern when density > 0.05
  if (activeCount === 0 && density > 0.05) {
    const pick = Math.floor(rand() * len);
    out[pick] = { ...out[pick], enabled: true, level: 0.95, ratchet: 1 };
  }

  // Apply musical ties between adjacent active non-ratcheted steps
  for (let i = 0; i < len; i++) {
    const next = (i + 1) % len;
    if (
      out[i].enabled &&
      out[next].enabled &&
      out[i].ratchet === 1 &&
      out[next].ratchet === 1 &&
      rand() < tieProb
    ) {
      out[i] = { ...out[i], tieToNext: true };
    }
  }

  return normalizeSteps(out, len);
}
