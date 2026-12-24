/**
 * MORSE M3.1 — Canonical Pattern Tools, Configurable Euclidean, Deterministic
 * Musical Mutate, and Multi-Step Selection Operations (GeaStack-strict)
 *
 * All operations mutate flat typed step arrays and run canonical articulation
 * normalization (`normalizeBankChannel`) so every transform produces valid
 * musical patterns with zero stale or dangling ties.
 */

import {
  ART_ACCENT_LEVEL,
  ART_MAX_STEPS,
  ART_NORMAL_LEVEL,
  ART_STACCATO_GATE,
  normalizeBankChannel,
} from './MorseArticulation';

export const TOOL_CLEAR = 0;
export const TOOL_FILL = 1;
export const TOOL_INVERT = 2;
export const TOOL_SHIFT_LEFT = 3;
export const TOOL_SHIFT_RIGHT = 4;
export const TOOL_REVERSE = 5;
export const TOOL_COPY_A_TO_B = 6;
export const TOOL_COPY_B_TO_A = 7;
export const TOOL_SWAP_AB = 8;
export const TOOL_RANDOMIZE = 9;
export const TOOL_EUCLIDEAN_5 = 10;
export const TOOL_EUCLIDEAN_7 = 11;
export const NUM_PATTERN_TOOLS = 12;

// Mutate feature & preservation bitmask flags
export const MUTATE_FLAG_ACTIVE = 1;
export const MUTATE_FLAG_LEVELS = 2;
export const MUTATE_FLAG_TIES = 4;
export const MUTATE_FLAG_STACCATO = 8;
export const MUTATE_FLAG_RATCHETS = 16;
export const MUTATE_FLAG_PRESERVE_DOWNBEAT = 32;
export const MUTATE_FLAG_PRESERVE_TIES = 64;
export const MUTATE_FLAG_PRESERVE_DENSITY = 128;

export const MUTATE_DEFAULT_FLAGS =
  MUTATE_FLAG_ACTIVE |
  MUTATE_FLAG_LEVELS |
  MUTATE_FLAG_STACCATO |
  MUTATE_FLAG_PRESERVE_DOWNBEAT;

// Multi-Step Selection Operations
export const SEL_OP_ACTIVATE = 0;
export const SEL_OP_MUTE = 1;
export const SEL_OP_ACCENT = 2;
export const SEL_OP_STACCATO = 3;
export const SEL_OP_LEVEL_UP = 4;
export const SEL_OP_LEVEL_DOWN = 5;
export const SEL_OP_RATCHET = 6;
export const SEL_OP_CLEAR_ART = 7;
export const SEL_OP_REVERSE = 8;
export const SEL_OP_SHIFT_LEFT = 9;
export const SEL_OP_SHIFT_RIGHT = 10;
export const SEL_OP_DUPLICATE = 11;
export const SEL_OP_COPY = 12;
export const SEL_OP_PASTE = 13;
export const NUM_SEL_OPS = 14;

export function getPatternToolLabel(toolId: number): string {
  if (toolId === TOOL_CLEAR) return 'CLEAR';
  if (toolId === TOOL_FILL) return 'FILL';
  if (toolId === TOOL_INVERT) return 'INVERT';
  if (toolId === TOOL_SHIFT_LEFT) return 'SHIFT <';
  if (toolId === TOOL_SHIFT_RIGHT) return 'SHIFT >';
  if (toolId === TOOL_REVERSE) return 'REVERSE';
  if (toolId === TOOL_COPY_A_TO_B) return 'COPY A>B';
  if (toolId === TOOL_COPY_B_TO_A) return 'COPY B>A';
  if (toolId === TOOL_SWAP_AB) return 'SWAP A/B';
  if (toolId === TOOL_RANDOMIZE) return 'RANDOM';
  if (toolId === TOOL_EUCLIDEAN_5) return 'EUCLID 5';
  if (toolId === TOOL_EUCLIDEAN_7) return 'EUCLID 7';
  return 'TOOL';
}

export function getSelectionOpLabel(opId: number): string {
  if (opId === SEL_OP_ACTIVATE) return 'ACTIVATE';
  if (opId === SEL_OP_MUTE) return 'MUTE';
  if (opId === SEL_OP_ACCENT) return 'ACCENT';
  if (opId === SEL_OP_STACCATO) return 'STACCATO';
  if (opId === SEL_OP_LEVEL_UP) return 'LVL +15%';
  if (opId === SEL_OP_LEVEL_DOWN) return 'LVL -15%';
  if (opId === SEL_OP_RATCHET) return 'RATCHET+';
  if (opId === SEL_OP_CLEAR_ART) return 'CLR ART';
  if (opId === SEL_OP_REVERSE) return 'REVERSE';
  if (opId === SEL_OP_SHIFT_LEFT) return 'SHIFT <';
  if (opId === SEL_OP_SHIFT_RIGHT) return 'SHIFT >';
  if (opId === SEL_OP_DUPLICATE) return 'DUPLICATE';
  if (opId === SEL_OP_COPY) return 'COPY SEL';
  if (opId === SEL_OP_PASTE) return 'PASTE';
  return 'OP';
}

function clampLen(len: number): number {
  const n = Math.round(len) | 0;
  return n < 1 ? 1 : n > ART_MAX_STEPS ? ART_MAX_STEPS : n;
}

function nextXorShift32(seedIn: number): number {
  let s = (seedIn >>> 0) || 0x13579bdf;
  s ^= s << 13;
  s ^= s >>> 17;
  s ^= s << 5;
  return (s >>> 0) || 0x2468ace1;
}

export function patternClear(
  en: Uint8Array,
  tie: Uint8Array,
  rat: Uint8Array,
  lvl: Float64Array,
  gate: Float64Array,
  baseOff: number,
  length: number
): void {
  const len = clampLen(length);
  for (let i = 0; i < len; i++) {
    const o = baseOff + i;
    en[o] = 0;
    tie[o] = 0;
    rat[o] = 1;
    lvl[o] = ART_NORMAL_LEVEL;
    gate[o] = -1.0;
  }
}

export function patternFill(
  en: Uint8Array,
  tie: Uint8Array,
  rat: Uint8Array,
  lvl: Float64Array,
  gate: Float64Array,
  baseOff: number,
  length: number
): void {
  const len = clampLen(length);
  for (let i = 0; i < len; i++) {
    const o = baseOff + i;
    en[o] = 1;
    tie[o] = 0;
    rat[o] = 1;
    lvl[o] = (i % 4) === 0 ? ART_ACCENT_LEVEL : ART_NORMAL_LEVEL;
    gate[o] = -1.0;
  }
}

export function patternInvert(
  en: Uint8Array,
  tie: Uint8Array,
  rat: Uint8Array,
  lvl: Float64Array,
  gate: Float64Array,
  baseOff: number,
  length: number
): void {
  const len = clampLen(length);
  for (let i = 0; i < len; i++) {
    const o = baseOff + i;
    en[o] = en[o] !== 0 ? 0 : 1;
    tie[o] = 0;
  }
  normalizeBankChannel(en, tie, rat, lvl, gate, baseOff, len);
}

export function patternShift(
  en: Uint8Array,
  tie: Uint8Array,
  rat: Uint8Array,
  lvl: Float64Array,
  gate: Float64Array,
  baseOff: number,
  length: number,
  delta: number
): void {
  const len = clampLen(length);
  if (len <= 1) return;
  const shift = ((delta % len) + len) % len;
  if (shift === 0) return;

  const tmpEn = new Uint8Array(ART_MAX_STEPS);
  const tmpTie = new Uint8Array(ART_MAX_STEPS);
  const tmpRat = new Uint8Array(ART_MAX_STEPS);
  const tmpLvl = new Float64Array(ART_MAX_STEPS);
  const tmpGate = new Float64Array(ART_MAX_STEPS);

  for (let i = 0; i < len; i++) {
    const src = (i - shift + len) % len;
    const so = baseOff + src;
    tmpEn[i] = en[so];
    tmpTie[i] = tie[so];
    tmpRat[i] = rat[so];
    tmpLvl[i] = lvl[so];
    tmpGate[i] = gate[so];
  }
  for (let i = 0; i < len; i++) {
    const o = baseOff + i;
    en[o] = tmpEn[i];
    tie[o] = tmpTie[i];
    rat[o] = tmpRat[i];
    lvl[o] = tmpLvl[i];
    gate[o] = tmpGate[i];
  }
  normalizeBankChannel(en, tie, rat, lvl, gate, baseOff, len);
}

export function patternReverse(
  en: Uint8Array,
  tie: Uint8Array,
  rat: Uint8Array,
  lvl: Float64Array,
  gate: Float64Array,
  baseOff: number,
  length: number
): void {
  const len = clampLen(length);
  if (len <= 1) return;

  const tmpEn = new Uint8Array(ART_MAX_STEPS);
  const tmpTie = new Uint8Array(ART_MAX_STEPS);
  const tmpRat = new Uint8Array(ART_MAX_STEPS);
  const tmpLvl = new Float64Array(ART_MAX_STEPS);
  const tmpGate = new Float64Array(ART_MAX_STEPS);

  for (let i = 0; i < len; i++) {
    const src = len - 1 - i;
    const so = baseOff + src;
    tmpEn[i] = en[so];
    tmpTie[i] = 0;
    tmpRat[i] = rat[so];
    tmpLvl[i] = lvl[so];
    tmpGate[i] = gate[so];
  }
  for (let i = 0; i < len; i++) {
    const o = baseOff + i;
    en[o] = tmpEn[i];
    tie[o] = tmpTie[i];
    rat[o] = tmpRat[i];
    lvl[o] = tmpLvl[i];
    gate[o] = tmpGate[i];
  }
  normalizeBankChannel(en, tie, rat, lvl, gate, baseOff, len);
}

/**
 * Configurable Euclidean Pattern Generator (M3.1).
 * Distributes `pulses` evenly across `steps` (`1..32`), aligns pulse 0 to step 0,
 * applies circular `rotation` (`0..steps-1`), optionally preserves existing step
 * levels/accents (`keepLevels !== 0`), and normalizes articulations.
 */
export function patternEuclideanConfig(
  en: Uint8Array,
  tie: Uint8Array,
  rat: Uint8Array,
  lvl: Float64Array,
  gate: Float64Array,
  baseOff: number,
  steps: number,
  pulses: number,
  rotation: number,
  keepLevels: number
): void {
  const len = clampLen(steps);
  const k = pulses < 0 ? 0 : pulses > len ? len : (pulses | 0);
  const rot = ((Math.round(rotation) % len) + len) % len;

  const rawActive = new Uint8Array(ART_MAX_STEPS);
  if (k === 0) {
    for (let i = 0; i < len; i++) rawActive[i] = 0;
  } else if (k === len) {
    for (let i = 0; i < len; i++) rawActive[i] = 1;
  } else {
    // Bjorklund / Bresenham distribution anchored with pulse on step 0
    let bucket = len - k;
    for (let i = 0; i < len; i++) {
      bucket += k;
      if (bucket >= len) {
        bucket -= len;
        rawActive[i] = 1;
      } else {
        rawActive[i] = 0;
      }
    }
  }

  for (let i = 0; i < len; i++) {
    const srcIdx = (i - rot + len) % len;
    const active = rawActive[srcIdx];
    const o = baseOff + i;
    en[o] = active;
    tie[o] = 0;
    rat[o] = 1;
    gate[o] = -1.0;
    if (keepLevels === 0) {
      lvl[o] = active !== 0 && i === 0 ? ART_ACCENT_LEVEL : ART_NORMAL_LEVEL;
    } else if (active !== 0 && lvl[o] < 0.15) {
      lvl[o] = ART_NORMAL_LEVEL;
    }
  }
  normalizeBankChannel(en, tie, rat, lvl, gate, baseOff, len);
}

export function patternEuclidean(
  en: Uint8Array,
  tie: Uint8Array,
  rat: Uint8Array,
  lvl: Float64Array,
  gate: Float64Array,
  baseOff: number,
  length: number,
  pulses: number
): void {
  patternEuclideanConfig(en, tie, rat, lvl, gate, baseOff, length, pulses, 0, 0);
}

/**
 * Controlled Musical Pattern Mutate (M3.2 — strict preservation invariants).
 *
 * Reads from `src*` (indexed `0..length-1`), writes mutated result to `dst*`
 * at `baseOff..baseOff+length-1`.
 *
 * Guarantees:
 *  - `amountPct <= 0` produces a bit-exact copy of `src*` (0 changes!).
 *  - Deterministic across TS and C++20 for identical `(src, amountPct, flags, seedIn)`.
 *  - `PRESERVE_TIES`: pre-identifies all valid source tie phrases (start, middle,
 *    end, circular wrap `(len-1)->0`, cross-page `16->17`, all-tied, odd lengths).
 *    Participants cannot be flipped/swapped in active state, lose their tie, get
 *    `ratchet > 1`, or receive incompatible staccato on outgoing tie steps. Level
 *    mutations inside tie groups remain permitted when `MUTATE_FLAG_LEVELS` is on.
 *  - `PRESERVE_DENSITY`: builds explicit eligible active/inactive pools excluding
 *    protected steps (`inTieGroup`, downbeat) and only swaps between eligible pairs.
 *    If no eligible swap pair exists, performs 0 swaps (never violates preservation).
 *  - `PRESERVE_DOWNBEAT`: preserves exact original `srcEn[0]` (both ON and OFF).
 *  - Runs canonical `normalizeBankChannel` when `amountPct > 0`.
 */
export function patternMutateFromSnapshot(
  srcEn: Uint8Array,
  srcTie: Uint8Array,
  srcRat: Uint8Array,
  srcLvl: Float64Array,
  srcGate: Float64Array,
  dstEn: Uint8Array,
  dstTie: Uint8Array,
  dstRat: Uint8Array,
  dstLvl: Float64Array,
  dstGate: Float64Array,
  baseOff: number,
  length: number,
  amountPct: number,
  flags: number,
  seedIn: number
): void {
  const len = clampLen(length);
  const clampedAmt = amountPct < 0 ? 0 : amountPct > 100 ? 100 : amountPct;

  // Copy source into destination first
  for (let i = 0; i < len; i++) {
    const o = baseOff + i;
    dstEn[o] = srcEn[i];
    dstTie[o] = srcTie[i];
    dstRat[o] = srcRat[i];
    dstLvl[o] = srcLvl[i];
    dstGate[o] = srcGate[i];
  }

  // Amount 0% => guaranteed bit-exact identity
  if (clampedAmt <= 0.0) {
    return;
  }

  const prob = clampedAmt * 0.01;
  const mutActive = (flags & MUTATE_FLAG_ACTIVE) !== 0;
  const mutLevels = (flags & MUTATE_FLAG_LEVELS) !== 0;
  const mutTies = (flags & MUTATE_FLAG_TIES) !== 0;
  const mutStac = (flags & MUTATE_FLAG_STACCATO) !== 0;
  const mutRat = (flags & MUTATE_FLAG_RATCHETS) !== 0;
  const preserveDownbeat = (flags & MUTATE_FLAG_PRESERVE_DOWNBEAT) !== 0;
  const preserveTies = (flags & MUTATE_FLAG_PRESERVE_TIES) !== 0;
  const preserveDensity = (flags & MUTATE_FLAG_PRESERVE_DENSITY) !== 0;

  let seed = (seedIn >>> 0) || 0x51a7c329;

  // Pre-identify all valid source tie phrases (handles chains, circular wrap,
  // cross-page 16->17, all-tied, odd lengths; len === 1 has no valid ties).
  const inTieGroup = new Uint8Array(ART_MAX_STEPS);
  const hasOutgoingTie = new Uint8Array(ART_MAX_STEPS);
  if (len >= 2) {
    for (let i = 0; i < len; i++) {
      const nxt = (i + 1) % len;
      if (
        srcEn[i] !== 0 &&
        srcTie[i] !== 0 &&
        srcEn[nxt] !== 0 &&
        srcRat[i] === 1 &&
        srcRat[nxt] === 1
      ) {
        inTieGroup[i] = 1;
        inTieGroup[nxt] = 1;
        hasOutgoingTie[i] = 1;
      }
    }
  }

  // Steps whose active state is protected by preservation flags
  const lockedActive = new Uint8Array(ART_MAX_STEPS);
  let origActiveCount = 0;
  for (let i = 0; i < len; i++) {
    if (srcEn[i] !== 0) origActiveCount += 1;
    if ((preserveDownbeat && i === 0) || (preserveTies && inTieGroup[i] !== 0)) {
      lockedActive[i] = 1;
    }
  }

  // 1. Active step flips (or eligible-only density-preserving swaps)
  if (mutActive) {
    if (preserveDensity) {
      const eligActive = new Uint8Array(ART_MAX_STEPS);
      const eligInactive = new Uint8Array(ART_MAX_STEPS);
      let eligActiveCount = 0;
      let eligInactiveCount = 0;
      for (let i = 0; i < len; i++) {
        if (lockedActive[i] !== 0) continue;
        if (dstEn[baseOff + i] !== 0) {
          eligActive[eligActiveCount] = i;
          eligActiveCount += 1;
        } else {
          eligInactive[eligInactiveCount] = i;
          eligInactiveCount += 1;
        }
      }

      const eligTotal = eligActiveCount + eligInactiveCount;
      if (eligActiveCount > 0 && eligInactiveCount > 0) {
        const swaps = Math.max(0, Math.round(eligTotal * prob * 0.45));
        for (let k = 0; k < swaps; k++) {
          seed = nextXorShift32(seed);
          const ai = seed % eligActiveCount;
          seed = nextXorShift32(seed);
          const bi = seed % eligInactiveCount;
          const idxA = eligActive[ai];
          const idxB = eligInactive[bi];
          const oa = baseOff + idxA;
          const ob = baseOff + idxB;

          dstEn[oa] = 0;
          dstEn[ob] = 1;
          dstTie[oa] = 0;
          dstRat[oa] = 1;
          if (!preserveTies) {
            dstTie[ob] = 0;
          }
          if (dstLvl[ob] < 0.25) dstLvl[ob] = ART_NORMAL_LEVEL;

          // Keep eligible pools synchronized
          eligActive[ai] = idxB;
          eligInactive[bi] = idxA;
        }
      }
    } else {
      for (let i = 0; i < len; i++) {
        if (lockedActive[i] !== 0) continue;
        seed = nextXorShift32(seed);
        const r = (seed & 0xffff) / 65535.0;
        if (r < prob * 0.55) {
          const o = baseOff + i;
          const nextEn = dstEn[o] !== 0 ? 0 : 1;
          dstEn[o] = nextEn;
          if (nextEn === 0) {
            dstTie[o] = 0;
            dstRat[o] = 1;
          } else if (dstLvl[o] < 0.25) {
            dstLvl[o] = ART_NORMAL_LEVEL;
          }
        }
      }
      // Avoid accidental all-silent result unless source was silent,
      // strictly respecting lockedActive (never violate preserveDownbeat).
      if (origActiveCount > 0) {
        let curActive = 0;
        for (let i = 0; i < len; i++) {
          if (dstEn[baseOff + i] !== 0) curActive += 1;
        }
        if (curActive === 0) {
          let fallbackIdx = -1;
          for (let i = 0; i < len; i++) {
            if (lockedActive[i] === 0) {
              fallbackIdx = i;
              break;
            }
          }
          if (fallbackIdx >= 0) {
            dstEn[baseOff + fallbackIdx] = 1;
            dstLvl[baseOff + fallbackIdx] = ART_ACCENT_LEVEL;
          }
        }
      }
    }
  }

  // 2. Per-step level, tie, staccato, ratchet musical variations
  for (let i = 0; i < len; i++) {
    const o = baseOff + i;
    if (dstEn[o] === 0) continue;
    const stepInProtectedTie = preserveTies && inTieGroup[i] !== 0;
    const stepHasProtectedOutTie = preserveTies && hasOutgoingTie[i] !== 0;

    if (mutLevels) {
      seed = nextXorShift32(seed);
      const rRoll = (seed & 0xffff) / 65535.0;
      seed = nextXorShift32(seed);
      const rDir = ((seed & 0xffff) / 65535.0) * 2.0 - 1.0;
      if (rRoll < prob) {
        const delta = rDir * (0.12 + 0.35 * prob);
        let nl = dstLvl[o] + delta;
        if (nl < 0.25) nl = 0.25;
        if (nl > 1.0) nl = 1.0;
        dstLvl[o] = nl;
      }
    }

    if (mutTies && !preserveTies) {
      seed = nextXorShift32(seed);
      const rTie = (seed & 0xffff) / 65535.0;
      if (rTie < prob * 0.30) {
        const nextIdx = (i + 1) % len;
        if (dstEn[baseOff + nextIdx] !== 0 && dstRat[o] === 1 && dstRat[baseOff + nextIdx] === 1) {
          dstTie[o] = dstTie[o] !== 0 ? 0 : 1;
          if (dstTie[o] !== 0 && dstGate[o] >= 0.0 && dstGate[o] <= 0.40) {
            dstGate[o] = -1.0;
          }
        }
      }
    }

    if (mutStac && !stepHasProtectedOutTie) {
      seed = nextXorShift32(seed);
      const rStac = (seed & 0xffff) / 65535.0;
      if (rStac < prob * 0.32 && dstTie[o] === 0) {
        const isStac = dstGate[o] >= 0.0 && dstGate[o] <= 0.40;
        dstGate[o] = isStac ? -1.0 : ART_STACCATO_GATE;
      }
    }

    if (mutRat && !stepInProtectedTie) {
      seed = nextXorShift32(seed);
      const rRat = (seed & 0xffff) / 65535.0;
      if (rRat < prob * 0.22 && dstTie[o] === 0) {
        const prevIdx = (i - 1 + len) % len;
        const hasIncomingTie = len >= 2 && dstTie[baseOff + prevIdx] !== 0;
        if (!hasIncomingTie) {
          seed = nextXorShift32(seed);
          const choice = (seed & 3);
          dstRat[o] = choice === 0 ? 1 : choice === 1 ? 2 : choice === 2 ? 2 : 3;
        }
      }
    }
  }

  // Final preservation invariants before canonical normalization
  if (preserveDownbeat) {
    dstEn[baseOff] = srcEn[0];
    if (srcEn[0] === 0) {
      dstTie[baseOff] = 0;
      dstRat[baseOff] = 1;
    }
  }
  if (preserveTies && len >= 2) {
    for (let i = 0; i < len; i++) {
      if (hasOutgoingTie[i] !== 0) {
        const nxt = (i + 1) % len;
        const o = baseOff + i;
        const no = baseOff + nxt;
        dstEn[o] = 1;
        dstEn[no] = 1;
        dstTie[o] = 1;
        dstRat[o] = 1;
        dstRat[no] = 1;
        if (dstGate[o] >= 0.0 && dstGate[o] <= 0.40) {
          dstGate[o] = -1.0;
        }
      }
    }
  }

  normalizeBankChannel(dstEn, dstTie, dstRat, dstLvl, dstGate, baseOff, len);
}

export function patternRandomize(
  en: Uint8Array,
  tie: Uint8Array,
  rat: Uint8Array,
  lvl: Float64Array,
  gate: Float64Array,
  baseOff: number,
  length: number,
  seedIn: number
): number {
  const len = clampLen(length);
  let seed = (seedIn >>> 0) || 0x13579bdf;
  for (let i = 0; i < len; i++) {
    seed = nextXorShift32(seed);
    const r0 = (seed & 0xffff) / 65535.0;

    seed = nextXorShift32(seed);
    const r1 = (seed & 0xffff) / 65535.0;

    const o = baseOff + i;
    const active = r0 < 0.62 ? 1 : 0;
    en[o] = active;
    tie[o] = active !== 0 && r1 < 0.16 ? 1 : 0;
    rat[o] = active !== 0 && r1 > 0.90 ? 2 : 1;
    lvl[o] = active !== 0 ? (r1 > 0.72 ? ART_ACCENT_LEVEL : 0.65 + r0 * 0.25) : ART_NORMAL_LEVEL;
    gate[o] = active !== 0 && tie[o] === 0 && r1 > 0.20 && r1 < 0.34 ? ART_STACCATO_GATE : -1.0;
  }
  normalizeBankChannel(en, tie, rat, lvl, gate, baseOff, len);
  return seed;
}

/**
 * Multi-Step Selection Batch Operations (M3.1).
 * Operates on inclusive step range `[rangeStart..rangeEnd]` within `0..length-1`,
 * always normalizing boundary Ties across the full active pattern afterwards.
 */
export function applySelectionRangeOp(
  en: Uint8Array,
  tie: Uint8Array,
  rat: Uint8Array,
  lvl: Float64Array,
  gate: Float64Array,
  baseOff: number,
  length: number,
  rangeStart: number,
  rangeEnd: number,
  opId: number
): boolean {
  const len = clampLen(length);
  const s0 = rangeStart < 0 ? 0 : rangeStart >= len ? len - 1 : (rangeStart | 0);
  const s1 = rangeEnd < s0 ? s0 : rangeEnd >= len ? len - 1 : (rangeEnd | 0);
  const span = s1 - s0 + 1;
  if (span <= 0) return false;

  if (opId === SEL_OP_ACTIVATE) {
    for (let i = s0; i <= s1; i++) {
      const o = baseOff + i;
      en[o] = 1;
      if (lvl[o] < 0.15) lvl[o] = ART_NORMAL_LEVEL;
    }
  } else if (opId === SEL_OP_MUTE) {
    for (let i = s0; i <= s1; i++) {
      const o = baseOff + i;
      en[o] = 0;
      tie[o] = 0;
      rat[o] = 1;
      gate[o] = -1.0;
    }
  } else if (opId === SEL_OP_ACCENT) {
    let allAcc = true;
    for (let i = s0; i <= s1; i++) {
      const o = baseOff + i;
      if (en[o] === 0 || lvl[o] < 0.94) {
        allAcc = false;
        break;
      }
    }
    const targetLvl = allAcc ? ART_NORMAL_LEVEL : ART_ACCENT_LEVEL;
    for (let i = s0; i <= s1; i++) {
      const o = baseOff + i;
      en[o] = 1;
      lvl[o] = targetLvl;
    }
  } else if (opId === SEL_OP_STACCATO) {
    let allStac = true;
    for (let i = s0; i <= s1; i++) {
      const o = baseOff + i;
      if (en[o] === 0 || gate[o] < 0.0 || gate[o] > 0.40) {
        allStac = false;
        break;
      }
    }
    for (let i = s0; i <= s1; i++) {
      const o = baseOff + i;
      if (allStac) {
        gate[o] = -1.0;
      } else {
        en[o] = 1;
        tie[o] = 0;
        gate[o] = ART_STACCATO_GATE;
      }
    }
  } else if (opId === SEL_OP_LEVEL_UP || opId === SEL_OP_LEVEL_DOWN) {
    const delta = opId === SEL_OP_LEVEL_UP ? 0.15 : -0.15;
    for (let i = s0; i <= s1; i++) {
      const o = baseOff + i;
      if (en[o] !== 0) {
        let nl = lvl[o] + delta;
        if (nl < 0.10) nl = 0.10;
        if (nl > 1.0) nl = 1.0;
        lvl[o] = nl;
      }
    }
  } else if (opId === SEL_OP_RATCHET) {
    const firstRat = rat[baseOff + s0];
    const nextRat = (firstRat % 4) + 1;
    for (let i = s0; i <= s1; i++) {
      const o = baseOff + i;
      if (nextRat > 1) {
        en[o] = 1;
        tie[o] = 0;
      }
      rat[o] = nextRat;
    }
  } else if (opId === SEL_OP_CLEAR_ART) {
    for (let i = s0; i <= s1; i++) {
      const o = baseOff + i;
      tie[o] = 0;
      rat[o] = 1;
      gate[o] = -1.0;
      if (en[o] !== 0) lvl[o] = ART_NORMAL_LEVEL;
    }
  } else if (opId === SEL_OP_REVERSE) {
    if (span <= 1) return false;
    const tmpEn = new Uint8Array(ART_MAX_STEPS);
    const tmpRat = new Uint8Array(ART_MAX_STEPS);
    const tmpLvl = new Float64Array(ART_MAX_STEPS);
    const tmpGate = new Float64Array(ART_MAX_STEPS);
    for (let k = 0; k < span; k++) {
      const so = baseOff + (s1 - k);
      tmpEn[k] = en[so];
      tmpRat[k] = rat[so];
      tmpLvl[k] = lvl[so];
      tmpGate[k] = gate[so];
    }
    for (let k = 0; k < span; k++) {
      const o = baseOff + s0 + k;
      en[o] = tmpEn[k];
      tie[o] = 0;
      rat[o] = tmpRat[k];
      lvl[o] = tmpLvl[k];
      gate[o] = tmpGate[k];
    }
  } else if (opId === SEL_OP_SHIFT_LEFT || opId === SEL_OP_SHIFT_RIGHT) {
    if (span <= 1) return false;
    const delta = opId === SEL_OP_SHIFT_RIGHT ? 1 : -1;
    const shift = ((delta % span) + span) % span;
    const tmpEn = new Uint8Array(ART_MAX_STEPS);
    const tmpTie = new Uint8Array(ART_MAX_STEPS);
    const tmpRat = new Uint8Array(ART_MAX_STEPS);
    const tmpLvl = new Float64Array(ART_MAX_STEPS);
    const tmpGate = new Float64Array(ART_MAX_STEPS);
    for (let k = 0; k < span; k++) {
      const srcK = (k - shift + span) % span;
      const so = baseOff + s0 + srcK;
      tmpEn[k] = en[so];
      tmpTie[k] = tie[so];
      tmpRat[k] = rat[so];
      tmpLvl[k] = lvl[so];
      tmpGate[k] = gate[so];
    }
    for (let k = 0; k < span; k++) {
      const o = baseOff + s0 + k;
      en[o] = tmpEn[k];
      tie[o] = tmpTie[k];
      rat[o] = tmpRat[k];
      lvl[o] = tmpLvl[k];
      gate[o] = tmpGate[k];
    }
    // Clear trailing tie exiting the shifted slice cleanly
    tie[baseOff + s1] = 0;
  } else if (opId === SEL_OP_DUPLICATE) {
    // Duplicate [s0..s1] immediately after s1 (clamped to active length)
    const dstStart = s1 + 1;
    if (dstStart >= len) return false;
    for (let k = 0; k < span && dstStart + k < len; k++) {
      const so = baseOff + s0 + k;
      const d = baseOff + dstStart + k;
      en[d] = en[so];
      tie[d] = k < span - 1 ? tie[so] : 0;
      rat[d] = rat[so];
      lvl[d] = lvl[so];
      gate[d] = gate[so];
    }
  } else {
    return false;
  }

  normalizeBankChannel(en, tie, rat, lvl, gate, baseOff, len);
  return true;
}

export function copyBankChannel(
  en: Uint8Array,
  tie: Uint8Array,
  rat: Uint8Array,
  lvl: Float64Array,
  gate: Float64Array,
  srcBase: number,
  dstBase: number
): void {
  for (let i = 0; i < ART_MAX_STEPS; i++) {
    const s = srcBase + i;
    const d = dstBase + i;
    en[d] = en[s];
    tie[d] = tie[s];
    rat[d] = rat[s];
    lvl[d] = lvl[s];
    gate[d] = gate[s];
  }
}

export function swapBankChannels(
  en: Uint8Array,
  tie: Uint8Array,
  rat: Uint8Array,
  lvl: Float64Array,
  gate: Float64Array,
  baseA: number,
  baseB: number
): void {
  for (let i = 0; i < ART_MAX_STEPS; i++) {
    const a = baseA + i;
    const b = baseB + i;
    const te = en[a]; en[a] = en[b]; en[b] = te;
    const tt = tie[a]; tie[a] = tie[b]; tie[b] = tt;
    const tr = rat[a]; rat[a] = rat[b]; rat[b] = tr;
    const tl = lvl[a]; lvl[a] = lvl[b]; lvl[b] = tl;
    const tg = gate[a]; gate[a] = gate[b]; gate[b] = tg;
  }
}
