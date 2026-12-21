# M2 Sanitizers — ASan, UBSan, LSan & TSan Status

## 1. Architecture & Linker Compatibility
Sanitizer runtimes intercept `malloc`/`free` themselves, which conflicts with `-Wl,--wrap=malloc`. In M2:
- `tools/geastack/build.mjs` and `plugin/CMakeLists.txt` automatically omit `-Wl,--wrap=*` and define `-DMORSE_ALLOC_NO_WRAP=1` whenever `--config asan|tsan|lsan` or `MORSE_ENABLE_SANITIZERS`/`MORSE_ENABLE_TSAN` is active.
- ASan+UBSan, LSan, and TSan are kept in **separate build directories and separate CI jobs** (TSan cannot be combined with ASan).

## 2. Empirical Execution Matrix (Strict Honesty)
| Scope | ASan + UBSan | TSan | LSan | Status & Evidence |
|---|---|---|---|---|
| **Pure-C++ Plugin Common** (`MorseParameterDefinitions`, `MorseHostSync`, `MorseAutomation`, `MorsePluginState`, `MorseAtomicSnapshot`, `MorseFactoryPresets`, 50k-iter concurrent `TripleBuffer` + `AtomicTelemetryMailbox`) | **PASS** (0 errors, 0 warnings) | **PASS** (0 races, 0 warnings) | Covered by ASan `detect_leaks` | Executed locally via `plugin/tests/PluginCommonSanitizerTest.cpp` (GCC 12.2 `-O1 -g1`). Caught & fixed a real `-Wtsan` `atomic_thread_fence` warning by upgrading `AtomicTelemetryMailbox` from seqlock to wait-free `TripleBuffer`. |
| **Full GeaStack-Linked Binaries** (`morse_native_concurrency_test`, `morse_native_buffer_safety_test`, `morse_plugin_host_tests`, `morse_native_memory_profile`) | **UNVERIFIED (local)** | **UNVERIFIED (local)** | **UNVERIFIED (local)** | Buildability probed locally on 2-vCPU / 4 GiB container: `asan` PCH compiled cleanly (`15.33s`) and 2/11 generated TUs compiled without OOM (`126s` + `113s`), projecting ~20 min per full 11-TU sanitizer build — exceeds local container time budget. |

## 3. Reproducible CI Sanitizer Pipeline
`.github/workflows/sanitizers.yml` runs on standard 16 GiB GitHub-hosted Linux runners with 4 dedicated jobs:
1. `plugin-common-sanitizers`: Fast ASan+UBSan and TSan on pure-C++ plugin common modules.
2. `geastack-asan-ubsan`: Full 11-TU ASan+UBSan (`ASAN_OPTIONS=detect_leaks=1:halt_on_error=1`, `UBSAN_OPTIONS=print_stacktrace=1:halt_on_error=1`) running buffer safety, concurrency `C01–C18`, and plugin host tests `V01–V25`.
3. `geastack-lsan`: Dedicated LeakSanitizer pass on `morse_native_memory_profile` (1..64 instances + 100 cycles) and `morse_plugin_host_tests`.
4. `geastack-tsan`: Dedicated ThreadSanitizer pass (`TSAN_OPTIONS=halt_on_error=1:second_deadlock_stack=1`) on `morse_native_concurrency_test` (`C01–C18`) and `morse_plugin_host_tests` (`V25` 4-thread concurrent pass).
