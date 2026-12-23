/**
 * MORSE Canonical Musical Articulation Mutator (M2.7.1 — GeaStack-strict, zero-alloc)
 *
 * Mirrors `src/dsp/PatternEngine.ts` 1:1 on flat typed arrays so Web, Native UI,
 * and Native DSP obey the exact same musical rules for Tie, Staccato, Mute,
 * Accent, and Ratchet without heap allocations or dynamic fallbacks.
 *
 * Every mutator writes all affected step indices into the caller's pre-allocated
 * `outModified` Int32Array (capacity >= 4) and returns the number of affected steps
 * so multi-step edits (e.g., Tie auto-activating `next`, Mute/Ratchet clearing
 * `prev.tieToNext`) can be dispatched atomically to the DSP processor.
 */

export const ART_MAX_STEPS = 32;
export const ART_STACCATO_GATE = 0.25;
export const ART_STACCATO_THRESHOLD = 0.40;
export const ART_ACCENT_LEVEL = 1.0;
export const ART_NORMAL_LEVEL = 0.85;
export const ART_ACCENT_THRESHOLD = 0.94;

function clampLen(activeLength: number): number {
  const len = Math.round(activeLength) | 0;
  if (len < 1) return 1;
  if (len > ART_MAX_STEPS) return ART_MAX_STEPS;
  return len;
}

function pushUnique(outModified: Int32Array, count: number, idx: number): number {
  for (let i = 0; i < count; i++) {
    if (outModified[i] === idx) return count;
  }
  if (count < outModified.length) {
    outModified[count] = idx;
    return count + 1;
  }
  return count;
}

/**
 * In-place normalization matching `PatternEngine.normalizeSteps()` / `normalizePackedPattern()`.
 */
export function normalizeBankChannel(
  stepEnabled: Uint8Array,
  stepTie: Uint8Array,
  stepRatchet: Uint8Array,
  stepLevel: Float64Array,
  stepGateOverride: Float64Array,
  baseOffset: number,
  activeLength: number
): void {
  const len = clampLen(activeLength);
  for (let i = 0; i < ART_MAX_STEPS; i++) {
    const off = baseOffset + i;
    stepEnabled[off] = stepEnabled[off] !== 0 ? 1 : 0;
    let lvl = stepLevel[off];
    if (lvl < 0.0) lvl = 0.0;
    else if (lvl > 1.0) lvl = 1.0;
    stepLevel[off] = lvl;

    let rat = stepRatchet[off] | 0;
    if (rat < 1) rat = 1;
    else if (rat > 4) rat = 4;
    stepRatchet[off] = rat;

    const gate = stepGateOverride[off];
    if (gate >= 0.0) {
      stepGateOverride[off] = gate < 0.01 ? 0.01 : gate > 1.0 ? 1.0 : gate;
    } else {
      stepGateOverride[off] = -1.0;
    }
  }

  for (let i = 0; i < len; i++) {
    const off = baseOffset + i;
    if (stepTie[off] !== 0) {
      const next = (i + 1) % len;
      const nextOff = baseOffset + next;
      const valid =
        stepEnabled[off] !== 0 &&
        stepEnabled[nextOff] !== 0 &&
        stepRatchet[off] === 1 &&
        stepRatchet[nextOff] === 1;
      if (!valid) {
        stepTie[off] = 0;
      } else if (
        stepGateOverride[off] >= 0.0 &&
        stepGateOverride[off] <= ART_STACCATO_THRESHOLD
      ) {
        stepGateOverride[off] = -1.0;
      }
    }
  }
}

/**
 * Set step enabled/muted.
 * - Muting clears outgoing `tieToNext` AND incoming `prev.tieToNext` while preserving
 *   recoverable `level`, `ratchet`, and `gateOverride`.
 * - Enabling preserves `level`, `ratchet`, `gateOverride` without recreating ties.
 */
export function applyStepEnabled(
  stepEnabled: Uint8Array,
  stepTie: Uint8Array,
  stepRatchet: Uint8Array,
  stepLevel: Float64Array,
  stepGateOverride: Float64Array,
  baseOffset: number,
  activeLength: number,
  stepIdx: number,
  newEnabled: number,
  outModified: Int32Array
): number {
  const len = clampLen(activeLength);
  if (stepIdx < 0 || stepIdx >= ART_MAX_STEPS) return 0;

  let modCount = 0;
  const off = baseOffset + stepIdx;
  const en = newEnabled !== 0 ? 1 : 0;

  stepEnabled[off] = en;
  if (en === 0) {
    stepTie[off] = 0;
    modCount = pushUnique(outModified, modCount, stepIdx);
    if (stepIdx < len) {
      const prev = (stepIdx - 1 + len) % len;
      const prevOff = baseOffset + prev;
      if (stepTie[prevOff] !== 0) {
        stepTie[prevOff] = 0;
        modCount = pushUnique(outModified, modCount, prev);
      }
    }
  } else {
    modCount = pushUnique(outModified, modCount, stepIdx);
  }

  normalizeBankChannel(
    stepEnabled, stepTie, stepRatchet, stepLevel, stepGateOverride, baseOffset, len
  );
  return modCount;
}

/**
 * Main step pad cycle: OFF -> ON (0.85) -> ACCENT (1.0) -> OFF.
 * Preserves ratchet, gateOverride (Staccato), and ties cleanly while clearing
 * incoming & outgoing ties on transition to OFF.
 */
export function applyStepPadCycle(
  stepEnabled: Uint8Array,
  stepTie: Uint8Array,
  stepRatchet: Uint8Array,
  stepLevel: Float64Array,
  stepGateOverride: Float64Array,
  baseOffset: number,
  activeLength: number,
  stepIdx: number,
  outModified: Int32Array
): number {
  const len = clampLen(activeLength);
  if (stepIdx < 0 || stepIdx >= len) return 0;

  const off = baseOffset + stepIdx;
  const curEn = stepEnabled[off];
  const curLvl = stepLevel[off];
  const curMode = curEn === 0 ? 0 : curLvl >= ART_ACCENT_THRESHOLD ? 2 : 1;
  const nextMode = (curMode + 1) % 3;

  if (nextMode === 0) {
    return applyStepEnabled(
      stepEnabled, stepTie, stepRatchet, stepLevel, stepGateOverride,
      baseOffset, len, stepIdx, 0, outModified
    );
  }

  stepEnabled[off] = 1;
  stepLevel[off] = nextMode === 2 ? ART_ACCENT_LEVEL : ART_NORMAL_LEVEL;
  normalizeBankChannel(
    stepEnabled, stepTie, stepRatchet, stepLevel, stepGateOverride, baseOffset, len
  );
  return pushUnique(outModified, 0, stepIdx);
}

/**
 * Toggle outgoing Tie between `stepIdx` and `next = (stepIdx + 1) % len`.
 * Canonical M2.7.1 contract when `newTie = 1`:
 *  - Auto-enables BOTH `stepIdx` and `next`.
 *  - Normalizes `ratchet = 1` on BOTH `stepIdx` and `next`.
 *  - Clears incompatible Staccato (`gateOverride <= 0.40`) on `stepIdx` ONLY,
 *    preserving `next`'s gateOverride (including Staccato phrase endings).
 *  - Preserves `level` (Accent/Normal) on BOTH steps.
 *  - Works across 16 -> 17 and circular wrap `(len - 1) -> 0`.
 */
export function applyStepTie(
  stepEnabled: Uint8Array,
  stepTie: Uint8Array,
  stepRatchet: Uint8Array,
  stepLevel: Float64Array,
  stepGateOverride: Float64Array,
  baseOffset: number,
  activeLength: number,
  stepIdx: number,
  newTie: number,
  outModified: Int32Array
): number {
  const len = clampLen(activeLength);
  if (stepIdx < 0 || stepIdx >= len) return 0;

  let modCount = 0;
  const off = baseOffset + stepIdx;
  const nextIdx = (stepIdx + 1) % len;
  const nextOff = baseOffset + nextIdx;

  if (newTie === 0) {
    stepTie[off] = 0;
    modCount = pushUnique(outModified, modCount, stepIdx);
    normalizeBankChannel(
      stepEnabled, stepTie, stepRatchet, stepLevel, stepGateOverride, baseOffset, len
    );
    return modCount;
  }

  stepEnabled[off] = 1;
  stepRatchet[off] = 1;
  stepTie[off] = 1;
  if (stepGateOverride[off] >= 0.0 && stepGateOverride[off] <= ART_STACCATO_THRESHOLD) {
    stepGateOverride[off] = -1.0;
  }
  modCount = pushUnique(outModified, modCount, stepIdx);

  if (nextIdx !== stepIdx) {
    const nextChanged = stepEnabled[nextOff] === 0 || stepRatchet[nextOff] !== 1;
    stepEnabled[nextOff] = 1;
    stepRatchet[nextOff] = 1;
    if (nextChanged) {
      modCount = pushUnique(outModified, modCount, nextIdx);
    }
  }

  normalizeBankChannel(
    stepEnabled, stepTie, stepRatchet, stepLevel, stepGateOverride, baseOffset, len
  );
  return modCount;
}

/**
 * Toggle Staccato on `stepIdx`.
 * Canonical M2.7.1 contract:
 *  - `newStaccato = 1`: enables `stepIdx`, sets `gateOverride = 0.25`, clears OUTGOING
 *    `tieToNext` on `stepIdx`, PRESERVES incoming tie from `prev`, PRESERVES `level`
 *    and `ratchet`.
 *  - `newStaccato = 0`: clears `gateOverride` to `-1.0` ONLY if currently `<= 0.40`;
 *    never recreates removed ties.
 */
export function applyStepStaccato(
  stepEnabled: Uint8Array,
  stepTie: Uint8Array,
  stepRatchet: Uint8Array,
  stepLevel: Float64Array,
  stepGateOverride: Float64Array,
  baseOffset: number,
  activeLength: number,
  stepIdx: number,
  newStaccato: number,
  outModified: Int32Array
): number {
  const len = clampLen(activeLength);
  if (stepIdx < 0 || stepIdx >= len) return 0;

  const off = baseOffset + stepIdx;
  if (newStaccato !== 0) {
    stepEnabled[off] = 1;
    stepTie[off] = 0;
    stepGateOverride[off] = ART_STACCATO_GATE;
  } else {
    if (stepGateOverride[off] >= 0.0 && stepGateOverride[off] <= ART_STACCATO_THRESHOLD) {
      stepGateOverride[off] = -1.0;
    }
  }

  normalizeBankChannel(
    stepEnabled, stepTie, stepRatchet, stepLevel, stepGateOverride, baseOffset, len
  );
  return pushUnique(outModified, 0, stepIdx);
}

/**
 * Set Ratchet (`1..4`) on `stepIdx`.
 * - If `ratchet > 1`: clears BOTH outgoing `tieToNext` on `stepIdx` AND incoming
 *   `tieToNext` on `prev = (stepIdx - 1 + len) % len`.
 * - Preserves `enabled`, `level`, and `gateOverride`.
 */
export function applyStepRatchet(
  stepEnabled: Uint8Array,
  stepTie: Uint8Array,
  stepRatchet: Uint8Array,
  stepLevel: Float64Array,
  stepGateOverride: Float64Array,
  baseOffset: number,
  activeLength: number,
  stepIdx: number,
  newRatchet: number,
  outModified: Int32Array
): number {
  const len = clampLen(activeLength);
  if (stepIdx < 0 || stepIdx >= ART_MAX_STEPS) return 0;

  let rat = Math.round(newRatchet) | 0;
  if (rat < 1) rat = 1;
  else if (rat > 4) rat = 4;

  let modCount = 0;
  const off = baseOffset + stepIdx;
  stepRatchet[off] = rat;
  if (rat > 1) {
    stepTie[off] = 0;
  }
  modCount = pushUnique(outModified, modCount, stepIdx);

  if (rat > 1 && stepIdx < len) {
    const prev = (stepIdx - 1 + len) % len;
    const prevOff = baseOffset + prev;
    if (stepTie[prevOff] !== 0) {
      stepTie[prevOff] = 0;
      modCount = pushUnique(outModified, modCount, prev);
    }
  }

  normalizeBankChannel(
    stepEnabled, stepTie, stepRatchet, stepLevel, stepGateOverride, baseOffset, len
  );
  return modCount;
}
