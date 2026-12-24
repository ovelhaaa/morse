# MORSE M3.2.1 — Baseline Audit & Bug Reproduction Report

**Milestone:** M3.2.1 — MIDI Integration & Performance Stabilization  
**Target Version:** `0.3.2.1 experimental`  
**Baseline Audited:** M3.2 (`0.3.2 experimental`)  
**Scope:** Strictly stabilization, integration, contract unification, sample-accurate MIDI timing, native User Presets wiring, and honest validation. Zero musical DSP changes (`src/dsp/*.ts`, `src/presets/factoryPresets.ts`, ParamIDs `100..118`, and VST3 FUIDs remain strictly untouched).

---

## 1. Confirmed Defects in M3.2 Baseline

Every defect below was directly verified by static inspection of the M3.2 repository files prior to applying M3.2.1 fixes.

### B-01 — VST3 SDK 3.8.1 Compilation Failure (`plugin/vst3/MorseController.cpp:313`)
- **Symptom:** CI builds (`linux-x64-generic`, `linux-x64-gui`, `windows-x64-generic`, `windows-x64-gui`) fail when compiling `MorseController.cpp` against Steinberg VST3 SDK `v3.8.1_build_84`:
  - `error: 'kEvent' was not declared in this scope`
  - `error: 'kInput' was not declared in this scope`
- **Root Cause:** `MorseController.cpp` did not include `"pluginterfaces/vst/ivstcomponent.h"` (which declares `MediaTypes::kEvent` and `BusDirections::kInput` in `Steinberg::Vst`) and used unqualified `kEvent` / `kInput` in `MorseController::getUnitByBus()`.
- **Related Uncompiled SDK-Guarded Struct Mismatches in `plugin/gui/common/MorseUiEventDispatcher.h`:**
  Because `MorseUiEventDispatcher.h` was wrapped entirely in `#ifdef MORSE_HAS_VST3_SDK`, local non-SDK builds never compiled it, hiding 6 compilation errors in GUI builds:
  - Line 86: `ls.capturedChannel` (actual member in `MorseMidiLearnState` is `learnedChannel`)
  - Line 87: `ls.capturedCc` (actual member is `learnedCc`)
  - Line 88: `ls.hostLiveInputSeen` (actual member is `hostLiveLearnSeen`)
  - Line 99: `last.controllerOrProgram` (actual member in `MorseMidiMonitorEvent` is `cc`)
  - Line 100: `last.value` (actual member is `rawValue`)
  - Line 103: `last.mappedNormalized` (actual member is `normalizedOut`)

### B-02 — `readMidiProfileFromUi()` Wipes All MIDI Mappings (`plugin/gui/common/MorseUiEventDispatcher.h:107-131`)
- **Symptom:** Editing any MIDI slot, toggling MIDI/PC, changing Channel Filter, or loading a built-in MIDI profile from the native VSTGUI editor silently erases all 24 MIDI slots when sent to `MorseController::sendMidiProfileToProcessor()`.
- **Root Cause:**
  1. `MorseUiEventDispatcher::readMidiProfileFromUi()` calls `morse_plugin::resetMidiProfile(out)` which sets `out.slotCount = 0`.
  2. Lines 115–129 populate `out.slots[0..23]` from `MorseMiniUiInstance`, but **never update `out.slotCount`**.
  3. `sendMidiProfileToProcessor()` calls `sanitizeMidiProfile(cachedState_.midiProfile)`, where `MorseMidiProfile.h:149-155` resets every slot with `i >= p.slotCount` — wiping all slots `0..23` back to disabled/unassigned.
- **Additional Sparse-Slot Issue:** `sanitizeMidiProfile()` and loops over `0..slotCount-1` must treat `slotCount` as the high-water mark (`lastOccupiedSlot + 1`) so disabling an interior slot (e.g. slot 2) preserves disabled slot config and never truncates active slots at higher indices (`3..19`), while still supporting an intentionally empty profile (`slotCount == 0`).

### B-03 — Severe TypeScript ↔ C++20 MIDI Contract Divergence
Direct comparison of `experiments/geastack-ui/src/midi/MorseMidiModel.ts` vs `plugin/common/midi/MorseMidiMapping.h` + `plugin/common/midi/MorseMidiProfile.h` revealed incompatible definitions across the UI↔Native boundary:

| Contract Field | M3.2 C++ (`MorseMidiMapping.h` / `MorseMidiProfile.h`) | M3.2 TS (`MorseMidiModel.ts`) | Impact |
|---|---|---|---|
| `MidiTargetKind` | `Parameter=0, Action=1` | `NONE=0, PARAMETER=1, ACTION=2` | **Off-by-1**: UI Parameter (`1`) was decoded by C++ as Action (`1`); UI Action (`2`) was invalid/dropped. |
| `MidiSlotMode` | `Direct=0, Absolute=1, Momentary=2, Toggle=3, Trigger=4` (5 modes) | `CONTINUOUS=0, DIRECT=1, ABSOLUTE=2, MOMENTARY=3, TOGGLE=4, TRIGGER=5` (6 modes) | **Off-by-1** on every switch mode (`Momentary`/`Toggle`/`Trigger`). |
| `MidiActionId` | `0=None, 1=TapTempo, 2=PrevPreset, 3=NextPreset, 4=RestartPattern, 5=TogglePerfMode, 6=BankA, 7=BankB, 8=ToggleBankAB` | `0=NONE, 1=TOGGLE_BYPASS, ..., 9=TAP_TEMPO, 10=RESTART_PATTERN, 11=TOGGLE_SYNC, 12=TOGGLE_QUANTIZE` | Completely incompatible numeric IDs across UI and DSP. |
| `MidiLearnStatus` | `0=Idle, 1=Armed, 2=Learned, 3=RejectedReservedCc, 4=UnsupportedByHost, 5=Cancelled` | `0..3` only | Missing `UnsupportedByHost` & `Cancelled` status codes in TS. |
| Default CC Table | CC22=Attack, CC23=Release, CC24=Swing, CC25=Steps, CC28=Output, CC80..89=`Bypass, Pattern, Chain, Quantize, Tap, Prev, Next, Restart, PerfMode` | CC22=Swing, CC23=Attack, CC24=Release, CC25=Output, CC28=StereoMode, CC80..89=different actions | Loading/editing Default profile from UI altered CC assignments vs C++ engine and docs. |
| Built-in Profiles | `FourFootswitches`, `ExpressionPedal`, `KeyboardController` differed from TS | Different CCs/modes/curves | Profile selection in UI did not match C++ built-in profiles. |
| Slot Capacity Docs | Code = `24` (`kMaxMidiSlots`, `MAX_MIDI_SLOTS`) | Docs claimed `32` | Documentation contradicted implementation. |
| Perf Lock Bit 6 Docs | Code (both C++ and TS) = `Bypass` (`1 << 6`) | `docs/MORSE_MIDI_PT_BR.md` wrote `STEREO` | Documentation contradicted implementation. |

### B-04 — Native Consumer Missing for `kUiEventUserPresetAction`
- **Location:** `plugin/gui/common/MorseUiEventDispatcher.h:169-250`
- **Symptom:** All User Preset overlay buttons (`+ SAVE CURRENT AS USER`, `LOAD`, `DUP`, `REN`, `DEL -> YES DELETE`, Favorite `*`) emit `kUiEventUserPresetAction` (`type = 12`) in `MorseMidiOverlayController.ts`, but `MorseUiEventDispatcher::dispatchPendingEvents()` had no `case morse_exp_ui::kUiEventUserPresetAction:` handler — events fell into `default: break;` and were silently discarded.
- **Additional Gap:** `MorseMiniUiInstance` had no host->UI sync API for disk-persisted `.morsepreset` metadata (`MorseUserPreset.h`), so the native UI always showed hardcoded demo placeholders instead of real user presets from disk.

### B-05 — MIDI Learn Lifecycle Gaps (`MorseVstguiEditor.cpp` & `MorseController.cpp`)
- **Editor Close Leak:** `MorseVstguiEditor::close()` stopped the timer and removed the observer, but did **not** cancel an active armed MIDI Learn session on `MorseController`, leaving `midiLearn_` armed after the editor closed.
- **Host Capability Transparency:** VST3 `IMidiLearn::onLiveMIDIControllerInput()` is only invoked by hosts implementing the VST3 MIDI Learn host extension (e.g., Cubase/Nuendo); hosts such as REAPER route MIDI CC via `IMidiMapping` or host FX Learn and may not invoke `IMidiLearn` directly. This limitation must be handled cleanly without hanging and documented honestly.

### B-06 — Sample-Accurate MIDI Timing Bug (`MorsePluginEngine.cpp:903-910`)
- **Location:** `plugin/common/MorsePluginEngine.cpp:747-749` and `902-910`
- **Symptom:** `midiRestartPatternPending_` is a single boolean executed **before** the sub-block sample-accurate loop (`while (cursor < frames)`), forcing every MIDI `RestartPattern` trigger to execute at `sampleOffset = 0` regardless of its true `sampleOffset` (`1, 17, 63, 64, frames - 1`).
- **Additional Audio-Thread Race & Feedback Issues Found During Audit:**
  1. `MorseProcessor.cpp:263` called `engine_.performanceLockMask()` on the audio thread, reading non-atomic `hostState_.performanceLockMask` instead of the audio-thread mirror `audioPerfLockMask_`.
  2. `MorsePluginEngine.cpp:723-727` called `midiRouter_.notifyParameterEditedExternally()` **after** `appliedParamRevisions_[i]` had already been updated to `snap.paramRevisions[i]`, so the condition `snap.paramRevisions[i] > appliedParamRevisions_[i]` was always `false` on single-parameter UI edits (Pickup takeover was not re-armed on GUI edits).
  3. `MorseProcessor.cpp:238-253` iterated the entire `automationQueue_` whenever `hadMidiSlotEmission` was true, potentially echoing direct host parameter changes in the same block back into `outputParameterChanges`.

---

## 2. Baseline Verification Strategy for M3.2.1

1. Refactor `MorseUiEventDispatcher.h` so all host-SDK-independent binding logic (`MorseUiEventDispatcherCore`) compiles and runs directly in local C++20 tests (`morse_m321_tests`) without requiring Steinberg SDK headers — preventing uncompiled SDK-only struct typos permanently.
2. Introduce a Single Source of Truth schema (`shared/midi/morse_midi_schema.json`) + code generator (`tools/geastack/generate-midi-contract.ts`) with `--check` enforced in `package.json`, Vitest, and GitHub Actions CI.
3. Implement and run M3.2.1 automated test groups **A–G** (`A01–A12`, `B01–B08`, `C01–C14`, `D01–D08`, `E01–E08`, `F01–F07`, `G01–G08`) plus full historical DSP (`69/69 BIT_EXACT`, `1000`-seed Mutate Keep Tie Groups), host simulation, allocation-wrap, and concurrency suites.
