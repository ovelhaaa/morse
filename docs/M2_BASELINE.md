# M2 Baseline — Pre-M2 Audit and Constraints

## 1. Environment & Toolchain Snapshot
| Property | Verified Local Value |
|---|---|
| Host OS / Kernel | Linux `x86_64` (`4.19.0-gvisor`) |
| CPU / Memory | 2 vCPUs, 4,096 MiB RAM, 0 swap |
| Node.js / npm | `v22.24.0` / `npm 10.9.9` |
| C++ Compiler | `g++ (Debian 12.2.0-14+deb12u1) 12.2.0` (`-std=c++20 -fno-fast-math`) |
| GeaStack Compiler | `@geastack/compiler@1.0.101` (Apache-2.0, zero `--dynamic-fallback`) |
| CMake / Clang / Git | Not installed in local container (delegated to CI workflows) |
| Reference Commit Audited | `b3517bc55960fa809a4f1be87ae3c17fb924a6f0` (M1.5 baseline) |
| M2 DSP Source SHA-256 | `03091cd2ba466c1ccecd8d69fcbda4f7148b31450eb775982122be8e331b614f` |

## 2. Pre-M2 Gaps Identified & Remediated
1. **Lockfile & Clean Install (`M2.0.1`)**: `package-lock.json` previously lacked cross-platform optional dependency metadata and coexisted with `bun.lock`. Regenerated clean npm lockfile (154 packages) and removed `bun.lock`; verified clean `npm ci` in isolated `/tmp/morse-ci-test` (`68 packages in 11s`).
2. **Global Report Contamination (`M2.0.2`)**: M1/M1.5 wrote global JSON files under `tools/parity/reports/`, risking mixing stale runs. M2 introduces strict run-scoped directories `tools/parity/reports/runs/<runId>/manifest.json` keyed by `dspSourceHash`, `buildConfig`, `geatscVersion`, and compiler.
3. **Silent RT Allocation Failures (`M2.0.3`)**: Allocation trace previously reported counts without hard failure gates or a negative self-test. M2 adds `--fail-on-rt-allocation`, `--fail-on-rt-deallocation`, `--fail-on-trace-overflow`, and `morse_alloc_negative_fixture` (3/3 PASS).
4. **Bank Editing vs Playback Coupling (`M2.0.4`)**: Clicking Bank A/B during chain playback previously could perturb playback selection. M2 separates `editingBank` from `playingBank`, `pendingBank`, and `chainPosition`.
5. **Global 16-Instance Pool (`M2.1`)**: M1/M1.5 used `gSlots[16]` (`morse_native_entry.ts`) and `g_handle_pool[16]` (`morse_c_api.cpp`). M2 eliminates both in favor of unlimited opaque `MorseInstance*` heap handles (`morse_max_instances() == 0`).
6. **Mono Input Semantics (`M2.1`)**: Fixed `morse_process_block` when `in_l != nullptr && in_r == nullptr` to duplicate `in_l` into right input matching canonical `MorseProcessor.ts`.

## 3. Architectural Non-Negotiables Preserved
- Canonical TypeScript DSP (`src/dsp/`) remains the single source of truth.
- Generated C++20 files (`native/generated/`) are never edited manually.
- The manual C++ benchmark reference (`morse_manual_ref.hpp`) is never used as the plugin audio engine.
- `-ffast-math` and `--dynamic-fallback` are strictly forbidden.
- All historical M1 and M1.5 documentation and archived reports remain untouched.
