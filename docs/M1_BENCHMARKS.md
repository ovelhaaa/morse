# M1 Native Performance Benchmarks (GeaStack C++20 vs Manual C++20 Reference)

## 1. Benchmark Methodology & Fairness Controls
- **Host**: Linux x86_64, 2 vCPUs, 4,096 MiB RAM (`tools/parity/reports/benchmarks-report.json`).
- **Compiler**: `g++ 12.2.0 -std=c++20 -fno-fast-math` (`release = -O3`, `o2 = -O2`, `debug = -O0 -g`).
- **Protocol**: Release runs execute **500 warmup blocks + 4,000 measured blocks** per benchmark (`B01–B09`) and **200 warmup + 1,200 measured blocks** per matrix cell (using `std::chrono::steady_clock` per block; checksum accumulated to prevent dead-code elimination).
- **Fair Baseline Comparison (`B08`/`B09`)**: A minimal manual C++20 reference (`native/benchmarks/morse_manual_ref.hpp`) implementing the exact same `Linked`, 16-step, `Smooth`, tied-step level-glide, 5-smoother algorithm is **pre-verified for numerical parity** against GeaStack over 200 blocks (25,600 stereo frames) before timing begins:
  - **Pre-verification Parity**: `maxAbsErr = 2.980e-8` (~0.5 ULP float32).
  - **Scope Note**: The manual reference exists **strictly as an objective performance ruler** — it is NOT a replacement for the canonical TypeScript DSP (`src/dsp/`).

## 2. Core Benchmark Results (`release -O3`, 48,000 Hz, 128 Frames, Block Budget = 2,666.67 µs)

| ID | Scenario | Median (µs) | p95 (µs) | p99 (µs) | Max (µs) | ns / Stereo Frame | CPU Budget (Med) | CPU Budget (p99) | RT Factor (Med) |
|---|---|---:|---:|---:|---:|---:|---:|---:|---:|
| **B01** | GeaStack Linked 16-step Smooth+Ties (**metering ON**, internal) | **78.15** | 101.67 | 183.15 | 19,110.06 | **610.5** | **2.931%** | 6.868% | **34.1×** |
| **B02** | GeaStack Linked 16-step Smooth+Ties (**metering OFF**, internal) | **76.56** | 97.73 | 175.23 | 12,693.80 | **598.1** | **2.871%** | 6.571% | **34.8×** |
| **B03** | GeaStack Linked 16-step Smooth+Ties (metering OFF, **external memcpy**) | **76.72** | 107.55 | 152.81 | 1,788.99 | **599.4** | **2.877%** | 5.730% | **34.8×** |
| **B04** | GeaStack Heavy Ratchet×4 + Swing + Optical (metering OFF) | **76.48** | 85.92 | 143.64 | 953.11 | **597.5** | **2.868%** | 5.387% | **34.9×** |
| **B05** | GeaStack Stereo Independent + Chain ABBA + Exp (metering OFF) | **79.67** | 93.46 | 104.22 | 213.24 | **622.4** | **2.988%** | 3.908% | **33.5×** |
| **B06** | GeaStack Live Param Modulation every block (metering OFF) | **76.80** | 87.28 | 152.04 | 1,221.01 | **600.0** | **2.880%** | 5.702% | **34.7×** |
| **B07** | GeaStack Bypassed Passthrough (metering OFF) | **66.22** | 90.23 | 141.87 | 1,343.98 | **517.3** | **2.483%** | 5.320% | **40.3×** |
| **B08** | **Manual C++20 Ref** Linked 16-step Smooth+Ties (**metering ON**) | **3.10** | 4.21 | 6.77 | 75.46 | **24.2** | **0.116%** | 0.254% | **860.8×** |
| **B09** | **Manual C++20 Ref** Linked 16-step Smooth+Ties (**metering OFF**) | **2.56** | 3.42 | 5.69 | 15.79 | **20.0** | **0.096%** | 0.213% | **1,040.5×** |

### Head-to-Head Cost Ratio (GeaStack vs Manual C++20 Reference)
- **Metering ON (`B01` vs `B08`)**: `78.15 µs` vs `3.10 µs` → **GeaStack is 25.2× slower** (`+586.3 ns/stereo frame` overhead).
- **Metering OFF (`B02` vs `B09`)**: `76.56 µs` vs `2.56 µs` → **GeaStack is 29.9× slower** (`+578.1 ns/stereo frame` overhead).
- **External `memcpy` overhead (`B03` vs `B02`)**: `+0.16 µs` (`+0.2%`) — completely dwarfed by GeaStack's internal per-sample overhead.
- **Tail-latency note**: `maxUs` spikes (`12.7–19.1 ms` on virtualized shared-host container) include OS container preemption jitter; even looking at clean `p95`/`p99`, GeaStack exhibits `101–183 µs` vs Manual C++ `3.4–6.8 µs`.

## 3. Optimization Level Comparison (`-O3` vs `-O2` vs `-O0 -g`, 48 kHz / 128 Frames)

| Benchmark | Release (`-O3`) Median | `o2` (`-O2`) Median | Debug (`-O0 -g`) Median | `-O0` vs `-O3` Ratio |
|---|---:|---:|---:|---:|
| `B01` GeaStack (metering ON) | **78.15 µs** (610.5 ns/fr) | 78.44 µs (612.8 ns/fr) | 857.84 µs (6,701.8 ns/fr) | 11.0× |
| `B02` GeaStack (metering OFF) | **76.56 µs** (598.1 ns/fr) | 76.11 µs (594.6 ns/fr) | 845.68 µs (6,606.9 ns/fr) | 11.0× |
| `B05` GeaStack (Independent + ABBA) | **79.67 µs** (622.4 ns/fr) | 79.44 µs (620.7 ns/fr) | 880.93 µs (6,882.3 ns/fr) | 11.1× |
| `B08` Manual C++20 Ref (metering ON) | **3.10 µs** (24.2 ns/fr) | 3.58 µs (28.0 ns/fr) | 16.27 µs (127.1 ns/fr) | 5.2× |
| `B09` Manual C++20 Ref (metering OFF) | **2.56 µs** (20.0 ns/fr) | 2.99 µs (23.3 ns/fr) | 13.95 µs (109.0 ns/fr) | 5.4× |

*(Note: `-O2` measurements were captured on the identical pre-reset build of the same generated code; `-O3` and `-O0` were re-verified in `tools/parity/reports/benchmarks-report.json`. `-O2` and `-O3` yield virtually identical GeaStack performance (~76–78 µs) because indirect method thunks prevent GCC from vectorizing or inlining the hot loop at either level.)*

## 4. Sample-Rate × Block-Size Matrix (`release -O3`, GeaStack Linked, Metering OFF)

| Sample Rate | Block Size | Budget (µs) | Median (µs) | p99 (µs) | ns / Stereo Frame | CPU Budget (Med) | RT Factor |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 44,100 Hz | 32 | 725.62 | 19.23 | 25.10 | 601.1 | 2.651% | 37.7× |
| 44,100 Hz | 64 | 1,451.25 | 38.31 | 46.28 | 598.6 | 2.640% | 37.9× |
| 44,100 Hz | 128 | 2,902.49 | 76.73 | 158.23 | 599.4 | 2.644% | 37.8× |
| 44,100 Hz | 256 | 5,804.99 | 153.42 | 336.64 | 599.3 | 2.643% | 37.8× |
| 44,100 Hz | 512 | 11,609.98 | 318.72 | 1,308.84 | 622.5 | 2.745% | 36.4× |
| 48,000 Hz | 32 | 666.67 | 19.20 | 24.43 | 600.0 | 2.880% | 34.7× |
| 48,000 Hz | 64 | 1,333.33 | 38.28 | 71.39 | 598.2 | 2.871% | 34.8× |
| 48,000 Hz | 128 | 2,666.67 | 76.56 | 95.96 | 598.1 | 2.871% | 34.8× |
| 48,000 Hz | 256 | 5,333.33 | 153.42 | 218.17 | 599.3 | 2.877% | 34.8× |
| 48,000 Hz | 512 | 10,666.67 | 308.80 | 470.64 | 603.1 | 2.895% | 34.5× |
| 96,000 Hz | 32 | 333.33 | 19.19 | 32.83 | 599.6 | **5.756%** | **17.4×** |
| 96,000 Hz | 64 | 666.67 | 38.30 | 45.25 | 598.5 | **5.745%** | **17.4×** |
| 96,000 Hz | 128 | 1,333.33 | 76.51 | 86.75 | 597.7 | **5.738%** | **17.4×** |
| 96,000 Hz | 256 | 2,666.67 | 153.21 | 233.15 | 598.5 | **5.745%** | **17.4×** |
| 96,000 Hz | 512 | 5,333.33 | 306.30 | 367.07 | 598.2 | **5.743%** | **17.4×** |

Cost scales **strictly linearly** with sample count (`~598–603 ns/stereo frame` across all block sizes 32..512 and all sample rates 44.1k..96k), proving that per-block C API dispatch overhead is negligible and **100% of the bottleneck is inside the per-sample loop**.

## 5. Code-Level Root Cause of the 25×–30× Slowdown
Direct inspection of `native/generated/morse_native_entry.src_dsp_MorseProcessor.cpp` (lines 626–858) explains **why** even bypassed passthrough (`B07`) takes `517 ns/frame` and active processing takes `~600 ns/frame`:
1. **7 Dynamic Method-Table Lookups + Indirect Thunk Calls Per Sample**: Every sample constructs 7 `gea::CallableObject` wrappers and queries `gea::nativeClassMethodValue<Class, &tag>(obj->gea_method_state, ...)` for `sequencer.evaluateCurrentSample`, `sequencer.advanceSample`, and all 5 `GainSmoother.next` calls — completely defeating GCC inlining across translation units.
2. **Per-Sample `gea::Ref<T>` Reference Counting & Cycle-Dip Buffering**: Each of the 7 calls copies and destroys `gea::Ref<T>` handles, triggering refcount increments/decrements and `Ref::release()` dip checks on every single sample.
3. **14 Redundant Nullish Checks Per Sample**: Because class fields are typed as `gea::Optional<gea::Ref<T>>`, every method call emits two `has_value()` + `throwGetPropertyOfNullish<void>()` checks inside the inner sample loop.
4. **Cross-TU `sanitizeSample` & Bounds-Checked `TypedArray` Accesses**: Every sample calls `gea_body_fn_decl_f171_624` (cross-TU `sanitizeSample`) twice and uses bounds-checked `elementFloatAtIndex`/`setElementAtIndex` rather than hoisting raw `float*` pointers outside the loop.
5. **No Extrapolation to Microcontrollers**: Desktop x86_64 timings (`~600 ns/frame`) **cannot** be extrapolated linearly to MCUs (ESP32-S3, ESP32-P4, RP2350, STM32H743), which lack desktop branch predictors, large L1/L2 caches, and (except STM32H743) hardware float64 FPUs.
