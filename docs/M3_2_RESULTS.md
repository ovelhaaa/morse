# MORSE M3.2 — MIDI & Performance Edition (`v0.3.2 experimental`) Results

**Milestone**: `M3.2 — MIDI & Performance Edition`  
**Version**: `0.3.2 experimental`  
**Validated Baseline**: `M3.1` (`v0.3.1 experimental`, ref commit `b58700386dcfb9a7deee31464056d81fa6ff2c38`, CI run `51479322972`)  
**DSP Freeze**: **STRICTLY PRESERVED** (`src/dsp/*.ts`, `src/presets/factoryPresets.ts`, canonical parameter IDs `100..118`, and VST3 FUIDs unchanged)

---

## 1. Executive Summary

M3.2 equips MORSE with a complete, host-owned Steinberg VST3 MIDI architecture, a high-contrast stage **Performance Mode**, **Performance Lock**, **User Presets** (`.morsepreset`) + MIDI profile JSON (`.morsemidi`), `v2` CRC-32 state persistence backward-compatible with `v1` projects, and a verified P0 fix for **`Keep Tie Groups` in `MUTATE`**.

Crucially, **zero audio DSP math was altered**. Every MIDI CC, expression sweep, footswitch trigger, and Program Change routes exclusively through the existing `SampleAccurateAutomationQueue` and `applySingleParamOnAudioThread()` path, keeping the M3.0/M3.1 user-approved sound **bit-for-bit identical**.

---

## 2. Honest Multi-Layer Verification Matrix

To avoid conflating simulated checks with real host/hardware testing, every area is reported across 7 explicit verification layers:

| Capability / Suite | Implementation | Unit Test | Simulated Host | Real VST3 Bundle | CI (`windows`/`linux`) | REAPER Desktop | Physical MIDI HW |
|---|---|---|---|---|---|---|---|
| Frozen DSP Parity (`69/69`, 10-min drift `0.000e+0`) | PASS | PASS | PASS | UNVERIFIED (Local) | UNVERIFIED (Pending CI) | UNVERIFIED (Local) | N/A |
| 9 Offline WAV Demos (bit-exact vs M3.0/M3.1, `1.96×` Tie/Stacc) | PASS | PASS | N/A | N/A | UNVERIFIED (Pending CI) | UNVERIFIED (Local) | N/A |
| `Keep Tie Groups` Mutate Fix (`756/1000` & `787/1000` -> `0/1000`) | PASS | PASS | N/A | N/A | UNVERIFIED (Pending CI) | UNVERIFIED (Local) | N/A |
| C++20 MIDI Core (`MIDI01–MIDI30`, 0 RT heap allocs) | PASS | PASS | PASS | UNVERIFIED (Local) | UNVERIFIED (Pending CI) | UNVERIFIED (Local) | UNVERIFIED (Local) |
| Performance Lock, User Presets & `v2`/`v1` State (`P01–P15`) | PASS | PASS | PASS | UNVERIFIED (Local) | UNVERIFIED (Pending CI) | UNVERIFIED (Local) | N/A |
| VST3 `addEventInput`, `IMidiMapping`, `IMidiLearn`, `getUnitByBus` | PASS | PARTIAL (C++ core) | PASS (C++ engine) | UNVERIFIED (Local — no SDK link locally) | UNVERIFIED (Pending CI) | UNVERIFIED (Local) | UNVERIFIED (Local) |
| Canonical GeaStack TS UI (`34,183` lines, strict, `ODR_IDENTICAL`) | PASS | PASS (`129/129`) | PASS (`U24` 498 cmds) | UNVERIFIED (Local) | UNVERIFIED (Pending CI) | UNVERIFIED (Local) | N/A |
| 10 M3.2 Offscreen C++20 Captures (visually verified, `overflow=0`) | PASS | PASS | PASS (Offscreen C++20) | N/A | N/A | UNVERIFIED (Local) | N/A |
| Native Regression Suites (`HostSim 85/85`, `M01–M25`, `E01–E15`, `G01–G25/C01–C12`) | PASS | PASS | PASS | UNVERIFIED (Local) | UNVERIFIED (Pending CI) | UNVERIFIED (Local) | N/A |
| Web MIDI API + Virtual MIDI Diagnostic Drawer (`?view=native-editor`) | PASS | PASS (`m32-ui-midi-performance.test.ts`) | Web Preview Only | N/A (NOT VST3 proof) | N/A | N/A | UNVERIFIED (Local) |

---

## 3. Verified Local Results Summary

- **`npm test`**: **9/9 files, 129/129 tests PASSED**
  - `src/tests/dsp.test.ts` (26/26)
  - `src/tests/morse-articulation.test.ts` (25/25)
  - `src/tests/m3-ui.test.ts` (25/25 — including `U24` Web TS vs Native C++20 `RenderCommandBuffer` exact match: `498` commands, `577` textArena bytes, `514` poly floats, `0` overflow)
  - `src/tests/m31-stability-workflow.test.ts` (20/20)
  - `src/tests/m32-ui-midi-performance.test.ts` (9/9)
  - `src/tests/presets-generator.test.ts` (8/8)
  - `experiments/geastack-ui/web/MorseMiniEditor.test.ts` (7/7)
  - `src/tests/articulation-parity.test.ts` (5/5)
  - `src/tests/m32-mutate-keep-ties.test.ts` (4/4 — 1,000-seed invariant verification across all flag combos & amounts)
- **Native C++20 Suites (GCC 12.2.0, `-std=c++20`, real `libmorse_geastack.a`)**:
  - `morse_m32_tests` (`M32MidiAndPerformanceTests.cpp` with `-DMORSE_WRAP_ALLOC -Wl,--wrap=malloc/calloc/realloc/free`): **44/44 PASSED, 0 FAILED, 0 RT heap allocations**.
  - `morse_plugin_host_tests`: **85/85 PASSED** (version `0.3.2` verified).
  - `morse_native_alloc_trace`: **0 RT allocs, 0 deallocs, 0 bytes** across all 11 RT phases.
  - `morse_native_buffer_safety_test`: **9/9 PASSED**.
  - `morse_native_concurrency_test`: **18/18 PASSED** (up to 64 instances across 8 threads, 0 RT allocs).
  - `M271ArticulationTests`: **4/4 groups (`M01–M25`) PASSED**.
  - `M271EndToEndAudioTests`: **3/3 groups (`E01–E15`) PASSED**.
  - `M27GuiAndConcurrencyTests`: **52/52 PASSED** (`G01–G25` + `C01–C12`, `rtAllocs=0`, `allocs/frame=0` across 100%–200% DPI).
- **DSP Parity & Determinism**:
  - `npm run m2:presets:check`: **PASS**.
  - `npm run parity:full`: **Layer A 69/69 `BIT_EXACT`, Layer B 69/69 `BIT_EXACT`, 10-minute drift `0.000e+0`**.
  - `npm run demo:render`: **9/9 WAVs generated**, `0` clipping, `1.96×` Tie/Staccato RMS ratio.
- **Strict GeaStack UI Compilation**:
  - `npm run ui:generate` (`@geastack/compiler@1.0.101`, **NO `--dynamic-fallback`**): `34,183` C++20 lines, `gea_runtime.h` verified `ODR_IDENTICAL` with `native/generated/gea_runtime.h`.

---

## 4. Visual Evidence (10 C++20 Offscreen Rasterized Captures)

All 10 captures in `experiments/geastack-ui/artifacts/m32_captures/` are **honestly labeled as C++20 offscreen rasterized captures** (`m32_capture_and_verify.cpp` + `morse_rasterizer.cpp`, `1080×620`, `overflow=0`), **NOT** live Windows/REAPER screenshots:

1. `01_Morse_M32_Edit.png` — Edit mode faceplate with `EDIT/PERF`, `MIDI`, `LOCK`, `USER` controls.
2. `02_Morse_M32_PerformanceMode.png` — High-contrast Stage Performance Mode (`PRESET`, `BPM`, `BANK A/B`, `BYPASS`, `TAP`, `LOCK GRID`).
3. `03_Morse_M32_MidiSettings.png` — MIDI Settings modal (`Mappings` tab with 20 default slots, CC/Channel/Mode/Range).
4. `04_Morse_M32_MidiLearn.png` — MIDI Learn armed state banner & waiting target indicator.
5. `05_Morse_M32_ExpressionConfig.png` — Expression Pedal tab (`CC 11 -> DEPTH`, curve selector, Min/Max range, Invert, Pickup).
6. `06_Morse_M32_FootswitchConfig.png` — Footswitch tab (`CC 80 -> BYPASS`, Toggle/Momentary/Absolute/Trigger, duplicate-127 filter).
7. `07_Morse_M32_UserPresets.png` — User Presets modal (`Save Current`, Favorites filter, Load/Duplicate/Rename/2-step Delete confirm).
8. `08_Morse_M32_PerformanceLock.png` — Performance Lock modal (8 independent lock toggles + Lock All / Clear All).
9. `09_Morse_M32_MutateKeepTies.png` — Controlled Mutate popover with `KEEP TIE GROUPS` + `KEEP DENSITY` active.
10. `10_Morse_M32_MidiMonitor.png` — Honest MIDI Monitor showing distinct `MIDI CC` vs `HOST PRM` event rows with timestamps and actions.

---

## 5. Remaining External Verifications (Explicitly `UNVERIFIED` Locally)

1. **GitHub Actions CI (`windows-x64-generic`, `windows-x64-gui`, `linux-x64-generic`, `linux-x64-gui`, `linux-sanitizers`)**: Newly wired with `morse_m32_tests` and `morse_m32_benchmarks`; requires CI run on push/dispatch to produce signed `v0.3.2` `.vst3` bundles, Steinberg `validator` logs, and `Vst3BundleTest` Layer E MIDI verification.
2. **Interactive REAPER Desktop Validation**: Live guitar + REAPER MIDI routing, VST3 MIDI Learn, Program Change, and VSTGUI window scaling on Windows 10/11 & Linux desktop.
3. **Physical MIDI Hardware**: USB-MIDI controllers, expression pedals, 2/4/6-footswitch pedalboards, and future ESP32 USB-MIDI hardware.
