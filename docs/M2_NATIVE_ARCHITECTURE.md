# M2 Native Architecture — Opaque Handles, C ABI v2 & Plugin Core

## 1. Architectural Layers
```
Canonical TypeScript DSP (src/dsp/*.ts)
        │  [geatsc 1.0.101 — no --dynamic-fallback]
        ▼
Generated C++20 Units (native/generated/, 10 units, 9,036 LOC, Apache-2.0 gea_runtime.h)
        │  [morse_generated_binding.hpp — auto-extracted symbols]
        ▼
MORSE C ABI v2 (native/adapter/morse_c_api.h + .cpp) — Opaque MorseInstance* handles
        │
        ▼
Host-Agnostic Plugin Engine (plugin/common/MorsePluginEngine.h + .cpp)
  ├── MorseParameterIds.h / MorseParameterDefinitions.h (19 stable IDs 100..118)
  ├── MorseFactoryPresets.h (auto-generated from src/presets/factoryPresets.ts)
  ├── MorseHostSync.h (PPQ, alternating swing, odd lengths, chains, continuity)
  ├── MorseAutomation.h (256-event zero-alloc sample-accurate sub-block splitting)
  ├── MorsePluginState.h (versioned MRSE binary + CRC-32 + Web JSON round-trip)
  └── MorseAtomicSnapshot.h (wait-free TripleBuffer control & telemetry mailboxes)
        │
        ▼
Format Wrapper (plugin/vst3/: MorseProcessor, MorseController, MorseFactory)
```

## 2. Elimination of Fixed Instance Pools (C ABI v2)
- Removed `gSlots[16]` and `MAX_INSTANCES = 16` from `tools/geastack/morse_native_entry.ts`.
- `morse_ts_create_slot(sr, maxBlockFrames)` now returns a `NativeInstanceSlot` directly; every C++ entry takes that slot handle explicitly.
- Updated `tools/geastack/generate.mjs` to auto-extract `MORSE_GEA_SLOT_TYPE` (`gea_class_decl_f178_209`) into `native/adapter/morse_generated_binding.hpp`.
- `struct MorseDspHandle` owns a `gea::Ref<MORSE_GEA_SLOT_TYPE> slot_ref` allocated/destroyed on the host thread via `new`/`delete`.
- `morse_abi_version()` returns `2`; `morse_max_instances()` returns `0` (unbounded); `morse_get_latency_samples()` returns `0`.

## 3. Audio-Safety Hardening in `morse_c_api.cpp`
- **Mono Input Parity**: When `in_l != nullptr && in_r == nullptr`, `morse_process_block` duplicates `in_l` into the right internal input buffer, matching canonical `MorseProcessor.ts` across all 4 stereo modes (`linked`, `offset`, `inverse`, `independent`).
- **Denormal Protection**: RAII `ScopedDenormalGuard` enables x86_64 SSE `FTZ` (bit 15) and `DAZ` (bit 6) in MXCSR for the duration of `morse_process_block` and `morse_process_internal_buffers`, restoring the host MXCSR word on exit.
- **Arbitrary Block Chunking**: Blocks larger than `max_block_frames` are chunked transparently without breaking clock/envelope continuity; `frames <= 0` or null `handle`/`in_l`/`out_l` return safely.
- **Zero-Alloc Host Sync Hook**: Added `morse_set_musical_position()` delegating through `morseSetMusicalPosition()` -> `sequencerSetMusicalPosition()` -> `clockSetMusicalPosition()`.
- **DipCache Warm-up**: `morse_create_with_block_size()` invokes `reset` on the newly created slot on the setup thread so `gea_runtime.h` sets `cycleBuffered` prior to RT handoff.

## 4. Compact Allocation Runtime Discovery
Enabling `-DGEA_RUNTIME_COMPACT_ALLOCATION=1` **without** `-DGEA_RUNTIME_SINGLE_THREADED=1` preserves `thread_local` `DipCache`/`CycleState` (full multi-thread safety!) while eliminating non-reclaimable per-thread `AllocationPool` chunks:
- Init live heap: `3,826,615 B -> 17,335 B` (**221× reduction**)
- 1-instance live heap: `4,866,146 B -> 39,826 B` (**122× reduction**)
- Retained after destroy: `6,035,453 B -> 30,717 B` (**196× reduction**)
- 100 create/destroy cycles net growth: **`0 B`** (`32,315 -> 32,315 B`).
- Recommended default for all plugin builds (`MORSE_RUNTIME_COMPACT=ON` in `plugin/CMakeLists.txt`).
