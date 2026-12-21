# MORSE M2.6 — Consolidated Results & M3 Decision Matrix

## 1. Executive Summary
Milestone M2.6 achieved both independent goals cleanly:
1. **Part A — VST3 v0.2.6 Stabilization**: Fixed the A/B bank selection mailbox/reset bug (`B01–B12`, `85/85` host tests PASS), accelerated dense automation bursts by **`15.5×–19.4×`** with `0` RT allocations (`3.75 ms -> 0.227 ms` on `2,432` events/block), closed Controller/Processor/ProgramList 16-preset synchronization gaps with zero edit feedback loops, and hardened Windows x64 codegen/CI scripts for `MORSE-v0.2.6-Windows-x64.zip` and `MORSE-v0.2.6-Linux-x64.zip`.
2. **Part B — GeaStack Native GUI Feasibility**: Audited the real published `@geastack/*` packages (`@geastack/engine@0.1.66`, `@geastack/windows@0.1.17`, `@geastack/linux@0.1.13`, `@geastack/targets@0.2.28`), ruled out **Architecture A (Full GeaStack GUI)** as **`NO-GO`** due to process-wide singletons (`Document::instance()`, `g_window`, `g_framebuffer`) and standalone event loops, and **built, compiled, rendered, benchmarked, and VST3-integrated Architecture B (GeaStack UI Logic + Native Renderer)** behind `MORSE_ENABLE_EXPERIMENTAL_GUI=OFF` with **`100%` native GeaStack certification (`0` boxed, `0` refusals), `44–53 µs` command generation, `0` allocs/frame, `+285 KiB` binary delta, `BIT_EXACT` audio coexistence, and `47/47` Steinberg validator PASS**.

---

## 2. Full Verification & Regression Matrix (Strict Honesty)

| Suite / Gate | Scope | Result | Status |
|---|---|---|---|
| TypeScript Vitest Suite (`npm test`) | 26 DSP/preset tests + 3 Mini Editor UI tests | **29/29 PASS** | **VERIFIED** |
| Canonical Preset Header Sync (`npm run m2:presets:check`) | 16 factory presets TS vs C++ header (`sha256:a112c92db52a`) | **PASS** | **VERIFIED** |
| Parity Full Suite (`npm run parity:full`) | Layer A 69/69 + Layer B 69/69 + 10-min drift (`28.8M` samples) | **69/69 `BIT_EXACT`**, drift `0.000e+0` | **VERIFIED** |
| Plugin Host Simulation Suite (`morse_plugin_host_tests`) | `V01–V25`, `S01–S12`, `P01–P10`, `H01–H16`, `A01–A10`, `B01–B12` | **85/85 PASS**, `0` RT allocs | **VERIFIED** |
| Native Concurrency Suite (`morse_native_concurrency_test`) | `C01–C18` (up to 64 instances, 8 threads) | **18/18 PASS**, `0` RT allocs, `0` bit diffs | **VERIFIED** |
| Native Buffer Safety (`morse_native_buffer_safety_test`) | `BS01–BS09` (mono/stereo, in-place, chunking, NaN/Inf, latency=0) | **9/9 PASS** | **VERIFIED** |
| Allocation Audit (`run-alloc-trace.mjs`) | 11 RT scenarios (cold, warm, automation, reset, cross-thread) | **11/11 = `0` allocs, `0` deallocs** | **VERIFIED** |
| Sanitizers on `plugin/common` (`PluginCommonSanitizerTest`) | ASan + UBSan + TSan (params, HostSync, dense auto, TripleBuffer) | **ASan+UBSan PASS, TSan PASS** | **VERIFIED** |
| Automation Queue Benchmark (`AutomationQueueBenchmark.cpp`) | 20 scenarios (`0..2432` events × `32..512` frames) | **`15.5×–19.4×` speedup**, `0` allocs | **VERIFIED** |
| Stable Linux `MORSE.vst3` v0.2.6 (`EXPERIMENTAL_GUI=OFF`) | Steinberg `validator` `v3.7.12_build_20` + Layer E + ZIP/SHA-256 | **`47/47 PASS`**, Layer E **PASS** (`maxDiff=0`), `931 KiB` ZIP | **VERIFIED** |
| Experimental GUI `MORSE.vst3` (`EXPERIMENTAL_GUI=ON`) | Steinberg `validator` + Layer E + `ExperimentalGuiViewTest` | **`47/47 PASS`**, Layer E **PASS**, **25 cycles + 4 views + `BIT_EXACT` PASS** | **VERIFIED** |
| Shared GeaStack Mini Editor PoC + 4 Real PNG Captures | Web Canvas 2D + Native C++20 RGBA8888 + DSP coexistence + bench | **PASS**, `4` PNGs saved, `0` allocs/frame | **VERIFIED** |
| GitHub Actions `windows-latest` (`ClangCL` x64) Execution | `MORSE-v0.2.6-Windows-x64.zip` build + Windows `validator` | Workflow & scripts hardened; not executed locally | **`UNVERIFIED`** (requires GH Actions run) |
| Full GeaStack Runtime under ASan/TSan | GeaStack custom allocator/runtime internals | Out of scope for sanitizer instrumentation | **`UNVERIFIED`** |
| Real Desktop DAW Auditory / Visual Test (REAPER / Ableton / Bitwig) | Live DAW hosting on Windows/Linux desktop | Headless container without desktop DAW | **`UNVERIFIED`** (requires host DAW test) |

---

## 3. Native GUI Architecture Comparative Matrix (A–E)

| Architecture | Description | Multi-Instance Safe | Child-Window VST3 (`IPlugView`) | Code Shared (Web / Desktop / Embedded) | Licensing Risk | Estimated M3 Effort | Classification |
|---|---|---|---|---|---|---|---|
| **A — Full GeaStack GUI** | `@geastack/engine` + `@geastack/windows` / `@geastack/linux` | **NO** (`Document::instance()`, `g_window`, `g_framebuffer`) | **NO** (standalone `.exe` + own event loop) | High (Web via simulator, embedded via GPL targets) | **HIGH** on embedded (`@geastack/targets` GPL-3.0-only) | High rewrite of upstream runtime | **`NO-GO`** |
| **B — GeaStack UI Logic + Native Renderer** | Canonical TS UI -> `geatsc` (`RenderCommandBuffer`) + Native RGBA/GPU rasterizer & OS blit | **YES** (verified 4 VST3 views / 8 native) | **YES** (verified `IPlugView`, needs OS blit/events in M3) | **100% logic/layout/theme/grid shared** across Web, Desktop, Embedded | **LOW** (`@geastack/compiler` Apache-2.0 only) | Medium (OS blit + font + mouse glue on Win/Lin/Mac) | **`GO`** |
| **C — VSTGUI Native** | Pure C++ UI written directly on Steinberg `vstgui4` | **YES** | **YES** (native SDK integration) | **0%** (duplicates all UI logic away from Web/Embedded) | **LOW** (BSD-3-Clause) | Medium-High (duplicates full MORSE editor in C++) | **`CONDITIONAL GO`** |
| **D — Hybrid: GeaStack UI Logic + VSTGUI `CView`/`CDrawContext`** | Canonical TS UI -> `geatsc` (`RenderCommandBuffer`) executed inside VSTGUI `CView` | **YES** | **YES** (battle-tested Win32/X11/Cocoa + HiDPI + native text/events) | **100% logic/layout/theme/grid shared** across Web, Desktop, Embedded | **LOW** (Apache-2.0 + BSD-3-Clause) | **LOWEST** (~400 LOC C++ `CDrawContext` command executor + event forwarder) | **`GO (Recommended M3 Path)`** |
| **E — Custom C++ Renderer (No GeaStack GUI, No VSTGUI)** | Hand-written C++ UI + Win32/Direct2D + X11/Cairo + Cocoa/Metal | **YES** | **YES** | **0%** (full manual divergence from Web) | **LOW** | Highest (3 OS backends + full UI rewrite) | **`CONDITIONAL GO`** |

---

## 4. Objective Answers to the 7 Final M3 Engineering Questions

1. **Is the M2.5 VST3 plugin now stabilized for real Windows/Linux DAW testing?**
   - **Yes (Linux verified locally; Windows ready for GitHub Actions CI run).** A/B bank switching (`B01–B12`), dense automation (`15.5×–19.4×` faster, `0` RT allocs), and 16-preset Controller/Processor synchronization are all fixed and verified with Steinberg `validator 47/47` and Layer E. Windows x64 execution remains `UNVERIFIED` until the hardened `.github/workflows/plugin.yml` runs on `windows-latest`.
2. **Is Architecture A (Full GeaStack GUI via `@geastack/engine` + `@geastack/windows`/`@geastack/linux`) viable for a VST3 plugin?**
   - **No (`NO-GO`).** Direct source inspection proved process-wide singletons (`Document::instance()`, `g_window`, `g_framebuffer`), standalone `wWinMain`/SDL2 event loops, and zero child-window embedding.
3. **Is Architecture B (GeaStack-compiled canonical TS UI logic + `RenderCommandBuffer`) viable for a real VST3 plugin?**
   - **Yes (`GO`).** Empirically proven in M2.6: `100%` native compilation (`0` boxed, `0` refusals), `44–53 µs/frame` command generation, `0` allocations/frame, `+285 KiB` binary delta, full multi-instance isolation, and `BIT_EXACT` DSP coexistence inside the same `MORSE.so` binary.
4. **Can GeaStack DSP and GeaStack UI safely share one VST3 binary without interference?**
   - **Yes**, with one documented adapter requirement: compile UI in `--translation-units single` and macro-remap `__gea_top_level` and `drainMicrotasks` in the adapter header (zero edits to generated code). Proven with `47/47` validator PASS and `maxDiff = 0.0` audio invariance.
5. **What is the best GUI architecture for Milestone M3 (Full Production Custom MORSE VST3 Editor)?**
   - **Architecture D (GeaStack UI Logic + VSTGUI `CView`/`CDrawContext`)** — or Architecture B with Direct2D/CoreGraphics/Cairo if avoiding VSTGUI's Linux package footprint is prioritized. Architecture D gives the highest engineering leverage: 100% single-source-of-truth TypeScript UI layout/theme/grid/interaction logic shared across Web, Desktop VST3, and future Embedded displays, while inheriting VSTGUI's mature Win32/macOS/Linux child-window hosting, HiDPI, native typography, and mouse/keyboard dispatch.
6. **Does using GeaStack for UI lock MORSE into GPL-3.0 for future embedded hardware?**
   - **No, as long as MORSE stays on Architecture B/D (`@geastack/compiler` Apache-2.0 only)** and avoids `@geastack/targets` / `@geastack/chips` / `@geastack/geaos` (which are `GPL-3.0-only`).
7. **Is the stable generic-editor `MORSE.vst3` v0.2.6 completely isolated from experimental M2.6 GUI code?**
   - **Yes.** `MORSE_ENABLE_EXPERIMENTAL_GUI` defaults to `OFF` in `plugin/CMakeLists.txt` and CI workflows; when `OFF`, zero experimental GUI files are compiled or linked and `MORSE.so` has zero GUI library dependencies.
