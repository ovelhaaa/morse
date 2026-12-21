# M2.5 — Consolidated Validation Matrix

This document summarizes every automated check executed during **M2.5 (v`0.2.5 experimental`)** and explicitly separates **empirically verified results** from checks that remain **unverified locally** (requiring CI runners or manual desktop DAW testing).

---

## 1. Verified Local Validation Matrix (Linux `x86_64`, `release-compact`)

| Layer / Suite | Command / Binary | Result | Key Metrics |
|---|---|---|---|
| Web TS DSP & Presets | `npm test` (Vitest) | **PASS** | `26/26` tests passed |
| Preset Sync Integrity | `npm run m2:presets:check` | **PASS** | `16` factory presets, `sha256:a112c92db52a` |
| Parity Layer A (TS vs C++ Core) | `run-parity.ts --suite full` | **PASS** | `69/69 BIT_EXACT`, `4,480,926` frames, 10-min drift `0.000e+0` |
| Parity Layer B (TS vs C ABI v2) | `run-parity.ts --suite full` | **PASS** | `69/69 BIT_EXACT` |
| Plugin Host Core (`V01–V25`) | `morse_plugin_host_tests` | **PASS** | `25/25` PASS (Layer C `16/16 BIT_EXACT`, Layer D `5/5 BIT_EXACT`, `V25` `0` RT allocs) |
| M2.5 P0-1 State Correctness (`S01–S12`) | `morse_plugin_host_tests` | **PASS** | `12/12` PASS (`depthAfter=0.123`, `restored=0.123`, `internalBpm=117.5` preserved under `hostTempo=163.25`, `0`-frame flush `0` allocs, `0` bit mismatches) |
| M2.5 P0-2 Preset/Snapshot Consistency (`P01–P10`) | `morse_plugin_host_tests` | **PASS** | `10/10` PASS (`P01 maxAbsDiff=0.000000`, `16/16` presets `0` bit mismatches) |
| M2.5 P0-3 Host Sync Precision (`H01–H16`) | `morse_plugin_host_tests` | **PASS** | `16/16` PASS (`maxAudioDiff=0`, `0` bit mismatches on all 16 cases; `H01` exact `step=0, phase=0.0426666667`; `H09` `0` non-timing resyncs) |
| M2.5 P1 Dense Automation (`A01–A10`) | `morse_plugin_host_tests` | **PASS** | `10/10` PASS (`255`, `256`, `257`, `512`, `1024`, `4096` events/block; all 18 non-preset params exact; discrete priority preserved; `0` RT allocs) |
| **Total `morse_plugin_host_tests`** | `morse_plugin_host_tests` | **PASS** | **`73/73` PASS** |
| Real Linux `MORSE.vst3` Build | CMake `3.29.6` + `g++ 12.2.0` + SDK `v3.7.12_build_20` | **PASS** | `MORSE.so` (`2,671,016` B), `moduleinfo.json` (`1,015` B), `ldd` 4 std libs only, exports `GetPluginFactory`/`ModuleEntry`/`ModuleExit` |
| Official Steinberg `validator` | `validator MORSE.vst3` | **PASS** | **`47 tests passed, 0 tests failed`** (`native/build/m25-local-validation/vst3_validator.log`) |
| Layer E Loaded VST3 Binary Harness | `morse_vst3_layer_e_test MORSE.vst3` | **PASS** | **`[Layer E PASS]`** — metadata, FUIDs, `IUnitInfo` (16 presets), `IProcessContextRequirements`, `BIT_EXACT` (`maxDiff=0`), 17-byte partial `IBStream`, P0-1 persistence, 0-frame flush, corrupt-stream guard |
| Allocation Negative Fixture | `morse_alloc_negative_fixture` | **PASS** | `3/3` PASS (proves linker-wrap instrumentation catches intentional RT `malloc`/`new`/`free`) |
| RT Allocation Trace | `run-alloc-trace.mjs` | **PASS** | `11/11` RT phases `0` allocs / `0` deallocs |
| Concurrency & Multi-Instance (`C01–C18`) | `morse_native_concurrency_test` | **PASS** | `18/18` PASS (`0` bit mismatches, `0` RT allocs, up to 64 instances × 8 threads) |
| Buffer Safety Matrix (`BS01–BS09`) | `morse_native_buffer_safety_test` | **PASS** | `9/9` PASS (`120` sample-rate × block-size combinations, mono, in-place, chunking, denormals) |
| Memory Footprint & Lifecycle | `morse_native_memory_profile` | **PASS** | `~22.46 KB/instance`, `64` live instances = `1.46 MB`, `32.3 KB` after `100` create/destroy cycles (zero leaks) |
| Pure-C++ ASan + UBSan + LSan | `PluginCommonSanitizerTest` (`g++ -fsanitize=address,undefined`) | **PASS** | `0` errors, `0` leaks |
| Pure-C++ TSan | `PluginCommonSanitizerTest` (`g++ -fsanitize=thread`) | **PASS** | `0` data races across `30,000` concurrent bidirectional `TripleBuffer` iterations |

---

## 2. Explicit Scope Boundaries — Unverified Locally

The following items are **NOT** executed in this headless Linux `x86_64` container and must not be reported as locally verified:

| Verification Item | Status | Where Executed / How to Verify |
|---|---|---|
| Windows `x64` `MORSE.vst3` (`clang-cl`) build, `dumpbin`, `validator.exe`, Layer E | **UNVERIFIED LOCALLY** (configured in CI) | `.github/workflows/plugin.yml` (`WINDOWS X64 RELEASE` job on `windows-latest`) |
| Full GeaStack-linked ASan / UBSan / TSan / LSan across all generated DSP TUs | **UNVERIFIED LOCALLY** (configured in CI) | `.github/workflows/sanitizers.yml` (`push` / `pull_request`) |
| Real Desktop DAW Auditory Validation (REAPER on Windows `x64` / Linux `x86_64`) | **UNVERIFIED LOCALLY** (manual user testing required) | Follow [`docs/M2_5_REAPER_TEST_GUIDE.md`](M2_5_REAPER_TEST_GUIDE.md) (`TESTE 1`–`TESTE 15`) |
| macOS Universal (`arm64` + `x86_64`) VST3 / AU build | **OUT OF SCOPE FOR M2.5** | Planned for a future milestone |
| Custom Plugin GUI | **OUT OF SCOPE FOR M2.5** | M2.5 intentionally uses the generic DAW parameter editor |

---

## 3. Regression Proof Summary for M2.5 Audit Fixes

- **P0-1 (Host Automation → State Persistence & Host Sync BPM Separation)**: Verified at both host-engine level (`S01–S12`) and real loaded `MORSE.vst3` binary level (Layer E) — automated values survive `getState()` / `setState()` round-trips without overwriting user `internalBpm` during `Host Sync`, and zero-frame parameter flushes remain strictly zero-allocation.
- **P0-2 (Atomic Preset/Param Snapshot Coherence)**: Verified (`P01–P10`) — complete snapshots eliminate partial-state race windows between UI preset selection and individual parameter edits; all 16 factory presets remain `BIT_EXACT` against canonical TypeScript.
- **P0-3 (Sample-Accurate Sub-Block Host Sync)**: Verified (`H01–H16`) — per-segment `HostSyncTracker::evaluate()` with cumulative `cursor` PPQ integration yields `maxAudioDiff=0` (`0` bit mismatches) across mid-block division, steps, swing, chain, tempo, seek, loop, and negative pre-roll transitions.
- **P1 (Dense Automation Overflow & Discrete Priority)**: Verified (`A01–A10`) — bursts up to `4,096` events/block coalesce deterministically, preserve critical discrete transitions (`Bypass`, `Sync`, `Division`, `Steps`, `Swing`, `Pattern`, `Chain`, `Quantize`, `FactoryPreset`), latch final values for all parameters, and allocate `0` bytes on the audio thread.
