import { describe, expect, it } from 'vitest';
import {
  MUTATE_FLAG_ACTIVE,
  MUTATE_FLAG_LEVELS,
  MUTATE_FLAG_PRESERVE_DENSITY,
  MUTATE_FLAG_PRESERVE_DOWNBEAT,
  MUTATE_FLAG_PRESERVE_TIES,
  MUTATE_FLAG_RATCHETS,
  MUTATE_FLAG_STACCATO,
  MUTATE_FLAG_TIES,
  patternMutateFromSnapshot,
} from '../../experiments/geastack-ui/src/core/MorsePatternTools';
import {
  ART_MAX_STEPS,
  ART_NORMAL_LEVEL,
  normalizeBankChannel,
} from '../../experiments/geastack-ui/src/core/MorseArticulation';

interface StepPattern {
  en: Uint8Array;
  tie: Uint8Array;
  rat: Uint8Array;
  lvl: Float64Array;
  gate: Float64Array;
  length: number;
}

function makePattern(length: number, activeSteps1Based: number[], tieStarts1Based: number[]): StepPattern {
  const en = new Uint8Array(ART_MAX_STEPS);
  const tie = new Uint8Array(ART_MAX_STEPS);
  const rat = new Uint8Array(ART_MAX_STEPS);
  const lvl = new Float64Array(ART_MAX_STEPS);
  const gate = new Float64Array(ART_MAX_STEPS);
  for (let i = 0; i < ART_MAX_STEPS; i++) {
    rat[i] = 1;
    lvl[i] = ART_NORMAL_LEVEL;
    gate[i] = -1.0;
  }
  for (const s of activeSteps1Based) {
    en[s - 1] = 1;
  }
  for (const t of tieStarts1Based) {
    tie[t - 1] = 1;
  }
  normalizeBankChannel(en, tie, rat, lvl, gate, 0, length);
  return { en, tie, rat, lvl, gate, length };
}

function collectValidTiePairs(p: StepPattern): Array<[number, number]> {
  const pairs: Array<[number, number]> = [];
  const len = p.length;
  if (len < 2) return pairs;
  for (let i = 0; i < len; i++) {
    const nxt = (i + 1) % len;
    if (p.en[i] !== 0 && p.tie[i] !== 0 && p.en[nxt] !== 0 && p.rat[i] === 1 && p.rat[nxt] === 1) {
      pairs.push([i, nxt]);
    }
  }
  return pairs;
}

function runMutate(src: StepPattern, amountPct: number, flags: number, seed: number): StepPattern {
  const dstEn = new Uint8Array(ART_MAX_STEPS);
  const dstTie = new Uint8Array(ART_MAX_STEPS);
  const dstRat = new Uint8Array(ART_MAX_STEPS);
  const dstLvl = new Float64Array(ART_MAX_STEPS);
  const dstGate = new Float64Array(ART_MAX_STEPS);
  patternMutateFromSnapshot(
    src.en,
    src.tie,
    src.rat,
    src.lvl,
    src.gate,
    dstEn,
    dstTie,
    dstRat,
    dstLvl,
    dstGate,
    0,
    src.length,
    amountPct,
    flags,
    seed
  );
  return { en: dstEn, tie: dstTie, rat: dstRat, lvl: dstLvl, gate: dstGate, length: src.length };
}

function countTieGroupViolations(src: StepPattern, dst: StepPattern): number {
  const pairs = collectValidTiePairs(src);
  let broken = 0;
  for (const [a, b] of pairs) {
    if (
      dst.en[a] === 0 ||
      dst.en[b] === 0 ||
      dst.tie[a] === 0 ||
      dst.rat[a] !== 1 ||
      dst.rat[b] !== 1 ||
      (dst.gate[a] >= 0.0 && dst.gate[a] <= 0.40)
    ) {
      broken++;
    }
  }
  return broken;
}

function countActive(p: StepPattern): number {
  let c = 0;
  for (let i = 0; i < p.length; i++) if (p.en[i] !== 0) c++;
  return c;
}

describe('M3.2 Mutate Keep Tie Groups — 1000-seed invariant verification', () => {
  it('Audit case (Length=16, Amount=25%, ties 1->2,5->6,9->10,13->14): 0 violations across 1000 seeds (Keep Density OFF)', () => {
    const src = makePattern(16, [1, 2, 5, 6, 9, 10, 13, 14], [1, 5, 9, 13]);
    const flags =
      MUTATE_FLAG_ACTIVE |
      MUTATE_FLAG_LEVELS |
      MUTATE_FLAG_TIES |
      MUTATE_FLAG_STACCATO |
      MUTATE_FLAG_RATCHETS |
      MUTATE_FLAG_PRESERVE_TIES;

    let failedSeeds = 0;
    for (let seed = 1; seed <= 1000; seed++) {
      const dst = runMutate(src, 25, flags, seed);
      if (countTieGroupViolations(src, dst) > 0) failedSeeds++;
    }
    expect(failedSeeds).toBe(0);
  });

  it('Audit case (Length=16, Amount=25%, ties 1->2,5->6,9->10,13->14): 0 violations across 1000 seeds (Keep Density ON)', () => {
    const src = makePattern(16, [1, 2, 5, 6, 9, 10, 13, 14], [1, 5, 9, 13]);
    const flags =
      MUTATE_FLAG_ACTIVE |
      MUTATE_FLAG_LEVELS |
      MUTATE_FLAG_TIES |
      MUTATE_FLAG_STACCATO |
      MUTATE_FLAG_RATCHETS |
      MUTATE_FLAG_PRESERVE_TIES |
      MUTATE_FLAG_PRESERVE_DENSITY;

    const origDensity = countActive(src);
    let failedTieSeeds = 0;
    let failedDensitySeeds = 0;
    for (let seed = 1; seed <= 1000; seed++) {
      const dst = runMutate(src, 25, flags, seed);
      if (countTieGroupViolations(src, dst) > 0) failedTieSeeds++;
      if (countActive(dst) !== origDensity) failedDensitySeeds++;
    }
    expect(failedTieSeeds).toBe(0);
    expect(failedDensitySeeds).toBe(0);
  });

  it('Preserves ties + density + downbeat (ON and OFF) across amounts 0/25/50/100%, circular wrap, cross-page, all-tied, odd lengths, len=1', () => {
    const allFlags =
      MUTATE_FLAG_ACTIVE |
      MUTATE_FLAG_LEVELS |
      MUTATE_FLAG_TIES |
      MUTATE_FLAG_STACCATO |
      MUTATE_FLAG_RATCHETS |
      MUTATE_FLAG_PRESERVE_TIES |
      MUTATE_FLAG_PRESERVE_DENSITY |
      MUTATE_FLAG_PRESERVE_DOWNBEAT;

    const cases: Array<{ name: string; src: StepPattern }> = [
      // Circular tie wrapping last->first
      { name: 'circular-16', src: makePattern(16, [1, 3, 4, 8, 16], [16, 3]) },
      // Cross-page tie 16->17 in 32-step pattern
      { name: 'cross-page-32', src: makePattern(32, [1, 2, 15, 16, 17, 18, 25, 32], [15, 16, 17, 32]) },
      // All-tied 8-step pattern
      { name: 'all-tied-8', src: makePattern(8, [1, 2, 3, 4, 5, 6, 7, 8], [1, 2, 3, 4, 5, 6, 7, 8]) },
      // Odd length 7 with multi-step tie chain 2->3->4->5
      { name: 'odd-7-chain', src: makePattern(7, [2, 3, 4, 5, 7], [2, 3, 4]) },
      // Downbeat OFF preserved when Keep Downbeat ON
      { name: 'downbeat-off-12', src: makePattern(12, [3, 4, 7, 8, 11], [3, 7]) },
      // Length 1 edge case
      { name: 'len-1', src: makePattern(1, [1], []) },
    ];

    const amounts = [0, 25, 50, 100];
    for (const tc of cases) {
      const origDensity = countActive(tc.src);
      const origDownbeat = tc.src.en[0];
      for (const amt of amounts) {
        for (let seed = 1; seed <= 100; seed++) {
          const dst = runMutate(tc.src, amt, allFlags, seed);
          expect(countTieGroupViolations(tc.src, dst), `${tc.name} amt=${amt} seed=${seed}`).toBe(0);
          expect(countActive(dst), `${tc.name} density amt=${amt} seed=${seed}`).toBe(origDensity);
          expect(dst.en[0], `${tc.name} downbeat amt=${amt} seed=${seed}`).toBe(origDownbeat);
          if (amt === 0) {
            for (let i = 0; i < tc.src.length; i++) {
              expect(dst.en[i]).toBe(tc.src.en[i]);
              expect(dst.tie[i]).toBe(tc.src.tie[i]);
              expect(dst.rat[i]).toBe(tc.src.rat[i]);
              expect(dst.lvl[i]).toBe(tc.src.lvl[i]);
              expect(dst.gate[i]).toBe(tc.src.gate[i]);
            }
          }
        }
      }
    }
  });

  it('Allows level mutation inside preserved tie groups when MUTATE_FLAG_LEVELS is enabled and stays deterministic', () => {
    const src = makePattern(8, [1, 2, 3, 4, 5, 6, 7, 8], [1, 2, 3, 4, 5, 6, 7, 8]);
    const flags = MUTATE_FLAG_ACTIVE | MUTATE_FLAG_LEVELS | MUTATE_FLAG_PRESERVE_TIES;
    const dstA = runMutate(src, 80, flags, 4242);
    const dstB = runMutate(src, 80, flags, 4242);

    expect(countTieGroupViolations(src, dstA)).toBe(0);
    let anyLevelChanged = false;
    for (let i = 0; i < 8; i++) {
      expect(dstA.lvl[i]).toBe(dstB.lvl[i]);
      if (Math.abs(dstA.lvl[i] - src.lvl[i]) > 1e-6) anyLevelChanged = true;
    }
    expect(anyLevelChanged).toBe(true);
  });
});
