# MORSE M2.7.1 — First Playable Windows Build (`v0.2.7.1 experimental`) Results

## 1. Executive Summary

Milestone **M2.7.1** resolves the Windows CI `npx ENOENT` blocker, hardens Windows `clang-cl` C++/CMake/CI packaging, unifies canonical musical articulation rules (`Tie`, `Staccato`, `Mute`, `Accent`, `Ratchet`) across DSP, Web, and Native GeaStack UI with atomic multi-step `IMessage` batching, closes the M2.7 same-instance concurrency gap (`C01–C12`), eliminates a 22× audio-thread pattern-update bottleneck discovered during percentile profiling, and delivers a deterministic 9-clip offline WAV demo suite plus PT-BR/EN REAPER verification guides.

## 2. Verification Summary (Strict Honesty Matrix)

| Verification Area | Status | Evidence |
|---|---|---|
| Windows `npx ENOENT` fix (`run-tsx.mjs`, zero `npx`) | **PASS (Local)** / **UNVERIFIED (win-latest CI)** | `presets-generator.test.ts` 8/8 PASS (spaces + external `cwd`), zero executable `npx` calls |
| Canonical Musical Articulation (`M01–M25`) | **PASS** | `src/tests/morse-articulation.test.ts` 25/25 PASS + `M271ArticulationTests.cpp` 4/4 groups PASS on real audio |
| End-to-End GUI -> Audio (`E01–E15`) | **PASS** | `M271EndToEndAudioTests.cpp` 3/3 groups PASS (including bit-exact save/restore & zero-dirty restore) |
| Same-Instance Real Concurrency (`G01–G25` + `C01–C12`) | **PASS** | `morse_m27_gui_concurrency_tests` **52/52 PASS**, `0` RT allocs, `0` non-finite samples |
| Performance Percentiles (Scenarios A–G) | **PASS** | `morse_m271_benchmarks`: Scenario A `p50=7.17 µs`, Scenario C `p50=7.34 µs` (`p99=16.61 µs`, `0.62%` budget), `0` RT allocs |
| Full DSP Bit-Exact Parity (`npm run parity:full`) | **PASS** | `69/69 BIT_EXACT` (Layer A & B, `4,480,926` frames, `0.000e+0` 10-min clock drift) |
| Legacy Host Tests (`morse_plugin_host_tests`) | **PASS** | `85/85 PASS`, `0` RT allocs |
| Vitest Suite (`npm test`) & Presets Check | **PASS** | `66/66 PASS` (4 files), `m2:presets:check` PASS (16 factory presets untouched) |
| Local Sanitizers (`PluginCommonSanitizerTest`) | **PASS (Partial)** | ASan+UBSan PASS, TSan PASS; full GeaStack sanitizer build wired in `linux-sanitizers` CI job |
| Offline WAV Demo Suite (`npm run demo:render`) | **PASS** | 9 deterministic 48 kHz / 24-bit WAVs + `manifest.json`, `0` clipping, Tie/Staccato RMS `1.96×` |
| Windows `x64` `MORSE.vst3` CI Build + Validator | **UNVERIFIED** | Requires GitHub Actions `windows-latest` execution of `.github/workflows/plugin.yml` |
| Linux `x64` `MORSE.vst3` VSTGUI Rebuild + Validator | **UNVERIFIED (v0.2.7.1)** | Local container lacks `cmake`/X11/Cairo headers; wired in `linux-x64-gui` & `linux-x64-generic` CI jobs |
| Physical REAPER Desktop Listening & UI Session | **UNVERIFIED** | Headless container; manual 5-min test & 16-item checklist provided in `docs/REAPER_QUICKSTART_PT_BR.md` |

## 3. Deliverables Index

- [`docs/M2_7_1_BASELINE.md`](M2_7_1_BASELINE.md)
- [`docs/M2_7_1_WINDOWS_BUILD.md`](M2_7_1_WINDOWS_BUILD.md)
- [`docs/M2_7_1_ARTICULATION.md`](M2_7_1_ARTICULATION.md)
- [`docs/M2_7_1_END_TO_END.md`](M2_7_1_END_TO_END.md)
- [`docs/M2_7_1_CONCURRENCY.md`](M2_7_1_CONCURRENCY.md)
- [`docs/M2_7_1_BENCHMARKS.md`](M2_7_1_BENCHMARKS.md)
- [`docs/REAPER_QUICKSTART.md`](REAPER_QUICKSTART.md) & [`docs/REAPER_QUICKSTART_PT_BR.md`](REAPER_QUICKSTART_PT_BR.md)
- `experiments/geastack-ui/artifacts/m271_benchmarks.json`
- `tools/demos/diagnostic-fixtures.ts` & `tools/demos/render-wav-demos.ts` (`npm run demo:render` -> `dist-demos/`)
