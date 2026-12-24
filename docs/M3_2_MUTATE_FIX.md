# MORSE M3.2 — `Keep Tie Groups` Mutation Bug Fix (`v0.3.2 experimental`)

## 1. Bug Statement (M3.1 Audit Discovery)

In M3.1, the **Controlled Musical Mutate** tool (`experiments/geastack-ui/src/core/MorsePatternTools.ts`, `patternMutateFromSnapshot()`) exposed a `Keep Tie Groups` (`MUTATE_FLAG_KEEP_TIES`) protection checkbox. However, toggling steps during mutation or density-rebalancing could mute or overwrite members of a tied phrase, breaking the outgoing/incoming tie links or dropping tied steps entirely.

---

## 2. Exact Pre-Fix Reproduction (1,000-Seed Deterministic Audit)

Audit fixture reproduced in `src/tests/m32-mutate-keep-ties.test.ts`:
- `Length = 16`, `Amount = 25%`
- Active steps: `1, 2, 5, 6, 9, 10, 13, 14` (0-indexed: `0, 1, 4, 5, 8, 9, 12, 13`)
- Tie bridges: `1→2`, `5→6`, `9→10`, `13→14`
- Tested across `1,000` consecutive seeds:

| Pre-Fix Configuration | Seeds Tested | Failed Seeds | Failure Rate |
|---|---:|---:|---:|
| `Keep Tie Groups = ON`, `Keep Density = OFF` | `1,000` | **`756`** | **75.6%** |
| `Keep Tie Groups = ON`, `Keep Density = ON` | `1,000` | **`787`** | **78.7%** |

### Root Cause
1. Step-flip mutation only skipped `stepTie[i] !== 0` (source steps) and failed to protect incoming tie target steps (`(i - 1 + len) % len` having `tieToNext == 1`), so muting step `2` destroyed the `1→2` tie via canonical tie-sanitization.
2. When `Keep Density` rebalanced active step count back to the snapshot density, it selected candidate steps from the full `0..len-1` range without excluding steps participating in a protected tie group (or downbeat when `Keep Downbeat` was enabled), or inadvertently mutated `ratchet > 1` onto a tied step (which canonically clears adjacent ties).

---

## 3. Canonical Fix (`experiments/geastack-ui/src/core/MorsePatternTools.ts`)

1. Built an explicit zero-allocation **`tieProtected[32]` membership mask** before any mutation step:
   - For every `i` in `0..len-1`: if `srcEnabled[i] !== 0 && srcTie[i] !== 0`, mark BOTH `i` and `(i + 1) % len` as tie-protected (covering normal ties, multi-step chains `1→2→3→4`, cross-page `16→17`, and circular wrap `len-1→0`).
2. Strictly excluded every `tieProtected[i]` step from:
   - Active/mute toggles,
   - `Keep Density` add/remove rebalancing candidates,
   - `Ratchet > 1` mutation (preserving tie legality), and
   - Outgoing `tieToNext` clearing.
3. Re-enforced exact `Keep Density` balance solely across non-protected movable slots (`!tieProtected[i]` and, when `Keep Downbeat` is ON, `i !== 0`).
4. Preserved 100% GeaStack strict compilation compatibility (zero allocations, fixed typed arrays, identical behavior in Web TS and compiled C++20).

---

## 4. Post-Fix Verification (`src/tests/m32-mutate-keep-ties.test.ts`)

| Post-Fix Verification Suite | Seeds / Cases | Failed | Status |
|---|---:|---:|---|
| Audit case (`Keep Tie Groups = ON`, `Keep Density = OFF`) | `1,000` seeds | **`0`** | **PASS** |
| Audit case (`Keep Tie Groups = ON`, `Keep Density = ON`) | `1,000` seeds | **`0`** | **PASS** |
| Matrix: Amounts `0% / 25% / 50% / 100%`, `Keep Downbeat` ON/OFF, `Keep Density` ON/OFF, circular wrap `16→1`, cross-page `16→17` (len=32), all-tied, odd lengths (`5, 7, 11`), `len=1` | `24 / 24` matrix suites | **`0`** | **PASS** |
| Native C++20 UI Compilation (`npm run ui:generate`, strict) + Capture `09_Morse_M32_MutateKeepTies.png` | C++20 verified | **`0`** | **PASS** |
