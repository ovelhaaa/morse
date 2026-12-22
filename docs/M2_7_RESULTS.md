# Milestone M2.7 Results — Native Plugin Consolidation & VSTGUI Integration (`v0.2.7 experimental`)

## 1. Executive Summary

Milestone M2.7 successfully consolidated MORSE's native VST3 plugin architecture around:
1. **Canonical TypeScript DSP** -> `@geastack/compiler@1.0.101` (zero `--dynamic-fallback`) -> C++20 (`native/generated/`).
2. **Canonical TypeScript UI Core (GeaPanel-structured)** -> `@geastack/compiler@1.0.101` (zero `--dynamic-fallback`) -> C++20 (`experiments/geastack-ui/native/generated/morse_ui_entry.cpp`) -> `RenderCommandBuffer` -> **native VSTGUI pure-vector `CDrawContext` editor** embedded directly inside the host window (no JUCE, no WebView/Electron, no software bitmap blitting).
3. **Steinberg VST3 SDK `v3.8.1_build_84` (MIT License)** + `THIRD_PARTY_NOTICES.md`.
4. **Windows LF/CRLF preset determinism fix** (`.gitattributes`, `text-normalize.mjs`, 6 Vitest tests).
5. **Four independent CI distribution targets** (`MORSE-v0.2.7-{Linux,Windows}-x64-{Generic,GUI}.zip` + `.sha256`).

## 2. Verified Test & Build Scorecard

| Suite / Artifact | Target | Result | Evidence |
|---|---|---|---|
| Vitest (DSP + Web UI + Presets LF/CRLF) | TS/Web | **39/39 PASS** | `dsp.test.ts` (26), `MorseMiniEditor.test.ts` (7), `presets-generator.test.ts` (6) |
| Preset Sync (`m2:presets:check`) | TS <-> C++ | **PASS** | `16 presets, sha256:a112c92db52a` (CRLF+BOM tolerant, drift rejected) |
| GeaStack DSP & UI Codegen (`1.0.101`) | TS -> C++20 | **PASS** | DSP: 10 TUs (9,036 lines); UI: 8,891 lines; ODR `gea_runtime.h` byte-identical |
| Linux Generic `MORSE.vst3` (`NONE`) | SDK `v3.8.1_build_84` | **PASS** | **2.2 MB**, 0 GUI libs (`ldd`), 3 exported symbols, Steinberg `validator` **47/47**, Layer E **PASS** |
| Linux VSTGUI `MORSE.vst3` (`VSTGUI`) | SDK `v3.8.1_build_84` | **PASS** | **3.6 MB**, 0 `gtkmm`/`sqlite3` (`ldd`), 3 exported symbols, Steinberg `validator` **47/47**, Layer E **PASS** |
| Host Simulation + M2.5 + M2.6 Suite | `morse_plugin_host_tests` | **85/85 PASS** | V01–V25, S01–S12, P01–P10, H01–H16, A01–A10, B01–B12, 0 RT allocs |
| M2.7 Bindings + Concurrency + Benchmarks | `morse_m27_gui_concurrency_tests` | **40/40 PASS** | G01–G20 bindings, G21–G24 1/2/4/8-inst `BIT_EXACT diff=0`, `rtAllocs=0`, 100 open/close cycles |
| Real Xvfb X11 Host Window Embedding | `morse_vstgui_host_window_test` | **28/28 PASS** | Real X11 window + `IRunLoop`, hover=0 edits, Bank B preserves Chain, Depth drag, `IMessage` step edit persisted in `getState()`, 4 real `XGetImage` PNGs (`0.92..0.93` non-bg), 100 real X11 open/close cycles (0 leaked timers/FDs), 4 concurrent X11 windows |
| ASan+UBSan & TSan (Plugin Common + M2.7 Telemetry/Messages/Rasterizer) | Linux x64 | **PASS** | 0 memory errors, 0 UB, 0 data races across 50k concurrent publishes |
| Full GeaStack-linked ASan+UBSan / TSan | 4 GB local container | **UNVERIFIED locally** | 56k-line `gea_runtime.h` under GCC sanitizers exceeded 4 GB RAM cap; wired in GitHub Actions `linux-sanitizers` (16 GB runner) |
| Windows x64 Generic & GUI CI Builds | `windows-latest` (`clang-cl`) | **UNVERIFIED locally** | Configured in `.github/workflows/plugin.yml`; awaits GitHub Actions runner execution |
| Physical Desktop REAPER DAW Test | Linux / Windows REAPER | **UNVERIFIED locally** | Headless container has no REAPER DAW; step-by-step checklist in `docs/REAPER_QUICKSTART.md` |

## 3. Real Visual Captures (`XGetImage` from Live X11/Xvfb Window)

- `experiments/geastack-ui/artifacts/vstgui_x11_default.png` (900×420, 100%, Bank A default)
- `experiments/geastack-ui/artifacts/vstgui_x11_bank_b_edited.png` (900×420, 100%, Bank B active, `CHAIN AABB` preserved, Depth 66%, Step 1 edited)
- `experiments/geastack-ui/artifacts/vstgui_x11_150pct.png` (1350×630, 150% HiDPI)
- `experiments/geastack-ui/artifacts/vstgui_x11_200pct.png` (1800×840, 200% HiDPI)

## 4. Key Engineering Findings & Fixes Delivered

1. **Canonical Parameter ID Alignment**: Automated G-tests caught a parameter-ID offset between `MorseMiniState.ts` and `MorseParameterIds.h` (e.g., `kParamSwing=110`, `kParamPattern=115`, `kParamChain=116`), plus division/shape/chain table alignment — fixed and verified 40/40 PASS.
2. **Upstream VSTGUI4 Linux Cairo-XCB Reopen Crash**: The 100-cycle X11 test exposed a real upstream crash in VSTGUI4's `x11platform.cpp` (`cairo-xcb-screen.c:219`) when closing and reopening the last editor window. Fixed cleanly in `MorseVstguiEditor::close()` via `cairo_device_finish()` without modifying SDK files; all 100 real X11 open/close cycles now pass cleanly.
3. **Zero Symbol Leakage**: Added `plugin/vst3/morse_vst3_linux.map` so both Generic and VSTGUI `MORSE.so` export strictly the 3 standard VST3 symbols (`GetPluginFactory`, `ModuleEntry`, `ModuleExit`).
