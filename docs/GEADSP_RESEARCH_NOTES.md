# GeaDSP Research Notes — Lessons from Compiling MORSE DSP with GeaStack 1.0.101

This document distills concrete compiler, runtime, and authoring insights gathered during MORSE M1 to guide future research into TypeScript-to-native real-time audio DSP compilation (either upstream improvements to GeaStack or a specialized DSP compiler profile).

## 1. What GeaStack 1.0.101 Already Gets Right
1. **100% Static Native Lowering on Idiomatic Strict TypeScript**: Without changing MORSE's DSP algorithms or enabling `--dynamic-fallback`, `geatsc` certified **6,362 / 6,362** carriers as native (`0` boxed, `0` refusals).
2. **Exact IEEE-754 Semantics**: Every single one of the **69 parity scenarios** (`3,241,732` Float32 samples) and the **28.8M-sample 10-minute clock drift audit** achieved **`0.00e+0` error (`BIT_EXACT`)**. Proving that TS→C++ numeric equivalence is completely solvable without compromises.
3. **Zero External Runtime Dependencies**: Final binaries link only against standard system `libstdc++`, `libm`, and `libc` — no embedded JS VM.

## 2. The Five Architectural Bottlenecks Blocking Real-Time Audio & Embedded Use

### Bottleneck 1 — Dynamic Method Dispatch (`nativeClassMethodValue`) in Inner Loops
- **Observed in `morse_native_entry.src_dsp_MorseProcessor.cpp` (lines 702–784)**: Even in a closed-world program with no subclasses and no monkey-patching, calling `this.depthSmoother.next()` emits a runtime method-override lookup (`gea::nativeClassMethodValue`) + `gea::CallableObject` construction + indirect thunk call **on every single audio sample** (7 times/sample).
- **Impact**: Explains the bulk of the **25×–30× slowdown** (`600 ns/frame` vs `20 ns/frame` manual C++) and prevents `-O2`/`-O3` inlining or SIMD auto-vectorization.
- **Compiler Fix Needed**: Devirtualization / sealed-class direct calls when no class extends or mutates the prototype (`final` class lowering to direct non-virtual C++ member functions or free functions with inline visibility).

### Bottleneck 2 — Reference-Counted `gea::Ref<T>` & Cycle Collector on Non-Escaping Sub-Objects
- **Observed**: Owned DSP sub-objects (`Clock`, `Sequencer`, `StereoEngine`, 5 × `GainSmoother`) are heap-allocated behind `gea::Ref<T>` and wrapped in `gea::Optional<gea::Ref<T>>`. Every per-sample method call copies and releases a `gea::Ref<T>`, triggering `Ref::release()` → `bufferCycleCandidate()` → lazy **`196,608 B` `CycleState` allocation** on the audio thread!
- **Compiler Fix Needed**:
  1. **Value-embedded / non-nullable member fields** when initialized unconditionally in the constructor (eliminating both `gea::Optional` nullish checks and `gea::Ref` heap indirection).
  2. **Compile-time `--no-cycle-collector` / arena-or-stack DSP profile** for acyclic DSP object graphs (MORSE's DSP graph is a strict DAG with zero cycles!).

### Bottleneck 3 — Monolithic 56,492-Line `gea_runtime.h` (2.75 MiB)
- **Observed**: Even though MORSE DSP uses zero regexes, zero coroutines, zero threads, zero `eval`, and zero DOM/JSON APIs, `gea_runtime.h` pulls in 56,492 lines including `<regex>`, `<coroutine>`, `<thread>`, `<mutex>`, `<sys/mman.h>`, `<execinfo.h>`, `110 throw` sites, and `202 malloc/new` sites.
- **Impact**:
  - **2.02 MiB stripped `.text`** for a tremolo whose hand-written C++ equivalent is `< 25 KiB`.
  - **3.91 MiB startup heap** before creating a single DSP instance.
  - **4+ minute compile times** on 2 vCPUs and **OOM under ASan** on 4 GB RAM containers.
- **Compiler Fix Needed**: Modular, pay-for-what-you-use runtime headers (`gea_rt_core.h`, `gea_rt_typedarray.h`, `gea_rt_math.h`) with a `-fno-exceptions -fno-rtti` freestanding DSP runtime option.

### Bottleneck 4 — Lack of Stable External ABI & Zero-Copy Buffer Views
- **Observed**:
  - `geatsc` dead-code-eliminates exported functions unless retained via a top-level guard.
  - Emitted C++ identifiers use AST-position mangling (`gea_global_decl_f178_2539`), requiring an external regex binding generator (`generate.mjs`).
  - `gea::TypedArray<float>` owns a ref-counted `ArrayBuffer` and cannot wrap a host-owned `float*` pointer (like a VST3 `ProcessData::inputs[0].channelBuffers32[ch]` or DMA I2S audio buffer) without copying.
- **Compiler Fix Needed**: First-class `@export("c_name")` / `--export-c-api` attribute and non-owning `Float32View` / `std::span<float>` lowering.

### Bottleneck 5 — `double`-Only Scalar Lowering & `std::string` Enums
- **Observed**: `1,906` `double` occurrences vs `0` `int32_t` across DSP units, plus `235` `std::string` occurrences for union types (`'A' | 'B'`, `'playing' | 'paused' | 'stopped'`, `'1/16'`).
- **Impact**: Disqualifying for float32-only MCUs (ESP32-S3, ESP32-P4, RP2350) and causes unnecessary string comparisons/allocations (e.g., `256 B` on `reset()`).
- **Compiler Fix Needed**: Lower closed string-literal union types to `enum class : uint8_t`, and support explicit `f32`/`i32` DSP scalar types (or `Math.fround`-guided single-precision lowering) for MCU targets.

## 3. Authoring Experiment Hypothesis (Future M1.5 / M2)
If one were to test a **GeaStack-optimized TS authoring style** (without modifying `geatsc` itself), replacing class methods inside the per-sample loop with **module-level pure functions operating on flat `Float64Array`/`Float32Array` state structs** (and using `--translation-units single` so GCC sees one TU) could eliminate most of the 7 per-sample `nativeClassMethodValue` dispatches and `Ref` dips — potentially improving GeaStack's desktop throughput by **5×–10×**. However, it would still NOT solve the 2.02 MiB `.text`, 3.91 MiB startup heap, `gea_runtime.h` exceptions/mutexes, or MCU float64/license blockers without upstream compiler changes.

## 4. Practical Comparison of Future Native DSP Paths for MORSE
| Strategy | Parity Effort | Real-Time Safety | Desktop Speed | MCU Viability | Maintenance |
|---|---|---|---|---|---|
| **GeaStack 1.0.101 (as-is)** | Zero (automatic, `BIT_EXACT`) | Poor (lazy 192 KiB alloc, `mutex`, `throw`) | ~600 ns/fr (30× slower) | `NO-GO` (5 MiB RAM / 2 MiB Flash) | Low (single TS source) |
| **Canonical TS + Hand-Written C++20 Kernel Verified by M1 Parity Harness** | Automated via M1 69-scenario harness (`< 1e-6`) | **Hard-RT (0 allocs, no locks, no exceptions)** | **~20 ns/fr (1,040× RT)** | **Excellent** (~4 KiB RAM, <25 KiB Flash, `float`/`double` selectable) | Medium (2 implementations, gated by CI parity) |
| **Rust (`no_std`) → WASM + VST3 + Embedded** | Automated via M1 parity harness | **Hard-RT** | ~20–25 ns/fr | **Excellent** (Cortex-M, ESP32, RP2350) | Low once Rust becomes single DSP source |
| **Faust DSP → C++ / WASM / VST3 / Embedded** | Automated via M1 parity harness | **Hard-RT** | ~15–25 ns/fr | **Excellent** | Medium (DSL rewrite for complex sequencer/A-B chain state) |
