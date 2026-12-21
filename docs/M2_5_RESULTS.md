# M2.5 — Results & Verdict (`v0.2.5 experimental`)

**M2.5 — Plugin Correctness & First DAW Build** resolves all functional issues identified in the independent post-M2 audit, validates real compilation and official Steinberg validation of `MORSE.vst3` on Linux `x86_64`, and prepares the Windows `x64` (`clang-cl`) release pipeline — while keeping **TypeScript (`src/dsp/`) as the single canonical DSP source** compiled to C++20 via `@geastack/compiler@1.0.101`.

---

## 1. Executive Summary

| Area | M2.5 Outcome |
|---|---|
| **P0-1: Bidirectional State Persistence & BPM Isolation** | **FIXED & VERIFIED** (`S01–S12` + Layer E). Audio-thread automation updates mirror back to host `getState()` via a wait-free `TripleBuffer`, `processParameterFlush()` handles zero-frame host flushes with `0` allocations, and temporary `Host Sync` tempo never overwrites saved `internalBpm`. |
| **P0-2: Atomic Preset & Parameter Snapshots** | **FIXED & VERIFIED** (`P01–P10`). Every snapshot carries all 19 parameters and all 4 pattern banks (`AL/AR/BL/BR`) with monotonic per-parameter revisions, eliminating split-state windows. All 16 factory presets remain `BIT_EXACT`. |
| **P0-3: Sub-Block Sample-Accurate Host Sync** | **FIXED & VERIFIED** (`H01–H16`). Per-segment `HostSyncTracker::evaluate()` with cumulative `cursor`-based PPQ integration achieves `maxAudioDiff=0` (`0` bit mismatches) across mid-block division, steps, swing, chain, tempo, seek, loop, and negative pre-roll changes. |
| **P1: Dense Automation Coalescing & Priority** | **FIXED & VERIFIED** (`A01–A10`). Same-`(sampleOffset, paramId)` coalescing, discrete-event priority, and deterministic final-value latching handle bursts up to `4,096` events/block with `0` RT allocations. |
| **VST3 Wrapper & SDK Integration (`v0.2.5`)** | **COMPLETED & VERIFIED ON LINUX**. Upgraded controller to `EditControllerEx1` + `IUnitInfo` (16-preset `ProgramList`), implemented `IProcessContextRequirements`, hardened `IBStream` partial-transfer I/O and transactional `setState()`, fixed `SMTG_ENABLE_VSTGUI_SUPPORT OFF` and `public_sdk_SOURCE_DIR` entrypoint exports. |
| **First Real `MORSE.vst3` Binary (Linux `x86_64`)** | **BUILT & VALIDATED**. `MORSE.so` (`2.55 MiB`, 4 std C/C++ libs only, zero GUI deps), **`47/47` official Steinberg `validator` PASS**, **`[Layer E PASS]`** real loaded binary harness, packaged zip + SHA-256 verified. |
| **Parity, RT Safety & Performance** | **PRESERVED**. `26/26` Vitest, `69/69` Layer A/B `BIT_EXACT`, `73/73` `morse_plugin_host_tests`, `11/11` RT alloc scenarios = `0` allocs, `18/18` concurrency, `9/9` buffer safety, `0.34%` median CPU (1 inst full sync+auto, `48 kHz / 128`), `~22.46 KB/instance`. |

---

## 2. Explicit Limitations & Pending External Verification

In keeping with strict engineering honesty, **v`0.2.5 experimental`** has the following known boundaries:

1. **Windows `x64` Binary Not Built Locally**:
   - Windows `x64` requires `clang-cl` (`-G "Visual Studio 17 2022" -A x64 -T ClangCL`) because `gea_runtime.h` uses Clang/GCC builtins unsupported by raw `cl.exe`.
   - The CMake guards and GitHub Actions release job (`WINDOWS X64 RELEASE` in `.github/workflows/plugin.yml`) are complete, but **have not been executed locally** (headless Linux container).
2. **DAW Auditory Verification Pending Manual User Execution**:
   - No desktop DAW (REAPER) was run in this environment. Manual auditory verification should follow [`docs/M2_5_REAPER_TEST_GUIDE.md`](M2_5_REAPER_TEST_GUIDE.md) (`TESTE 1`–`TESTE 15`).
3. **Full GeaStack-Linked Sanitizers Configured in CI Only**:
   - Pure-C++ `plugin/common/` passed ASan+UBSan+LSan (`0` errors/leaks) and TSan (`0` races across `30,000` concurrent iterations) locally. Full multi-TU GeaStack sanitizer builds are wired in `.github/workflows/sanitizers.yml` for CI execution.
4. **Generic DAW Editor Only**:
   - M2.5 intentionally ships without a custom graphical editor; DAWs render MORSE's 19 parameters and 16 factory presets through their native generic UI.

---

## 3. Documentation Index (M2.5)

- [`docs/M2_5_BASELINE.md`](M2_5_BASELINE.md) — Pre-M2.5 audit baseline and issue inventory
- [`docs/M2_5_STATE_CORRECTNESS.md`](M2_5_STATE_CORRECTNESS.md) — P0-1 & P0-2 wait-free state mirror and atomic snapshot architecture
- [`docs/M2_5_HOST_SYNC.md`](M2_5_HOST_SYNC.md) — P0-3 sub-block Host Sync mathematical model and verification
- [`docs/M2_5_AUTOMATION.md`](M2_5_AUTOMATION.md) — P1 dense automation coalescing, priority, and latching
- [`docs/M2_5_REALTIME.md`](M2_5_REALTIME.md) — Real-time allocation proofs, concurrency, buffer safety, and sanitizers
- [`docs/M2_5_VST3_BUILD.md`](M2_5_VST3_BUILD.md) — Steinberg VST3 SDK build, CMake fixes, Linux bundle, and Windows `clang-cl` CI
- [`docs/M2_5_VALIDATION.md`](M2_5_VALIDATION.md) — Consolidated pass/fail matrix and honest local scope boundaries
- [`docs/M2_5_BENCHMARKS.md`](M2_5_BENCHMARKS.md) — 5-round performance and memory scaling measurements
- [`docs/M2_5_REAPER_TEST_GUIDE.md`](M2_5_REAPER_TEST_GUIDE.md) — PT-BR manual musical verification guide (15 tests) for REAPER

---

## 4. Next Milestone Outlook (M3)

With a Steinberg-validated `MORSE.vst3` binary running the canonical GeaStack-compiled TypeScript DSP, the natural next milestones are:
- Execute `.github/workflows/plugin.yml` and `.github/workflows/sanitizers.yml` on GitHub Actions to produce signed/checksummed Linux `x86_64` and Windows `x64` artifacts.
- Complete the 15 manual REAPER musical tests in [`docs/M2_5_REAPER_TEST_GUIDE.md`](M2_5_REAPER_TEST_GUIDE.md).
- Plan **M3**: custom interactive plugin GUI (step grid, ties, envelope oscilloscope, A/B banks) and macOS Universal (`arm64`/`x86_64`) support.
