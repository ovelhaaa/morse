import { MAX_STEPS, PackedPattern, Step, clamp } from './DspTypes';

/** Canonical musical articulation constants shared across Web, DSP, and Native UI. */
export const STACCATO_GATE_OVERRIDE = 0.25;
export const STACCATO_GATE_THRESHOLD = 0.40;
export const ACCENT_LEVEL_VALUE = 1.0;
export const NORMAL_LEVEL_VALUE = 0.85;
export const ACCENT_LEVEL_THRESHOLD = 0.94;

export interface PatternValidationResult {
  valid: boolean;
  violations: string[];
}

export function isStepStaccato(step: Pick<Step, 'enabled' | 'gateOverride'>): boolean {
  return (
    Boolean(step.enabled) &&
    step.gateOverride !== null &&
    Number.isFinite(step.gateOverride) &&
    step.gateOverride >= 0.0 &&
    step.gateOverride <= STACCATO_GATE_THRESHOLD
  );
}

/**
 * Normalizes a PackedPattern in-place for an active pattern length without destroying
 * steps beyond `length`, enforcing all MORSE articulation consistency rules:
 * - A tie cannot originate from or enter a muted step.
 * - A step with ratchet > 1 cannot have an incoming or outgoing tie.
 * - A step with an active outgoing tie cannot simultaneously have a Staccato gate override
 *   (<= 0.40); outgoing Tie dominates and clears the incompatible Staccato gate override.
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
      } else if (
        pattern.gateOverride[i] >= 0 &&
        pattern.gateOverride[i] <= STACCATO_GATE_THRESHOLD
      ) {
        pattern.gateOverride[i] = -1.0;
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
 * Immutable UI-level step normalization enforcing the exact same articulation rules.
 * Preserves steps beyond `length` and preserves recoverable properties on muted steps.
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
      } else if (
        out[i].gateOverride !== null &&
        out[i].gateOverride! <= STACCATO_GATE_THRESHOLD
      ) {
        out[i] = { ...out[i], gateOverride: null };
      }
    }
  }

  return out;
}

/**
 * Validates that a pattern obeys every canonical MORSE articulation invariant.
 */
export function validatePattern(
  steps: readonly Step[],
  length: number
): PatternValidationResult {
  const len = Math.round(clamp(length, 1, MAX_STEPS));
  const violations: string[] = [];

  for (let i = 0; i < len; i++) {
    const s = steps[i];
    if (!s) {
      violations.push(`step[${i}]: missing`);
      continue;
    }
    if (!Number.isFinite(s.level) || s.level < 0.0 || s.level > 1.0) {
      violations.push(`step[${i}]: level out of range (${s.level})`);
    }
    if (!Number.isInteger(s.ratchet) || s.ratchet < 1 || s.ratchet > 4) {
      violations.push(`step[${i}]: ratchet out of range (${s.ratchet})`);
    }
    if (
      s.gateOverride !== null &&
      (!Number.isFinite(s.gateOverride) || s.gateOverride < 0.01 || s.gateOverride > 1.0)
    ) {
      violations.push(`step[${i}]: gateOverride out of range (${s.gateOverride})`);
    }
    if (s.tieToNext) {
      const next = (i + 1) % len;
      const ns = steps[next];
      if (!s.enabled) {
        violations.push(`step[${i}]: outgoing tie on muted step`);
      }
      if (!ns || !ns.enabled) {
        violations.push(`step[${i}]: outgoing tie into muted step[${next}]`);
      }
      if (s.ratchet > 1) {
        violations.push(`step[${i}]: outgoing tie with ratchet=${s.ratchet}`);
      }
      if (ns && ns.ratchet > 1) {
        violations.push(`step[${i}]: outgoing tie into step[${next}] with ratchet=${ns.ratchet}`);
      }
      if (s.gateOverride !== null && s.gateOverride <= STACCATO_GATE_THRESHOLD) {
        violations.push(
          `step[${i}]: contradictory outgoing tie + staccato gateOverride=${s.gateOverride}`
        );
      }
    }
  }

  return { valid: violations.length === 0, violations };
}

/**
 * Toggle step enabled state and automatically clean up dependent incoming/outgoing ties.
 * Preserves recoverable properties (`level`, `ratchet`, `gateOverride`) when muting.
 */
export function setStepEnabled(
  steps: readonly Step[],
  index: number,
  enabled: boolean,
  length: number
): Step[] {
  const len = Math.round(clamp(length, 1, MAX_STEPS));
  const nextSteps = normalizeSteps(steps, len);
  if (index < 0 || index >= MAX_STEPS) return nextSteps;
  nextSteps[index] = {
    ...nextSteps[index],
    enabled,
    tieToNext: enabled ? nextSteps[index].tieToNext : false,
  };
  if (!enabled && index < len) {
    const prev = (index - 1 + len) % len;
    nextSteps[prev] = { ...nextSteps[prev], tieToNext: false };
  }
  return normalizeSteps(nextSteps, len);
}

/**
 * Toggle tie between step `index` and `(index + 1) % length`.
 * Canonical M2.7.1 contract when `tie = true`:
 *  - Auto-activates both `index` and `next = (index + 1) % length`.
 *  - Normalizes `ratchet = 1` on both `index` and `next`.
 *  - Clears incompatible Staccato (`gateOverride <= 0.40`) on `index` ONLY,
 *    preserving `next`'s gateOverride (including Staccato phrase endings!).
 *  - Preserves `level` (Accent/Normal) on both steps.
 *  - Supports cross-page `16 -> 17` and circular wrap `(len - 1) -> 0`.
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

  const curGate = nextSteps[index].gateOverride;
  const clearedStaccatoGate =
    curGate !== null && curGate <= STACCATO_GATE_THRESHOLD ? null : curGate;

  nextSteps[index] = {
    ...nextSteps[index],
    enabled: true,
    ratchet: 1,
    tieToNext: true,
    gateOverride: clearedStaccatoGate,
  };

  if (nextIdx !== index) {
    nextSteps[nextIdx] = {
      ...nextSteps[nextIdx],
      enabled: true,
      ratchet: 1,
    };
  }

  return normalizeSteps(nextSteps, len);
}

/**
 * Toggle Staccato on step `index`.
 * Canonical M2.7.1 contract:
 *  - `staccato = true`: enables `index`, sets `gateOverride = 0.25`, clears OUTGOING
 *    `tieToNext` on `index`, PRESERVES incoming tie from `prev`, PRESERVES `level`
 *    (Accent) and `ratchet`.
 *  - `staccato = false`: clears `gateOverride` to `null` ONLY if currently in the
 *    Staccato range (`<= 0.40`); never recreates previously removed ties.
 */
export function setStepStaccato(
  steps: readonly Step[],
  index: number,
  staccato: boolean,
  length: number
): Step[] {
  const len = Math.round(clamp(length, 1, MAX_STEPS));
  const nextSteps = normalizeSteps(steps, len);
  if (index < 0 || index >= MAX_STEPS) return nextSteps;

  if (staccato) {
    nextSteps[index] = {
      ...nextSteps[index],
      enabled: true,
      tieToNext: false,
      gateOverride: STACCATO_GATE_OVERRIDE,
    };
  } else {
    const curGate = nextSteps[index].gateOverride;
    if (curGate !== null && curGate <= STACCATO_GATE_THRESHOLD) {
      nextSteps[index] = {
        ...nextSteps[index],
        gateOverride: null,
      };
    }
  }

  return normalizeSteps(nextSteps, len);
}

/**
 * Set custom per-step gate override (or null for global gate).
 * If the override is in the Staccato range (`<= 0.40`), clears outgoing `tieToNext`
 * to maintain strict Tie vs Staccato consistency.
 */
export function setStepGateOverride(
  steps: readonly Step[],
  index: number,
  gateOverride: number | null,
  length: number
): Step[] {
  const len = Math.round(clamp(length, 1, MAX_STEPS));
  const nextSteps = normalizeSteps(steps, len);
  if (index < 0 || index >= MAX_STEPS) return nextSteps;

  const cleanGate =
    gateOverride === null || !Number.isFinite(gateOverride)
      ? null
      : clamp(gateOverride, 0.01, 1.0);
  const clearOutgoingTie = cleanGate !== null && cleanGate <= STACCATO_GATE_THRESHOLD;

  nextSteps[index] = {
    ...nextSteps[index],
    gateOverride: cleanGate,
    tieToNext: clearOutgoingTie ? false : nextSteps[index].tieToNext,
  };

  return normalizeSteps(nextSteps, len);
}

/**
 * Set Accent on step `index` (`accent = true` -> level 1.0, `false` -> level 0.85),
 * ensuring the step is enabled while preserving Tie, Ratchet, and Staccato.
 */
export function setStepAccent(
  steps: readonly Step[],
  index: number,
  accent: boolean,
  length: number
): Step[] {
  const len = Math.round(clamp(length, 1, MAX_STEPS));
  const nextSteps = normalizeSteps(steps, len);
  if (index < 0 || index >= MAX_STEPS) return nextSteps;

  nextSteps[index] = {
    ...nextSteps[index],
    enabled: true,
    level: accent ? ACCENT_LEVEL_VALUE : NORMAL_LEVEL_VALUE,
  };

  return normalizeSteps(nextSteps, len);
}

/**
 * Set ratchet on a step (1..4). If ratchet > 1, removes incoming and outgoing ties
 * while preserving `enabled`, `level`, and `gateOverride`.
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
