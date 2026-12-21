# M2.6 — Baseline Audit (Pre-M2.6 State)

This document records the exact verified state of the MORSE repository at the start of **Milestone M2.6 (VST3 Stabilization + GeaStack Native GUI Feasibility)** prior to any code modifications.

---

## 1. Environment & Installed Toolchain

| Component | Audited State |
|---|---|
| Workspace root | `/app/applet` (exported snapshot without `.git` metadata) |
| Node.js | `v22.24.0` |
| TypeScript | `^7.0.2` (`package.json`), Vitest `^5.1.2` |
| GeaStack Compiler (DSP) | `@geastack/compiler@1.0.101` (exact pinned version in `package.json`, untouched for DSP) |
| C++ Compiler | `g++ (Debian 12.2.0-14+deb12u1) 12.2.0` (`C++20`, Linux `x86_64`) |
| Build helpers | `python3`, `curl`, `git` available; `cmake` / `ninja` / Steinberg VST3 SDK not pre-installed in container root (M2.5 fetched CMake + VST3 SDK `v3.7.12_build_20` into `/tmp` for local Linux validation) |
| Windows toolchain | Not available in headless Linux `x86_64` container (`WINDOWS X64 RELEASE` CI configured for `windows-latest` + `-T ClangCL`) |

---

## 2. Confirmed Architectural Baseline (from M2.5)

Audited directly against source files (`src/dsp/`, `src/presets/`, `native/`, `plugin/`, `tools/geastack/`, `.github/workflows/plugin.yml`):

1. **Canonical DSP**: `src/dsp/` (pure TypeScript, fixed-size typed arrays, zero RT allocations) compiled to C++20 into `native/generated/` via `@geastack/compiler@1.0.101` strictly without `--dynamic-fallback` and without `-ffast-math`.
2. **Compact Multithreaded Runtime**: `-DGEA_RUNTIME_COMPACT_ALLOCATION=1` (`~22.46 KB/instance`, multithreading preserved).
3. **Native C ABI v2**: `native/adapter/morse_c_api.h` + `morse_c_api.cpp` (unbounded opaque `MorseInstance*` handles, RAII SSE FTZ/DAZ guard).
4. **VST3 Wrapper (`plugin/vst3/`, v`0.2.5`)**:
   - Official Steinberg VST3 SDK `v3.7.12_build_20` (`SMTG_ENABLE_VSTGUI_SUPPORT OFF`, zero JUCE dependency).
   - `MorseProcessor` (`AudioEffect`), `MorseController` (`EditControllerEx1` + `IUnitInfo` 16-preset `ProgramList` id `118`), generic DAW editor.
   - Stable FUIDs (`0x4D525345/0x50524F43/0x00020200/0x9A7C3E11` and `0x4D525345/0x4354524C/0x00020200/0x4B82D5F2`) and 19 stable parameter IDs (`100..118`).
5. **Pre-existing M2.5 Verification Artifacts (`native/build/m25-local-validation/` & `release-compact/bin/`)**:
   - `26/26` Web/TS Vitest tests.
   - `69/69` Layer A & B `BIT_EXACT` parity + 10-min drift `0.000e+0`.
   - `73/73` `morse_plugin_host_tests` (`V01–V25`, `S01–S12`, `P01–P10`, `H01–H16`, `A01–A10`).
   - `18/18` concurrency (`C01–C18`), `9/9` buffer safety (`BS01–BS09`), `11/11` RT alloc trace `0` allocs.
   - `47/47` Steinberg `validator` PASS + Layer E PASS on Linux `x86_64` `MORSE.vst3` (`v0.2.5`).

---

## 3. Baseline Issues Identified in Audit for M2.6 Part A

1. **A/B Bank Selection Bug (`MorsePluginEngine.cpp`)**:
   - `setParameterPlainFromUi()` before `prepare()` leaves a dirty snapshot (`gen=1`, `resetClockSeq=0`) in `controlMailbox_`.
   - `prepare()` applies `initSnap` (`gen=2`, `resetClockSeq=1`) directly without draining/publishing to `controlMailbox_`.
   - On block 1, `process()` consumes stale `gen=1` because line 618 checks `snap.generation != appliedGen_` instead of `>`, reverting `appliedResetClockSeq_` back to `0`.
   - On subsequent UI edits (`kParamQuantize=0`, `kParamPattern=1`), `applySnapshotOnAudioThread()` spuriously triggers `resetClock = true` and executes `morse_reset(dsp_)` **after** `morse_select_bank(dsp_, 1, 1)`, resetting `playingBank` back to `seq._chainSeq0` (`0`).
   - Secondary related issues: `MorsePluginEngine::reset()` calls `morse_reset()` without re-applying manual `kParamPattern`, and `MorseHostSync.h` (`computeMusicalPositionFromPpq`) asymmetrically honored `selectedBank` for `Chain=A` (`0`) but hardcoded `1` for `Chain=B` (`1`).
2. **Dense Automation Queue Bottleneck (`MorseAutomation.h`)**:
   - `pushInternal()` performs linear coalescing scan `O(count_)` on every push, and on every overflow event (`count_ == 256`) rescans all 256 slots (`O(256)`) multiple times per pushed event, resulting in `O(N * 256)` quadratic-like cost under bursts (`512`, `2432` events).
3. **VST3 Controller / Preset Consistency (`MorseController.cpp` / `MorseProcessor.cpp`)**:
   - Selecting a factory preset via `kParamFactoryPreset` / `ProgramList` in the generic DAW editor updates only `kParamFactoryPreset` in `MorseController` unless `MorseController` propagates the preset's 16 parameter values to its parameter model and notifies the host (`IComponentHandler` / `restartComponent(kParamValuesChanged)`) cleanly without feedback loops.
4. **Windows Portability (`tools/geastack/generate.mjs` & `tools/microbench/run-microbench.mjs`)**:
   - Hardcoded `node_modules/.bin/geatsc` invoked via `execFileSync` fails on Windows (`ENOENT` / `.cmd` wrapper requires shell). Must resolve the real JS entrypoint via `node_modules/@geastack/compiler/package.json` (`bin.geatsc`) and invoke with `process.execPath`.
