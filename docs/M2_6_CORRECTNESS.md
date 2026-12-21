# MORSE M2.6 — Plugin Correctness & Synchronization Report

## 1. A/B Bank Selection Inconsistency (Fixed & Verified)

### 1.1 Pre-Fix Reproduction
Before applying any code changes, regression test `B01` (`plugin/tests/PluginM26StabilizationTests.cpp`) reproduced the exact M2.5 audit failure on `MorsePluginEngine`:
- Configure Bank A = all active (`1.0` gain), Bank B = all muted (`0.0` gain), `Chain = A (0)`, `Sync = Off`.
- Call `setParameterPlainFromUi(kParamPattern, 1.0)` (select Bank B).
- **Pre-fix observed output**: `paramPattern=1, playingBank=0, pendingBank=-1, rmsA=1, rmsB=1` (Bank B never played; audio remained Bank A). All 12 new scenarios (`B01–B12`) failed (`73/85` passing).

### 1.2 Root Cause Analysis
1. **Stale Pre-`prepare()` Control Mailbox Snapshot**:
   - `MorsePluginEngine::prepare()` incremented `controlGeneration_` to `2` and initialized `appliedResetClockSeq_ = 1`, `appliedGen_ = 2`, without draining or re-seeding `controlMailbox_` (which still held a pre-`prepare()` snapshot with `generation = 1`, `resetClockSeq = 0`).
   - On block 1, `process()` checked `snap.generation != appliedGen_` (`1 != 2`), consumed the stale snapshot, and **reverted `appliedResetClockSeq_` from `1` back to `0`**.
   - When the user subsequently switched to Bank B via `setParameterPlainFromUi()`, the new snapshot (`resetClockSeq = 1`) compared `1 != 0`, falsely triggering `resetClock = true` and invoking `morse_reset()` **after** `morse_select_bank(1)`, resetting `playingBank` back to `_chainSeq0` (`0` = Bank A).
2. **Operation Ordering & Reset Invariant**:
   - In `applySnapshotOnAudioThread()`, `morse_reset()` ran after `morse_select_bank()`, clobbering any manual bank selection whenever a clock reset coincided with a bank selection.
   - In `MorsePluginEngine::reset()`, `morse_reset()` cleared `playingBank` back to `_chainSeq0` without re-applying the manually selected bank when `Chain` was single-bank (`A` or `B`).
3. **Asymmetry in Host Sync (`MorseHostSync.h`)**:
   - `computeMusicalPositionFromPpq()` always returned bank `0` for `Chain=A` even when the user had manually selected Bank B (`selectedBank == 1`), rather than honoring `chainMode >= 2 ? chainBankAt(...) : (selectedBank ? 1 : 0)`.

### 1.3 Canonical Semantics: `Chain` vs `Pattern` (Bank A/B)
- **`Pattern` (`kParamPattern`, ID `112`)**: Selects the active manual bank (`0 = A`, `1 = B`) when `Chain` is in single-bank mode (`A` or `B`), or jumps to the matching bank in multi-bank chains (`AB`, `AABB`, `AAAB`, `ABBA`). Follows quantized cycle-boundary switching when `Quantize Switch = On`, or switches immediately when `Quantize Switch = Off`.
- **`Chain` (`kParamChain`, ID `113`)**: Controls structural bank sequencing (`0 = A`, `1 = B`, `2 = AB`, `3 = AABB`, `4 = AAAB`, `5 = ABBA`).
  - When changed explicitly via UI (`setParameterPlainFromUi(kParamChain, 0|1)`) or in `MorseController`, single-bank `Chain = A` or `Chain = B` aligns `Pattern` to the matching bank (`0` or `1`) so UI state, telemetry, and audio stay coherent (`B12`).
  - During host parameter automation (`applySingleParamOnAudioThread(kParamChain)`), `kParamChain` does **not** overwrite `audioParams_[kParamPattern]`, preserving exact independent DAW automation lane fidelity (`A07`: 18/18 parameters exact).

### 1.4 Fixes Applied
- `plugin/common/MorsePluginEngine.cpp`:
  - Drained and seeded `controlMailbox_` in `prepare()` with the current post-prepare snapshot.
  - Changed mailbox freshness checks from `!=` to strictly monotonic `snap.generation > appliedGen_` in `process()` and `processParameterFlush()`.
  - Enforced monotonic `std::max` updates on `appliedPresetSeq_`, `appliedStepEditSeq_`, `appliedTransportSeq_`, and `appliedResetClockSeq_`.
  - Ordered `morse_reset()` + `morse_play()` **before** `morse_select_bank()` in `applySnapshotOnAudioThread()`.
  - Re-applied `morse_select_bank()` inside `MorsePluginEngine::reset()` when `chainMode < 2`.
  - Synchronized `kParamPattern` on explicit UI `kParamChain` transitions to `A`/`B`.
- `plugin/common/MorseHostSync.h`:
  - Updated `computeMusicalPositionFromPpq()` so single-bank `Chain=A`/`Chain=B` honors `selectedBank` symmetrically across continuous host playback and timeline seeks.

### 1.5 Post-Fix Regression Verification (`B01–B12`)
All 12 new scenarios (`B01–B12`) plus all 73 existing scenarios pass **`85/85`** (`0` RT allocations):
- `B01`: Immediate Bank A -> B via UI (`Quantize=Off`) -> `playingBank=1`, `rmsB=0.000000`.
- `B02`: Round-trip A -> B -> A -> B -> A via UI -> exact audio switching at every transition.
- `B03`: Quantized Bank A -> B (`Quantize=On`) -> holds `playingBank=0, pendingBank=1` mid-cycle, switches cleanly at cycle boundary.
- `B04`: Quantized toggle A -> B -> A cancels pending switch cleanly before boundary.
- `B05`: Host Sync Off & On -> Bank A/B symmetric audio.
- `B06`: Host timeline seek/jump while on Bank B preserves Bank B audio (`rms=0`).
- `B07`: Multiple UI bank/quantize toggles before the same block converge deterministically.
- `B08`: UI vs Host Automation Bank A -> B produces **`bitMismatches = 0`** (bit-identical audio and state).
- `B09`: `engine.reset()` and binary save/restore preserve manual Bank B with `Chain=A`.
- `B10`: Factory preset load followed by UI Bank B switch activates Bank B audio.
- `B11`: Active Chain modes (`AB`, `AABB`, `AAAB`, `ABBA`) alternate banks and align on manual switch.
- `B12`: Explicit UI `Chain A -> B` updates `Pattern`, telemetry, and audio coherently.

---

## 2. VST3 Controller / Processor / ProgramList Preset Consistency (Fixed & Verified)

### 2.1 Root Cause in M2.5
In M2.5, `MorseController` exposed all 16 factory presets via `IUnitInfo` (`ProgramList`) and `kParamFactoryPreset` (`ID 118`), but did not override `setParamNormalized()` to expand dependent preset parameter values when the host changed `kParamFactoryPreset` (or `kParamChain`), and `MorseProcessor::process()` did not report dependent parameter updates back through `data.outputParameterChanges` when `kParamFactoryPreset` was automated on the audio thread.

### 2.2 Fixes Applied
- `plugin/vst3/MorseController.h` & `plugin/vst3/MorseController.cpp`:
  - Overrode `setParamNormalized(ParamID tag, ParamValue valueNormalized)`:
    - On `kParamFactoryPreset` change (when not inside `setComponentState()`), loads the canonical factory preset via `loadFactoryPresetIntoState()`, updates all dependent parameters in the Controller (explicitly preserving user `Bypass` and `Sync`), and notifies the host once via `componentHandler->restartComponent(Steinberg::Vst::kParamValuesChanged)` — **never** calling `beginEdit()`/`performEdit()`/`endEdit()` (preventing host feedback loops).
    - On `kParamChain` change to `A` (`0`) or `B` (`1`), synchronizes `kParamPattern` in the Controller and calls `restartComponent(kParamValuesChanged)` without edit feedback loops.
  - Guarded `setComponentState()` with `syncingFromComponentState_ = true` so loading saved sessions with customized parameters (e.g. `FactoryPreset = 3` + custom `Depth = 0.22`, `Gate = 0.77`) never clobbers custom values with preset defaults and never emits spurious `restartComponent` calls.
- `plugin/vst3/MorseProcessor.cpp` & `plugin/common/MorsePluginEngine.h`:
  - Exposed `lastAppliedFactoryPreset() const noexcept` on `MorsePluginEngine`.
  - When an audio-thread automated `kParamFactoryPreset` transition actually occurs during `process()`, emits the resulting dependent parameter values into host-provided `data.outputParameterChanges` (RT-safe, zero plugin heap allocations).

### 2.3 Verification (`Vst3BundleTest.cpp` — Layer E on Real Loaded `MORSE.vst3` v0.2.6)
Verified against the real compiled `MORSE.so` loaded via `dlopen`:
- **All 16 factory presets (`0..15`)**: every dependent parameter in `IEditController` matches `loadFactoryPresetIntoState(p)` to `< 1e-6`, `Bypass` and `Sync` are preserved, `restartComponent(kParamValuesChanged)` fires exactly once, and `beginEdit`/`performEdit`/`endEdit` counts are strictly `0`.
- **Chain A/B -> Pattern sync**: verified with `0` edit loops.
- **Customized `setComponentState()`**: `Depth = 0.22`, `Gate = 0.77`, `Bypass = 1.0` preserved intact with `0` `restartComponent` / `0` `performEdit` calls.
- **Audio-thread preset automation**: `data.outputParameterChanges` receives all dependent parameters (`>= 15` queues) when `kParamFactoryPreset` transitions during `process()`.
- **Official Steinberg VST3 `validator` (`v3.7.12_build_20`)**: **`47/47 passed, 0 failed`**.
