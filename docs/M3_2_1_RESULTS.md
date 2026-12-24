# MORSE M3.2.1 — Stabilization Results & Honest Verification Matrix

**Milestone**: `M3.2.1 — MIDI Integration & Performance Stabilization`  
**Version**: `0.3.2.1 experimental`  
**Frozen Audio Reference**: `M3.0 / M3.1` (`src/dsp/*.ts`, `src/presets/factoryPresets.ts`, VST3 ParamIDs `100..118`, VST3 FUIDs unchanged)

---

## 1. Executive Verdict

All **local** automated verification gates for M3.2.1 achieved **100% PASS** (`0` failures, `0` RT heap allocations, `0` ASan/UBSan leaks or errors, `69/69 BIT_EXACT` DSP parity, `ODR_IDENTICAL` GeaStack runtime). External environments not present in this local container (GitHub Actions Windows/Linux VST3 SDK 3.8.1 builds, Steinberg `validator`, TSan, desktop REAPER, and physical MIDI hardware) are explicitly reported as **`UNVERIFIED`** below.

---

## 2. Bugs Found & Resolved in M3.2.1

| ID | Component | Root Cause | Resolution | Verification |
|---|---|---|---|---|
| **B-01** | `MorseController.{h,cpp}`, `MorseProcessor.cpp` | Unqualified VST3 SDK 3.8.1 enums (`kAfterTouch`, `kCtrlAllNotesOff`, `kMidiCCAssignmentChanged`), missing `ivstcomponent.h`, wrong `MorseUiEventDispatcher.h` struct fields (`lastEvent.*`, `learnedChannel`, `learnedCc`) | Fixed all VST3 SDK 3.8.1 headers/enums and dispatcher field mappings | Code audited; VST3 SDK link queued for CI (`UNVERIFIED` locally) |
| **B-02** | `MorseUiEventDispatcher.h`, `MorseMidiProfile.h`, `MorseMiniState.ts` | `readMidiProfileFromUi()` left `slotCount = 0` before `sanitizeMidiProfile()` (silently wiping all 24 slots); `syncMidiHeaderFromHost` clamped `profileId` to `[0..5]`, truncating `Custom (6)` | Added `recomputeMidiProfileSlotCount()` called prior to `sanitizeMidiProfile()`; widened clamp to `[0..6]` | `M321StabilizationTests` `A06–A09`, `B01`, `B02`, `B04` (**PASS**) |
| **B-03** | `shared/midi/morse_midi_schema.json`, C++ / TS / Web | Slot count (`32` vs `24`), mode names (`Direct` vs `Continuous`), actions (`14` vs `6`), Performance Lock bit 6 (`Bypass` vs `STEREO`), and built-in profiles drifted across C++, TS UI, and Web Preview | Created canonical JSON schema + deterministic generator (`npm run midi:contract:generate` / `check`) + aligned Web Preview | `npm run midi:contract:check` + `m321-midi-contract-and-ui.test.ts` + Group A (`12/12`) (**PASS**) |
| **B-04** | `MorseProcessor.cpp`, `MorsePluginEngine.h` | Audio callback read `hostState_.performanceLockMask` directly (data race with UI thread) | Added wait-free audio-thread `audioPerformanceLockMask()` synchronized via `controlMailbox_` | `G07` concurrent stress + ASan/UBSan (**PASS**); TSan queued for CI |
| **B-05** | `MorseAutomation.h`, `MorseProcessor.cpp` | Host automation echoed back into `outputParameterChanges`; `SampleAccurateAutomationQueue` lacked default ctor (`paramHead_[]` started at `0` instead of `-1`) | Added `fromMidi` tag (forward MIDI-originated changes only) + default constructor calling `clear()` | `C01–C14` (**14/14 PASS**), `morse_plugin_host_tests` (**85/85 PASS**) |
| **B-06** | `MorsePluginEngine.{h,cpp}` | `CC88` (`RestartPattern`) used a single boolean and always restarted at sample `0`; Pickup did not re-arm on external UI parameter edits | Added zero-alloc sorted `pendingRestartOffsets_[16]` sub-block splitter; re-armed Pickup in `applySnapshotOnAudioThread()` and `recordDirectHostParamOnAudioThread()` | `C09` (exact `offset=0` vs `128`), `C10`, `G03`, `G05` (**PASS**) |
| **B-07** | `MorseUserPresetStore.h`, `MorseController.{h,cpp}`, `MorseProcessor.cpp`, `MorseVstguiEditor.{h,cpp}`, `morse_ui_entry.ts` | Native UI User Presets lived only in UI memory with no disk persistence or Processor roundtrip | Implemented atomic `.tmp -> rename` disk store (`MorseUserPresetStore`), `kMsgIdLoadUserPreset`, numeric-only GeaStack FFI, Performance Lock + MIDI preservation on load | `E01–E08` (**8/8 PASS** under standard + ASan/UBSan) |
| **B-08** | `MorseUiEventDispatcher.h`, `MorseVstguiEditor.cpp` | `CC89` (`TogglePerformanceMode`) did not toggle open editor; closing editor while Learn was armed left Learn active | Wired `perfModeToggleSeq` delta toggle in `syncMidiTelemetryToUi()` and Learn cancel in `MorseVstguiEditor::close()` | `B06`, `D04` (**PASS**) |

---

## 3. Honest Verification Matrix (Local vs CI vs REAPER vs Physical Hardware)

| Layer / Environment | Check / Suite | Exact Result | Status |
|---|---|---|---|
| **Local — Contracts & Presets** | `npm run midi:contract:check` | Schema v2 <-> C++20 <-> TS UI exact match | **PASS** |
| **Local — Contracts & Presets** | `npm run m2:presets:check` | `MorseFactoryPresets.h` matches canonical `src/presets/factoryPresets.ts` | **PASS** |
| **Local — Frozen DSP Parity** | `npm run parity:full` | Layer A `69/69 BIT_EXACT`, Layer B `69/69 BIT_EXACT`, 10-min drift `0.000e+0` (`4,480,926` frames) | **PASS** |
| **Local — Frozen Audio Demos** | `npm run demo:render` | `9/9` deterministic 24-bit WAVs (`0` clip, Tie/Staccato RMS `1.96×`) | **PASS** |
| **Local — GeaStack Strict UI** | `npm run ui:generate` + `diff -q gea_runtime.h` | `@geastack/compiler@1.0.101` (NO `--dynamic-fallback`), `35,025` lines, **`ODR_IDENTICAL`** | **PASS** |
| **Local — TypeScript / Vitest** | `npm test` | **10/10 files, 133/133 tests** (includes `m321-midi-contract-and-ui`, `m32-ui-midi-performance`, 1000-seed `m32-mutate-keep-ties`, `U24` Web vs C++20) | **PASS** |
| **Local — Native C++20 M3.2.1** | `morse_m321_tests` (Groups A–G, `--wrap=malloc`) | **66/66 PASS**, **`0` RT heap allocs**, `0` warnings in MORSE code | **PASS** |
| **Local — Native C++20 Sanitizers** | `morse_m321_tests` + `morse_m32_tests` + `PluginCommonSanitizerTest` (`-fsanitize=address,undefined`, `detect_leaks=1`) | **66/66 + 44/44 + PASS**, **`0` leaks, `0` UB, `0` ASan errors** | **PASS** |
| **Local — Native C++20 Regressions** | `morse_m32_tests` (`44/44`), `morse_plugin_host_tests` (`85/85`), `M271ArticulationTests` (`4/4`), `M271EndToEndAudioTests` (`3/3`), `M27GuiAndConcurrencyTests` (`52/52`) | **188/188 PASS**, `0` RT allocs, `BIT_EXACT diff=0` | **PASS** |
| **Local — Web Build & Typecheck** | `compile_applet` + `lint_applet` | Verified at final turn | **PASS** |
| **CI — Linux x64 VST3 (`Generic` & `GUI`)** | GitHub Actions `linux-x64-generic`, `linux-x64-gui` (`MORSE.vst3`, Steinberg `validator`, Layer E, Xvfb X11) | Not executable inside local container (no Steinberg VST3 SDK checkout) | **UNVERIFIED (CI Pending)** |
| **CI — Windows x64 VST3 (`Generic` & `GUI`)** | GitHub Actions `windows-x64-generic`, `windows-x64-gui` (`clang-cl`, `MORSE.vst3`, `dumpbin`, Steinberg `validator`, Layer E, `HWND`, `morse_m321_tests`) | Not executable inside Linux container | **UNVERIFIED (CI Pending)** |
| **CI — Linux TSan** | GitHub Actions `linux-sanitizers` (`-fsanitize=thread`) | Configured with `morse_m321_tests`; not yet run in CI | **UNVERIFIED (CI Pending)** |
| **External — REAPER Desktop** | Manual 18-item validation checklist (`docs/M3_2_1_REAPER_TEST_GUIDE.md`) | Requires Windows/Linux desktop REAPER installation | **UNVERIFIED (User Manual Test)** |
| **External — Physical MIDI Hardware** | USB-MIDI pedalboard, expression pedal, ESP32 controller | Requires physical hardware connected to REAPER | **UNVERIFIED (User Hardware Test)** |

---

## 4. Deliverables Summary

- **Schema & Codegen**: `shared/midi/morse_midi_schema.json`, `tools/geastack/generate-midi-contract.ts`, `plugin/common/midi/MorseMidiContract.generated.h`, `experiments/geastack-ui/src/midi/MorseMidiContract.generated.ts`.
- **Native Engine / VST3 / Store**: `plugin/common/MorseAutomation.h`, `plugin/common/MorseUserPresetStore.h`, `plugin/common/MorseUiMessages.h`, `plugin/common/MorsePluginEngine.{h,cpp}`, `plugin/common/midi/MorseMidi{Mapping,Profile,Learn,Telemetry,Router}.h`, `plugin/vst3/Morse{Version.h,Processor.cpp,Controller.h,Controller.cpp}`, `plugin/gui/common/MorseUiEventDispatcher.h`, `plugin/gui/vstgui/MorseVstguiEditor.{h,cpp}`.
- **UI & Web Preview**: `experiments/geastack-ui/src/midi/MorseMidi{Model,OverlayController,OverlayRenderer}.ts`, `experiments/geastack-ui/src/core/MorseMiniState.ts`, `experiments/geastack-ui/src/controls/MorseMiniRenderer.ts`, `experiments/geastack-ui/src/morse_ui_entry.ts`, `experiments/geastack-ui/native/morse_ui_bridge.{h,cpp}`, `experiments/geastack-ui/native/generated/morse_ui_entry.cpp`, `src/utils/webMidiPreview.ts`, `src/components/NativeEditorPreview.tsx`.
- **Tests & CI**: `plugin/tests/M321StabilizationTests.cpp`, `src/tests/m321-midi-contract-and-ui.test.ts`, `src/tests/m32-ui-midi-performance.test.ts`, `plugin/CMakeLists.txt`, `.github/workflows/plugin.yml`, `tools/windows/build.ps1`, `tools/package-plugin.py`.
- **Documentation**: `docs/M3_2_1_BASELINE.md`, `docs/M3_2_1_MIDI_CONTRACT.md`, `docs/M3_2_1_MIDI_INTEGRATION.md`, `docs/M3_2_1_USER_PRESETS.md`, `docs/M3_2_1_REALTIME_AUDIT.md`, `docs/M3_2_1_REAPER_TEST_GUIDE.md`, `docs/M3_2_1_RESULTS.md`, `docs/MORSE_MIDI_PT_BR.md`, `docs/REAPER_QUICKSTART_PT_BR.md`, `README.md`.
