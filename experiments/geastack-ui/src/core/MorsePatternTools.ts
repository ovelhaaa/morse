/**
 * MORSE M3.0 — Canonical Pattern Tools (GeaStack-strict, zero-alloc)
 *
 * Operates directly on the flat typed step arrays of `MorseMiniState` and
 * runs canonical articulation normalization (`normalizeBankChannel`) so every
 * transform (Clear, Fill, Invert, Shift L/R, Reverse, Copy A<->B, Swap A/B,
 * Randomize, Euclidean) produces valid musical patterns with zero stale ties.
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

function clampLen(len: number): number {
  const n = Math.round(len) | 0;
  return n < 1 ? 1 : n > ART_MAX_STEPS ? ART_MAX_STEPS : n;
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
  const len = clampLen(length);
  const k = pulses < 1 ? 1 : pulses > len ? len : pulses | 0;
  // Classic Bjorklund / Bresenham pulse distribution
  let bucket = 0;
  for (let i = 0; i < len; i++) {
    const o = baseOff + i;
    bucket += k;
    let active = 0;
    if (bucket >= len) {
      bucket -= len;
      active = 1;
    }
    en[o] = active;
    tie[o] = 0;
    rat[o] = 1;
    lvl[o] = active !== 0 && i === 0 ? ART_ACCENT_LEVEL : ART_NORMAL_LEVEL;
    gate[o] = -1.0;
  }
  // Ensure step 0 hits on downbeat by rotating right by 1 if step 0 was off and last step was on
  if (en[baseOff] === 0 && en[baseOff + len - 1] !== 0) {
    patternShift(en, tie, rat, lvl, gate, baseOff, len, 1);
  }
  normalizeBankChannel(en, tie, rat, lvl, gate, baseOff, len);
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
    // Deterministic xorshift32 (portable across JS & C++20!)
    seed ^= seed << 13;
    seed ^= seed >>> 17;
    seed ^= seed << 5;
    seed = seed >>> 0;
    const r0 = (seed & 0xffff) / 65535.0;

    seed ^= seed << 13;
    seed ^= seed >>> 17;
    seed ^= seed << 5;
    seed = seed >>> 0;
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
