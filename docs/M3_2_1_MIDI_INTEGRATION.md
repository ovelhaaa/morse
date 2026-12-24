# MORSE M3.2.1 — VST3, Audio, UI & Web MIDI Integration Stabilization

**Version**: `0.3.2.1 experimental`  
**Target SDK**: Steinberg VST3 SDK `v3.8.1_build_84` (MIT) + VSTGUI4 (MIT)

---

## 1. Host-Owned VST3 MIDI Architecture

MORSE remains strictly **host-owned** for MIDI input — it never opens OS MIDI hardware ports (`winmm`, `ALSA`, `CoreMIDI`). All MIDI enters exclusively through Steinberg VST3 host interfaces:

1. **Event Bus (`addEventInput("MIDI In", 16)`)**: Delivers MIDI events (`kLegacyMIDICCOutEvent` and Program Change) into `MorseProcessor::process()`.
2. **Legacy CC Mapping (`IMidiMapping::getMidiControllerAssignment`)**: Implemented on `MorseController` using hidden non-automatable slot parameters (`kMidiCcSlotParamBase = 1000..1023`, `kMidiPgmChangeParamId = 1040`). Whenever a MIDI profile changes or MIDI Learn captures a slot, `MorseController` calls `componentHandler->restartComponent(Steinberg::Vst::kMidiCCAssignmentChanged)` so hosts such as REAPER immediately re-query `IMidiMapping`.
3. **Live MIDI Learn (`IMidiLearn::onLiveMIDIControllerInput`)**: Handled exclusively on the Controller/UI thread inside `MorseMidiLearnController`, strictly rejecting reserved CCs `120..127` and updating existing target slots in place (zero orphan duplicates). Closing `MorseVstguiEditor` while Learn is `Armed` automatically cancels Learn.
4. **Program Change (`IUnitInfo::getUnitByBus` + `kParamFactoryPreset`)**: Program Change `0..15` loads factory presets `0..15` while respecting `audioPerformanceLockMask()`; out-of-range values `>= 16` are safely ignored.

---

## 2. Critical Integration Fixes Implemented in M3.2.1

### 2.1 VST3 SDK 3.8.1 Compilation Fixes (`MorseController.{h,cpp}`, `MorseProcessor.cpp`, `MorseUiEventDispatcher.h`)
- Added missing `#include "pluginterfaces/vst/ivstcomponent.h"` in `MorseController.cpp`.
- Qualified all Steinberg enum references: `Steinberg::Vst::ControllerNumbers::kAfterTouch`, `kCtrlAllNotesOff`, `Steinberg::Vst::RestartFlags::kMidiCCAssignmentChanged`.
- Fixed 6 stale struct field accesses in `MorseUiEventDispatcher.h` (`snap.lastEvent.{source,channel,cc,rawValue,targetKind,targetId,normalizedOut,pickupWaiting}`, `ls.learnedChannel`, `ls.learnedCc`, `ls.hostLiveLearnSeen`).

### 2.2 Fixing the Silent MIDI Profile Wipe (`B-02`)
- Previously, `readMidiProfileFromUi()` initialized `out.slotCount = 0` via `resetMidiProfile(out)`, populated `out.slots[0..23]`, and immediately called `sanitizeMidiProfile(out)` — which wiped every slot `>= out.slotCount` (all 24 slots!).
- M3.2.1 introduces `recomputeMidiProfileSlotCount(MorseMidiProfileData&)` in `MorseMidiProfile.h` and invokes it **before** `sanitizeMidiProfile(out)`. Sparse populated slots and disabled interior slots are preserved intact, while `Empty` profiles deterministically report `slotCount = 0`.
- Also fixed `MorseMiniState::syncMidiHeaderFromHost()` clamping `activeProfileId` to `[0..6]` instead of `[0..5]` so `BuiltinMidiProfileId::Custom (6)` roundtrips accurately.

### 2.3 Preventing Host Parameter Echo Loops (`fromMidi` Tagging)
- Added `uint8_t fromMidi = 0;` to `MorseParamEvent` (`plugin/common/MorseAutomation.h`).
- `MorsePluginEngine::handleMidiActionOutputOnAudioThread()` pushes MIDI-originated changes with `fromMidi = true`.
- `MorseProcessor::process()` forwards ONLY `fromMidi != 0` events back to `data.outputParameterChanges`, eliminating circular echo loops when the host automates a parameter directly.
- Fixed `SampleAccurateAutomationQueue`'s missing default constructor so intrusive per-parameter list heads (`paramHead_[]`, `paramTail_[]`, `paramMinSlot_[]`, `paramMaxSlot_[]`, `paramLastSlot_[]`) always start at `-1` even if a caller does not explicitly call `clear()` first.

### 2.4 Sample-Accurate `RestartPattern` (`CC88`) Sub-Block Splitting
- Replaced the single boolean `midiRestartPatternPending_` (which always restarted at sample `0`) with a fixed-capacity, zero-allocation sorted offset array `pendingRestartOffsets_[16]` inside `MorsePluginEngine`.
- `MorsePluginEngine::process()` now merges both automation offsets and MIDI restart offsets into its sub-block splitter, invoking `morse_set_musical_position(dsp_, 0, 0.0, 0, bank, 0)` at the exact `sampleOffset` within the audio buffer.
- Verified in `M321StabilizationTests` (`C09`): `offset=128` matches the un-restarted audio bit-for-bit on frames `0..127` and restarts cleanly at frame `128`.

### 2.5 Pickup / Soft Takeover Re-Arming on External Edits
- `applySnapshotOnAudioThread()` now records which parameters changed from UI/host snapshots **before** advancing `appliedParamRevisions_[]`, and invokes `midiRouter_.notifyParameterEditedExternally(paramId)`.
- `recordDirectHostParamOnAudioThread()` likewise calls `notifyParameterEditedExternally(paramId)`.
- Result: Whenever a user adjusts a knob in the GUI or DAW automation moves a parameter, any MIDI slot with `Pickup = ON` for that parameter re-arms soft takeover so the next far CC value will never cause a sudden jump (`C10` verified).

### 2.6 `CC89` (`TogglePerformanceMode`) Audio-to-Editor Bridge
- `MorseMidiRouter` increments `telemetry_.perfModeToggleSeq` on `MidiActionId::TogglePerformanceMode`.
- `MorseUiEventDispatcherCore::syncMidiTelemetryToUi()` tracks `lastPerfModeToggleSeq`, flips `kUiFlagPerformanceMode` on odd deltas, updates the open UI, and sends the updated `uiFlags` back to `MorseProcessor` without disturbing audio or transport (`B06` verified).

### 2.7 Headless SDK-Independent Dispatcher Layer (`IMorseUiHostAdapter`)
- Extracted `IMorseUiHostAdapter` and `MorseUiEventDispatcherCore` in `plugin/gui/common/MorseUiEventDispatcher.h`, leaving `MorseControllerHostAdapter` as a thin `#ifdef MORSE_HAS_VST3_SDK` wrapper.
- This allows `M321StabilizationTests.cpp` to test the **exact** compiled GeaStack UI (`MorseMiniUiInstance`) + `MorseUiEventDispatcherCore` + `MorsePluginEngine` + `MorseUserPresetStore` end-to-end both locally and under ASan/UBSan/TSan without mocking the UI layer.

### 2.8 Web MIDI Preview Alignment (`src/utils/webMidiPreview.ts`)
- Aligned `webMidiPreview.ts` with canonical `MIDI_MODE_DIRECT`, full `Toggle`/`Momentary`/`Trigger` evaluation for both Parameter and Action slots, `MIDI_ACTION_TOGGLE_PERF_MODE`, and canonical `.morsemidi` (`schema: "morse.midi.profile"`) / `.morsepreset` (`schema: "morse.preset"`) JSON import/export (`v0.3.2.1`).

---

## 3. Verification Boundaries

- **Verified Locally**: `morse_m321_tests` Groups B, C, D (**31/31 PASS**, `--wrap=malloc` + ASan/UBSan), `morse_m32_tests` (**44/44 PASS**), Vitest `m321-midi-contract-and-ui.test.ts` & `m32-ui-midi-performance.test.ts` (**PASS**).
- **Requires CI / External Host (`UNVERIFIED` locally)**: Linking `MorseController.cpp` / `MorseProcessor.cpp` / `MorseVstguiEditor.cpp` against Steinberg VST3 SDK 3.8.1, official Steinberg `validator`, REAPER desktop `IMidiMapping` + `IMidiLearn`, and physical MIDI controllers.
