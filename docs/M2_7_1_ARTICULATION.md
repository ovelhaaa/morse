# MORSE M2.7.1 — Canonical Musical Articulation Rules (Tie, Staccato, Mute, Accent, Ratchet)

## 1. Canonical Invariants (Single Source of Truth)

All four layers — `src/dsp/PatternEngine.ts` (DSP/Web TS), `src/App.tsx`, `experiments/geastack-ui/src/core/MorseArticulation.ts` (GeaStack Native UI), and `plugin/common/MorsePluginState.h` (C++ state sanitization) — now enforce the exact same musical rules:

1. **Canonical Constants**:
   - `STACCATO_GATE_OVERRIDE = 0.25` (recognized as staccato when `gateOverride !== null && gateOverride <= 0.40`).
   - `ACCENT_LEVEL_VALUE = 1.0`, `NORMAL_LEVEL_VALUE = 0.85` (recognized as accent when `level >= 0.94`).
2. **Tie Creation (`setStepTie(idx, true)`)**:
   - Automatically enables both `idx` and `next = (idx + 1) % length` (supporting `16 -> 17` across 32-step pages and circular wrap `(length - 1) -> 0`).
   - Clears `gateOverride` (`null`) on **`idx` only** (a tied step cannot have a staccato gap before its continuation), while **preserving `next.gateOverride`** so a tied phrase can terminate on a staccato last step!
   - Normalizes both `idx.ratchet = 1` and `next.ratchet = 1` (ratchets cannot participate in ties).
3. **Staccato Toggle (`setStepStaccato(idx, true)`)**:
   - Enables `idx` and sets `gateOverride = 0.25`.
   - Clears `idx.tieToNext = false` (a staccato step cannot simultaneously tie forward into `next`).
   - Preserves any incoming tie `(idx - 1) -> idx` so the phrase ends crisply on `idx`.
4. **Mute / Unmute (`setStepEnabled(idx, false)`)**:
   - Disables `idx`, clears `idx.tieToNext = false`, and clears `(prev).tieToNext = false`.
   - **Preserves recoverable properties** (`level`, `ratchet`, `gateOverride`) so re-enabling the step restores the musician's accent/staccato/ratchet settings.
5. **Ratchet (`setStepRatchet(idx, 2|3|4)`)**:
   - Enables `idx`, clears `idx.tieToNext = false` and `(prev).tieToNext = false`, preserves `gateOverride` (allowing Staccato + Ratchet combinations).
6. **Atomic Multi-Step Transport**:
   - GeaStack UI returns all uniquely modified step indices in a fixed zero-alloc `Int32Array(4)`.
   - `MorseUiEventDispatcher` coalesces consecutive `kUiEventStepEdit` events into one `kMsgIdStepBatchEdit` VST3 `IMessage`.
   - `MorseProcessor` applies the entire batch via `MorsePluginEngine::setStepsBatchFromUi()`, publishing a **single atomic triple-buffer snapshot** to the audio thread (zero torn intermediate states) and flagging `IComponentHandler2::setDirty(true)`.
   - Zero factory preset regressions: audited all 16 factory presets in `src/presets/factoryPresets.ts` (`0` contradictory `tieToNext && gateOverride !== null` steps).

## 2. Verification Matrix (M01–M25)

Every scenario was verified in **both** canonical TypeScript (`src/tests/morse-articulation.test.ts`, Vitest) and native C++20 (`plugin/tests/M271ArticulationTests.cpp`, measuring **real DSP audio output**):

| Group | Scenarios Covered | TS (`Vitest`) | Native C++20 (Real Audio) |
|---|---|---:|---:|
| Core Articulations | `M01–M06`: Normal, Staccato (25% gate), Accent (1.0), Mute recovery, Tie legato continuity (0 internal dip) | PASS | PASS |
| Tie vs Staccato | `M07–M10`: Staccato clears forward Tie, Tie clears `idx` Staccato, preserves `next` Staccato phrase ending | PASS | PASS |
| Multi-Step & Boundaries | `M11–M18`: 3-step & 4-step Ties, atomic batch emission, `16->17` cross-page Tie, circular wrap `(len-1)->0`, Ratchet clears adjacent Ties | PASS | PASS |
| Stereo & Stress | `M19–M25`: Ratchet+Staccato combo, Independent L/R isolation, Bank A/B isolation, 100-gesture invariant stress (`validatePattern() == true` after every edit) | PASS | PASS |

**Totals**: `25/25 PASS` in TypeScript (`npm test` 66/66 total) and `4/4 groups (M01–M25) PASS` in Native C++20, plus `69/69 BIT_EXACT` DSP parity (`npm run parity:full`).
