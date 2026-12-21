# M2.5 Real-Time Safety, Memory Profile, Concurrency & Sanitizers

## 1. Real-Time Execution Contract

Every hot-path entry point (`MorseProcessor::process`, `MorsePluginEngine::process`, `MorsePluginEngine::processParameterFlush`, `morse_process_block`) enforces:

- **Zero heap allocations / deallocations** (`malloc`, `calloc`, `realloc`, `free`, `new`, `delete`).
- **Zero mutexes, condition variables, or blocking OS calls** — all cross-thread transfers use wait-free SPSC `TripleBuffer<T>` mailboxes (`controlMailbox_`, `persistentMirrorMailbox_`, `telemetryMailbox_`).
- **Compact Multithreaded Runtime**: Built with `-DGEA_RUNTIME_COMPACT_ALLOCATION=1` while strictly **excluding** `GEA_RUNTIME_SINGLE_THREADED` so per-thread TLS (`DipCache` / `CycleState`) remains isolated across multi-threaded DAW audio pools.
- **VST3 Flush RT Fix**: M2's flush path previously invoked non-RT `setParameterNormalizedFromUi()` inside `MorseProcessor::process()`. M2.5 replaces it with wait-free `engine_.processParameterFlush(&automationQueue_)`.

## 2. Empirical RT Allocation & Memory Verification (`release-compact`)

| Audit | Scope | Result | Measured Output |
| :--- | :--- | :---: | :--- |
| **Negative Fixture** (`morse_alloc_negative_fixture`) | Verifies `--wrap=malloc/calloc/realloc/free` catches intentional allocations | **PASS (3/3)** | Linker wrap hook active & verified |
| **Native RT Alloc Trace** (`run-alloc-trace.mjs`) | 11 RT scenarios (cold, warm, automation, chains, shapes, stereo, reset, telemetry, 5,000-block long run, cross-thread) | **PASS (11/11)** | **`0` allocs, `0` deallocs, `0` bytes** across all 11 RT scenarios |
| **Plugin Engine RT Audit** (`V25`, `S12`, `A01–A10`) | 400 interleaved blocks across 4 instances (sync+auto+UI+seek+loop+preroll) + zero-frame flush + 4,096-event dense overflow | **PASS** | **`0` allocs, `0` deallocs** |
| **Memory Profile** (`morse_native_memory_profile`) | 1 -> 64 instances + destroy + recreate + 100 create/destroy cycles | **PASS** | **`~22.46 KB` live/instance** (`1.46 MB` live at 64 instances, `32.3 KB` after 100 create/destroy cycles — zero leaks) |

## 3. Concurrency & Buffer Safety Verification (`release-compact`)

- **Concurrency Suite (`morse_native_concurrency_test`)**: **`18/18 PASS`** (`C01–C18`), including parallel multi-thread DSP execution, ephemeral worker TLS teardown before `morse_destroy()`, 20 lifecycle waves x 4 instances (80 total), and simultaneous step edits — `0` bit mismatches, `0` non-finite samples, `0` RT allocs.
- **Buffer Safety Suite (`morse_native_buffer_safety_test`)**: **`9/9 PASS`** (`BS01–BS09`), covering NaN/+Inf/-Inf sanitization, FTZ/DAZ subnormal protection, 120 sample-rate x block-size combinations (`22.05–192 kHz` x `0, 1..8192` frames), in-place processing, and `0`-sample algorithmic latency.

## 4. Sanitizer Status (Honest Scope Breakdown)

| Sanitizer Suite | Executed Locally in M2.5? | Status | Notes |
| :--- | :---: | :---: | :--- |
| **Pure-C++ `PluginCommonSanitizerTest` (ASan + UBSan + LSan)** | **Yes** | **PASS** | Covers parameters, `parsePlainValue`, Host Sync, 4,096-event automation, MRSE state/JSON fuzzing, and bidirectional `TripleBuffer` mailboxes (`0` errors, `0` leaks). |
| **Pure-C++ `PluginCommonSanitizerTest` (TSan)** | **Yes** | **PASS** | 30,000 concurrent producer/consumer iterations across `TripleBuffer<MorseControlSnapshot>`, `TripleBuffer<MorsePersistentAudioMirror>`, and `AtomicTelemetryMailbox` (`0` data races). |
| **Full GeaStack DSP + Plugin ASan/UBSan/LSan/TSan** | **Not executed locally** (configured in `.github/workflows/sanitizers.yml` for PR + push + manual dispatch) | **CI-CONFIGURED (UNVERIFIED LOCALLY)** | Local container skips full GeaStack sanitizer rebuilds due to 2-vCPU compile time; dedicated CI jobs run `geastack-asan-ubsan`, `geastack-lsan`, and `geastack-tsan` independently. |
