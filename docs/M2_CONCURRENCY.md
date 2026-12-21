# M2 Concurrency Validation (`C01–C18`)

## 1. Suite Design (`native/tests/morse_native_concurrency_test.cpp`)
Validates multi-instance isolation, parallel thread scaling, cross-thread handoff, lifecycle churn, and RT allocation freedom across **18 targeted scenarios (`C01–C18`)**:
- `C01–C03`: Concurrent `morse_runtime_init()` race (`std::call_once`), 2-instance & 8-instance isolation with distinct presets/tempos/stereo modes.
- `C04–C06`: Multi-thread scaling up to **64 simultaneous opaque instances across 8 worker threads** (proving elimination of the old 16-instance ceiling and zero cross-instance contamination).
- `C07–C09`: Bit-exact determinism comparing parallel 8-thread execution against single-threaded sequential reference for identical inputs.
- `C10–C12`: Cross-thread handoff (created on setup thread, processed on audio thread, destroyed on teardown thread), staggered create/destroy while sibling threads process continuously.
- `C13–C15`: High-churn lifecycle stress (`100` rapid create/process/destroy cycles across threads), heterogeneous sample rates (`44.1k`, `48k`, `88.2k`, `96k`, `192k`) and mixed block sizes simultaneously.
- `C16–C18`: Concurrent parameter & pattern edits on disjoint instances, mixed stereo/mono instances in parallel, and `--wrap=malloc` RT allocation monitoring during steady-state multi-instance processing.

## 2. Empirical Results
| Build Configuration | Passed | Bit Mismatches | Non-Finite Samples | RT Allocs | RT Deallocs | Artifact |
|---|---:|---:|---:|---:|---:|---|
| `release` (default pool, GCC 12.2 `-O3`) | **18/18 PASS** | `0` | `0` | `0` | `0` | `runs/m2-local-validation/concurrency-release.json` |
| `release-compact` (`GEA_RUNTIME_COMPACT_ALLOCATION=1`) | **18/18 PASS** | `0` | `0` | `0` | `0` | `runs/m2-local-validation-compact/concurrency-compact.json` |

## 3. Concurrency Boundaries
- **Verified Safe**: Disjoint `MorseInstance*` handles processed concurrently across independent threads (`GEA_RUNTIME_SINGLE_THREADED` MUST remain undefined).
- **Forbidden by Contract**: Concurrent mutation or processing of the *same* `MorseInstance*` from two threads simultaneously (because `gea_runtime.h` `RefCounts` are non-atomic). Enforced in `MorsePluginEngine` via wait-free `TripleBuffer` mailboxes.
- **TSan Note**: Pure-C++ plugin concurrency (`TripleBuffer` + `AtomicTelemetryMailbox`) passed TSan locally with 0 races; full GeaStack-linked TSan execution is configured in `.github/workflows/sanitizers.yml` and classified `UNVERIFIED` locally (see `docs/M2_SANITIZERS.md`).
