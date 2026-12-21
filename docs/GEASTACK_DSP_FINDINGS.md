# Real-Time Audio DSP with `@geastack/compiler@1.0.101`: Engineering Findings, Benchmarks & Recommendations

## Executive Summary
We evaluated `@geastack/compiler@1.0.101` (compiled **strictly without `--dynamic-fallback`**, **without modifying generated C++**, and **without `-ffast-math`**) on a production-grade real-time rhythmic audio DSP engine (**MORSE — Rhythmic Tremolo**, ~1,800 LOC canonical TypeScript DSP covering sample-accurate fractional clocking, swing, ratchets, 4 envelope curves, 4 stereo modes, A/B pattern chaining, parameter smoothing, metering, and oscilloscope buffering).

### Headline Achievements
1. **Semantic Fidelity (`69/69 BIT_EXACT`)**: Across **4,480,926 stereo frames (8,961,852 `float32` samples)** spanning 69 test scenarios (all 16 presets, 14 musical divisions, non-integer BPMs, 44.1/48/96 kHz, block sizes `1..1024`, live automation, and `NaN/Inf` sanitization), GeaStack C++20 achieved **`0.00e+0` maxAbsError, `0.00e+0` RMS, and 0 bitwise differences** vs V8/TypeScript, plus **`0.000e+0` drift** over a 10-minute (`28,800,000`-sample) run.
2. **Performance (`16.32×` Speedup to `1.79×` of Hand-Written C++20)**: Starting from an unoptimized baseline that was `24.5×–29.2×` slower than a parity-verified hand-written C++20 reference (`78.26 / 76.69 µs` per 128-frame stereo block at 48 kHz on GCC 12.2 `-O3`), controlled TypeScript DSP structuring brought latency down to **`6.16 µs` (metering ON, `1.93×` vs manual)** and **`4.70 µs` (metering OFF, `1.79×` vs manual, `0.18%` CPU budget, `567×` real-time)**.
3. **Hard Real-Time Memory Safety (`0 allocs / 0 bytes`)**: Eliminating two specific codegen triggers (`nativeClassMethodValue` and `gea::record::makeViewWithOrigin`) reduced audio-thread heap activity from **11 allocations / 590,864 B** down to **`0 allocs / 0 deallocs / 0 B`** across all 11 audited phases (`COLD`, `WARM`, `TRANSITION`, `LONG_RUN`, and `CROSS_THREAD`).
4. **Memory Footprint (`49.7×–133×` Reduction)**: Enabling GeaStack's existing `-DGEA_RUNTIME_SINGLE_THREADED=1 -DGEA_RUNTIME_COMPACT_ALLOCATION=1` macros reduced runtime startup heap from **`3.77 MiB` to `21.8 KiB` (`172.6×` smaller)** and eliminated first-instance slab warmup (`1.58 MiB -> 79.7 KiB`, or `16.3 KiB` at 128-frame block sizing — **`~38.1 KiB` total**).

At the same time, our controlled experiments (E01–E10) and ELF symbol audit isolated **six concrete compiler/runtime friction points** that currently separate GeaStack from effortless, zero-friction native audio plugins (VST3) and microcontrollers (STM32/ESP32/RP2350).

---

## Test Environment
- **Compiler**: `@geastack/compiler@1.0.101`, no `--dynamic-fallback`
- **Host / Toolchain**: Linux x86_64, 2 vCPUs, 4,096 MiB RAM (0 swap), `g++ (Debian 12.2.0-14+deb12u1) 12.2.0`
- **Build Flags**: `-std=c++20 -O3 -DNDEBUG -fno-fast-math`
- **Benchmark Protocol**: 5 independent alternating full runs (`4,000` measured blocks + `500` warmup blocks per scenario), same host and flags, against both the frozen pre-optimization binary and a parity-verified manual C++20 reference (`maxAbsErr = 5.96e-8` over `192,000` frames).

---

## Finding 1: Cross-TU Class Method Calls Emit `nativeClassMethodValue` (2.9× Slowdown + Audio-Thread Heap Allocations)
- **Observation**: In `--translation-units per-file` builds, calling instance methods on closed, statically-typed classes (e.g. `this.smoother.process()`, `this.clock.advance()`) lowered to `gea::nativeClassMethodValue` + `CallableObject::callArgumentFrame`.
- **Measured Impact**:
  - Blocked GCC inlining across methods and caused **lazy heap allocations** (`144 B`, `256 B`, `96 B`, `512 B`) on first invocation during `COLD` and `TRANSITION` audio phases.
  - Extracting hot/control/telemetry class methods into exported **free functions** (`smootherProcess(s)`, `clockAdvanceSample(c)`) immediately reduced `nativeClassMethodValue` to `0`, eliminated all those audio-thread allocations, and sped up the DSP by **`2.86×–2.96×`** (`78.16 -> 27.34 µs` / `76.60 -> 25.91 µs`).
- **Recommendation**: When semantic certification confirms a monomorphic/closed class receiver (`certified: true`, `0` boxed), lower method calls directly to static C++ function calls instead of routing through `nativeClassMethodValue` / `CallableObject`.

---

## Finding 2: Indexing a Constant `Record<UnionString, T>` Triggers a 192 KiB Thread-Local Allocation on Every New Audio Thread
- **Observation**: Indexing a module-level constant lookup table (`CHAIN_SEQUENCES[this.chainMode]`) emitted `gea::record::makeViewWithOrigin<gea_record_type_306, gea_record_type_311>`, which called `gea::detail::AllocationPool<192, 8>::takeFresh`.
- **Measured Impact**:
  - Triggered a **`196,608 B` (192 KiB)** heap allocation mid-stream on block 703 (first cycle boundary) on Thread 0, **and repeated another `196,608 B` allocation on every new worker/audio thread** (`CROSS_THREAD` phases).
  - In isolated microbenchmark `K18` vs `K19`, dynamic string-keyed `Record` lookup cost **`13.81 ns/op`** vs **`1.81 ns/op`** for numeric enum dispatch (**`9.15×` slower** than manual C++20).
  - Replacing the `Record` lookup with scalar fields eliminated the 192 KiB allocation on all threads (`0 B`).
- **Recommendation**: Constant-fold/lower immutable `Record` lookups over closed union keys into static tables or `switch` statements without constructing heap-backed `makeViewWithOrigin` records.

---

## Finding 3: Remaining `1.79×–1.93×` Gap vs Manual C++20 Is Explained by `TypedArray` Bounds Checks & `Number.isFinite`
We compiled 20 isolated DSP microbenchmark kernels (`K01`..`K20`, `--translation-units single`, `-O3 -fno-fast-math`, `20/20 BIT_EXACT`, `0` allocs) comparing GeaStack against minimal manual C++20:

| Kernel | GeaStack (ns/op) | Manual C++20 (ns/op) | Ratio | Category |
|---|---:|---:|---:|---|
| `K12` `Math.exp` / `K13` `Math.pow` | 8.79 / 27.45 | 8.81 / 27.39 | **1.00× / 1.00×** | Scalar transcendental parity |
| `K15` Sample clock accumulator + wrap | 1.63 | 1.64 | **0.99×** | Scalar arithmetic parity |
| `K19` Numeric enum/branch dispatch | 1.81 | 1.99 | **0.91×** | Control flow parity |
| `K08` Biquad IIR filter (DF-II Transposed) | 7.82 | 6.02 | **1.30×** | Stateful DSP |
| `K01` `Float32Array` linear gain | 3.37 | 1.51 | **2.23×** | **TypedArray bounds + no SIMD** |
| `K02` `Float64Array` energy dot product | 3.38 | 1.51 | **2.23×** | **TypedArray bounds + no SIMD** |
| `K09` Circular delay ring buffer | 4.13 | 2.13 | **1.94×** | **TypedArray bounds** |
| `K16` `Number.isFinite` sanitization | **5.60** | **1.51** | **3.70×** | **Heavy `isFinite` lowering** |
| `K18` String-keyed `Record` lookup | **13.81** | **1.51** | **9.15×** | **Dynamic record dispatch** |

- **Key Insight**: Scalar math, branches, and `libm` calls already run at **1.00× native C++ speed**! Nearly the entire remaining `1.79×` gap comes from:
  1. Per-element `TypedArray` bounds checking + `data_` indirection (blocking GCC auto-vectorization under `-fno-fast-math`), and
  2. `Number.isFinite(x)` costing `3.70×` more than `std::isfinite(x)`.
- **Recommendation**:
  1. Hoist raw `T* __restrict` pointers for counted `TypedArray` loops when `i < n` and `n <= arr.length` can be guarded once outside the loop.
  2. Lower `Number.isFinite(double)` directly to `std::isfinite(x)`.

---

## Finding 4: `GEA_RUNTIME_SINGLE_THREADED=1` + `GEA_RUNTIME_COMPACT_ALLOCATION=1` Are Hidden Gems for Audio/Embedded
- **Observation**: Default runtime initialization allocated `3,765,564 B` (`3.59 MiB`) plus `1,578,884 B` (`1.51 MiB`) of `AllocationPool` slab warmup on the first DSP instance.
- **Measured Impact**: Compiling with `-DGEA_RUNTIME_SINGLE_THREADED=1 -DGEA_RUNTIME_COMPACT_ALLOCATION=1` (already supported in `gea_runtime.h`) dropped:
  - Runtime init heap: **`3,765,564 B -> 21,820 B` (`172.6×` smaller!)**
  - First-instance heap (4096 fr): **`1,578,884 B -> 79,748 B` (`19.8×` smaller!)**
  - Processing speed: unchanged (`4.68 µs` vs `4.69 µs`), `0` RT allocs, `BIT_EXACT` parity preserved.
- **Recommendation**: Document and expose these macros as first-class CLI/build presets (e.g., `--runtime-profile compact` / `--runtime-profile single-threaded-compact`), while clarifying thread-safety contracts for multi-thread DAW hosts.

---

## Finding 5: Unreachable Dynamic Runtime & Exception Tables Dominate Binary Size (`~1.2–1.9 MiB` `.text`)
An `nm -S --size-sort -C` + `readelf -S` audit of our `100%` statically certified (`0` boxed, no `--dynamic-fallback`) Release binary (`native/build/release/bin/morse_native_benchmark`) revealed:

- **ELF Sections**: `.text = 1,426,136 B` (`1,169,963 B` under `single TU -O2`), `.gcc_except_table = 211,490 B`, `.eh_frame = 146,004 B`, `.eh_frame_hdr = 22,852 B` (**`380,346 B` purely for C++ exceptions**).
- **Symbol Buckets**:
  - `gea::Value` / `DynamicObject` / `PropertyKey` / String & Array prototypes: **`530,595 B` (35.5% of total audited symbols!)** — linked even though the program is 100% statically typed and never uses dynamic property reflection.
  - `gea::runtime::regex::Pattern::matchAt`: **`7,573 B`** — linked despite **zero `RegExp` usage**.
  - `gea::detail::collectReferenceCycles` (`6,179 B`) + `dipCacheCell` (`8,272 B`) — linked even for acyclic DSP graphs.
  - Even with `-ffunction-sections -fdata-sections -Wl,--gc-sections` (`1,403` sections discarded), `.text` stayed at `1.19–1.22 MiB` because prototype/dispatch tables keep dynamic runtime subsystems live.
- **Recommendation**: Introduce an opt-in minimal runtime profile (e.g., `GEA_RUNTIME_DSP_MINIMAL` / `GEA_RUNTIME_NO_DYNAMIC_VALUE` + `-fno-exceptions` mode) for certified static programs. Dropping unused dynamic JS runtime + exception tables would shrink `.text` by an order of magnitude and unlock microcontroller targets (e.g. STM32H743).

---

## Finding 6: `--translation-units single` Greatly Improves Build Time & Code Size, but Needs Clean C-ABI Export Linkage
- **Observation**: Switching from `--translation-units per-file` to `--translation-units single` cut GCC 12.2 compile time by **`3.66×`** (`261.7 s -> 71.5 s`) and `.text` by **`-37.5%`** (`1.87 MiB -> 1.17 MiB`), while `--translation-units balanced` hit OOM/timeout on a 4 GiB RAM / 0 swap container.
- **Friction**: In `single` mode, `geatsc` emits module globals into an anonymous namespace with AST-mangled identifiers (`gea_global_decl_*`), requiring external C/C++ hosts either to `#include` the generated `.cpp` file or scrape symbol names from headers.
- **Recommendation**: Provide a stable, deterministic C/C++ export mechanism (e.g., an emitted manifest/header with user-named entry symbols) that works identically across `per-file` and `single` translation-unit modes.

---

## Overall Verdict for Audio DSP Engineering
`@geastack/compiler@1.0.101` already delivers **extraordinary numerical precision (`69/69 BIT_EXACT`)**, **near-native scalar performance (`1.79×` of hand-written C++20)**, **zero audio-thread allocations**, and **`<40 KiB` heap in compact mode** when paired with disciplined TypeScript DSP authoring. Addressing the six targeted compiler/runtime improvements above—especially direct closed-class method lowering, counted `TypedArray` pointer hoisting, `std::isfinite`, and a `-fno-exceptions` minimal static runtime—would make GeaStack a uniquely compelling single-source TypeScript-to-native compiler for both commercial VST3 plugins and embedded audio hardware.
