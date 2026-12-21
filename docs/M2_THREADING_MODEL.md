# M2 Threading Model — `gea_runtime.h` Audit & Plugin Concurrency Contract

## 1. Empirical Audit of `native/generated/gea_runtime.h`
Direct source inspection of `@geastack/compiler@1.0.101`'s generated runtime (`native/generated/gea_runtime.h`) established three critical concurrency properties:

1. **`RefCounts` is Non-Atomic** (`gea_runtime.h:3627–3630`):
   - `struct RefCounts { uint32_t strong; uint32_t weak; ... };` uses plain non-atomic `uint32_t` increments/decrements.
   - **Implication**: Two threads MUST NEVER hold, copy, mutate, or process the same `MorseInstance*` concurrently.
2. **Thread-Local Runtime Pools & Cycle State** (`gea_runtime.h:3180, 3954, 4016`):
   - `AllocationPool`, `DipCache`, and `CycleState` are declared `thread_local` whenever `GEA_RUNTIME_SINGLE_THREADED` is NOT defined.
   - **Implication**: `GEA_RUNTIME_SINGLE_THREADED=1` is **strictly forbidden** in multi-instance plugins (benchmark-only). Without `SINGLE_THREADED`, disjoint `MorseInstance*` objects have zero shared mutable DSP state and process safely on independent audio threads simultaneously.
3. **`DipCache` Warm-up Before RT Handoff**:
   - Invoking `reset` inside `morse_create_with_block_size()` warms the slot's cycle state on the setup thread, preventing lazy `CycleState` allocation during the first audio callback.

## 2. Thread Roles & Ownership Rules
| Thread | Allowed Operations | Forbidden Operations |
|---|---|---|
| **Host / Setup Thread** | `morse_runtime_init()` (`std::call_once`), `prepare()`, `release()`, `getStateBinary()`, `setStateBinary()` | Calling `process()` concurrently with audio thread on the same instance |
| **UI / Controller Thread** | `setParameter*FromUi()`, `setStepFromUi()`, `loadFactoryPreset()`, `readTelemetry()` | Direct calls to `MorseInstance*` / `morse_c_api.h` |
| **Real-Time Audio Thread** | `MorsePluginEngine::process()` -> consumes wait-free `TripleBuffer`, evaluates Host Sync, splits automation, calls `morse_process_block()`, publishes `AtomicTelemetryMailbox` | Any `malloc`/`free`, mutex locks, I/O, or touching another instance's non-owned state |

## 3. Lock-Free Cross-Thread Communication (`MorseAtomicSnapshot.h`)
- **UI -> Audio (`TripleBuffer<MorseControlSnapshot>`)**: Wait-free 3-slot atomic mailbox using `memory_order_acq_rel` swap. Producer writes private back slot and publishes; audio thread swaps private read slot in O(1) with zero locks and zero allocations.
- **Audio -> UI (`AtomicTelemetryMailbox`)**: Upgraded during M2 from a seqlock (which triggered a GCC `-Wtsan` `atomic_thread_fence` warning) to a strictly C++20 data-race-free `TripleBuffer<MorsePluginTelemetry>`.
- **Verified Clean**: Passed 50,000-iteration concurrent producer/consumer stress test under both **ASan+UBSan** and **TSan** (`PluginCommonSanitizerTest.cpp`) with zero warnings and zero data races.
