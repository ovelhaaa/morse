# M1 Real-Time Safety, Memory Allocation, Footprint & Static Audit

## 1. Dynamic Heap Allocation Audit (Linker `--wrap` + Global `operator new/delete`)
Measured with `native/build/release/bin/morse_native_allocation_test` linked with `-Wl,--wrap=malloc -Wl,--wrap=calloc -Wl,--wrap=realloc -Wl,--wrap=free` plus overridden global `operator new` / `operator delete` (`tools/parity/reports/allocations-release.json`):

| Phase | RT-Critical? | Allocs | Deallocs | Total Bytes | Max Single Alloc | Verdict / Root Cause |
|---|---|---:|---:|---:|---:|---|
| `runtime_init` | No | 78 | 38 | **4,097,320 B (3.91 MiB)** | **1,654,784 B (1.58 MiB)** | Heavy startup heap (GeaStack slab/region/runtime tables) |
| `instance_create` | No | 31 | 0 | **954,728 B (932 KiB)** | **253,952 B (248 KiB)** | Per-instance `NativeInstanceSlot` + GeaStack object wrappers + TypedArrays |
| `first_block_128` | **YES** | **2** | 1 | **144 B** | 128 B | **RT VIOLATION** — first-call lazy runtime initialization |
| `steady_state_1000_blocks_metering_on_run1` | **YES** | **1** | 0 | **196,608 B (192 KiB)** | **196,608 B (192 KiB)** | **RT VIOLATION** — lazy `CycleState` / `DipCache` allocation triggered by `Ref::release()`! |
| `steady_state_1000_blocks_metering_on_run2` | **YES** | **0** | 0 | 0 B | 0 B | Zero-alloc post-warmup |
| `steady_state_1000_blocks_metering_off` | **YES** | **0** | 0 | 0 B | 0 B | Zero-alloc post-warmup |
| `steady_state_1000_blocks_external_copy` | **YES** | **0** | 0 | 0 B | 0 B | Zero-alloc post-warmup |
| `steady_state_1000_blocks_independent_chain_ab` | **YES** | **0** | 0 | 0 B | 0 B | Zero-alloc post-warmup |
| `parameter_updates_100` | **YES** | **0** | 0 | 0 B | 0 B | Zero-alloc |
| `pattern_updates_32` | **YES** | **0** | 0 | 0 B | 0 B | Zero-alloc |
| `bank_switch_and_bypass_toggle` | **YES** | **0** | 0 | 0 B | 0 B | Zero-alloc |
| `reset_and_restart` | **YES** | **1** | 1 | **256 B** | 256 B | **RT VIOLATION** — transient allocation on `reset()`/`restart()` |
| `telemetry_fill_100` | No (UI) | 1 | 1 | 512 B | 512 B | Non-RT telemetry path |
| `instance_destroy` | No | 0 | 24 | 0 B | 0 B | Partial release (7 objects remain pinned until cycle collection / process exit) |

### Root-Cause Analysis of the 196,608-Byte Audio-Thread Allocation
Inspecting `native/generated/morse_native_entry.src_dsp_MorseProcessor.cpp` (lines 702–784) and `native/generated/gea_runtime.h` (lines 3842–4238) reveals the exact mechanism:
1. Inside `MorseProcessor::processBlock`, every single sample performs **7 indirect method calls** (`sequencer.evaluateCurrentSample`, `sequencer.advanceSample`, and 5 × `GainSmoother.next`) via `gea::nativeClassMethodValue(...)`.
2. Each dispatch copies a `gea::Ref<T>` smart pointer (`v74 = *gea_this->depthSmoother`) and decrements it at the end of the sample.
3. Because decrementing a `gea::Ref<T>` whose refcount stays > 0 is a cycle-collector "dip", `Ref::release()` invokes `bufferCycleCandidate()`, which lazily materializes `thread_local CycleState` (`new CycleState`, including `DipCache` slots — **196,608 bytes**) right inside the audio processing loop.
4. Once `CycleState` is allocated and each DSP sub-object has its `cycleBuffered` bit set, the next **4,000 consecutive blocks (512,000 stereo frames)** execute with **0 heap allocations**. However, the runtime provides **no compile-time guarantee** that a future `CycleState` filter/collection pass or `std::vector` growth cannot fire on the audio thread during long sessions or dynamic graph mutations — and `reset_and_restart` still allocated 256 bytes!

**Real-Time Audio Verdict**: GeaStack's current runtime is **NOT strictly hard-real-time / lock-free / zero-allocation by construction**. Warmup blocks can hide the 192 KiB `CycleState` spike on desktop, but `reset()`/`restart()` and the cycle collector remain latent real-time hazards.

## 2. Static Codegen Inspection & Runtime Dependency Audit
Measured by `npm run native:audit` (`tools/parity/reports/audit-report.json`):

### Runtime Header (`native/generated/gea_runtime.h`)
- **Size**: **2,745,935 bytes (2.62 MiB / 2,681.6 KiB)**, **56,492 lines** in a single header!
- **C++ Standard / OS Headers Pulled In**: `<mutex>`, `<thread>`, `<condition_variable>`, `<coroutine>`, `<regex>`, `<sys/mman.h>`, `<pthread.h>`, `<execinfo.h>`, `<unordered_map>`, `<unordered_set>`, `<vector>`, `<deque>`, `<stdexcept>`, `<exception>`, `<random>`, `<arm_neon.h>`, `<emmintrin.h>`, `<esp_debug_helpers.h>`, `<esp_rom_sys.h>`.
- **Runtime Patterns Inside `gea_runtime.h`**:
  - `throw` occurrences: **110** (requires C++ exceptions enabled; `throwGetPropertyOfNullish` is emitted directly inside `processBlock` hot-loop guards).
  - `std::mutex` / `pthread_mutex` occurrences: **12** (region/granule pools and runtime globals).
  - `malloc`/`calloc`/`realloc`/`new` occurrences: **202**.
  - Custom slab/granule region allocator (`RegionGranules`) + cycle-collecting reference counter (`CycleState` / `DipCache`).

### Generated DSP Units (10 Files, 6,350 Lines, 414.9 KiB)
| Indicator | Total Across DSP Units | Implications |
|---|---:|---|
| `double` occurrences | **1,906** | Every TS `number` scalar becomes IEEE-754 `double` |
| `float` occurrences | **127** | Used only at `Float32Array` buffer boundary |
| `int32_t` / `uint32_t` / `int64_t` | **0** | Loop indices become `long long` (64-bit), not 32-bit MCU-friendly ints |
| `gea::Ref<T>` occurrences | **1,272** | Pervasive ref-counted heap indirection + cycle-dip checks |
| `gea::Optional<T>` occurrences | **387** | Repeated `.has_value()` + `throwGetPropertyOfNullish()` branches inside inner loops |
| `std::string` occurrences | **235** | Enum/union string literals (`'A'`, `'B'`, `'playing'`, `'1/16'`) remain `std::string` in `Sequencer`, `Clock`, `MorseProcessor` |
| `try` / `catch` in entry wrapper | **2** | Present in `morse_native_entry.cpp` |
| `dynamic_cast` / `std::mutex` in DSP units | **0 / 0** | None directly emitted in DSP units (only inside `gea_runtime.h`) |

## 3. Numerical Precision Audit & Microcontroller Implications
1. **Desktop (x86_64 / Apple Silicon)**: Hardware double-precision SSE2/AVX/NEON FPU handles `double` at full throughput; `double` phase accumulation in `Clock` is ideal (0 drift over 28.8M samples).
2. **Embedded MCUs (CRITICAL)**:
   - **ESP32-S3** (Xtensa LX7): **Single-precision FPU only** (`float`). Every `double` operation (`1,906` sites, plus `cos`/`exp`/`pow` in double precision) falls back to **software emulation**, costing ~10–30× more cycles per operation.
   - **RP2350** (Cortex-M33): **Single-precision FPU only** (`float`). Double-precision math runs in soft-float / boot-ROM helpers.
   - **ESP32-P4** (RISC-V RV32IMAFC): Hardware single-precision FPU (`F` extension); no double-precision (`D`) hardware FPU on standard configurations.
   - **STM32H743** (Cortex-M7): **Hardware double-precision FPU (`FPv5-D16`)** — handles `double` in hardware, **BUT** flash/RAM limits still disqualify the current GeaStack runtime (see Section 4).

## 4. Binary & Memory Footprint Audit (`size`, `readelf`, `ldd`, `strip`)

| Artifact | Config | File Size | `.text` | `.data` | `.bss` | Total RAM+Flash (`dec`) |
|---|---|---:|---:|---:|---:|---:|
| `morse_native_runner` | Release (`-O3`) | **2,632,864 B (2.51 MiB)** | **2,074,820 B (1.98 MiB)** | 35,818 B | 11,960 B | 2,122,598 B |
| `morse_native_runner` | **Stripped Release** | **2,122,384 B (2.02 MiB)** | **2,074,820 B (1.98 MiB)** | 35,818 B | 11,960 B | 2,122,598 B |
| `morse_native_parity` | Release (`-O3`) | 2,639,248 B (2.52 MiB) | 2,081,680 B | 35,970 B | 11,960 B | 2,129,610 B |
| `morse_native_allocation_test` | Release (`-O3`) | 2,634,056 B (2.51 MiB) | 2,078,185 B | 35,802 B | 11,992 B | 2,125,979 B |
| `morse_native_benchmark` | Release (`-O3`) | 2,667,576 B (2.54 MiB) | 2,108,406 B | 35,834 B | 11,960 B | 2,156,200 B |
| `morse_native_runner` | Debug (`-O0 -g`) | **40,742,224 B (38.85 MiB)** | **4,001,644 B (3.82 MiB)** | 35,720 B | 11,944 B | 4,049,308 B |
| `libmorse_geastack.a` | Release / Debug | 20.69 MB / 157.71 MB | — | — | — | — |
| `libmorse_c_api.a` | Release / Debug | 1.81 MB / 14.11 MB | — | — | — | — |

### Dynamic Shared Library Dependencies (`readelf -d`)
- `libstdc++.so.6`, `libm.so.6`, `libgcc_s.so.1`, `libc.so.6`, `ld-linux-x86-64.so.2`.
- **Positive**: Zero dependency on Node.js, V8, libuv, or external shared libraries.
- **Disqualifying for MCUs**: Even stripped at `-O3`, `.text` alone is **1.98 MiB** (before adding `libstdc++` static code or FreeRTOS/HAL), AND runtime heap initialization allocates **3.91 MiB** + **0.93 MiB per instance** + **0.19 MiB lazy `CycleState`** = **~5.03 MiB RAM minimum** for a single stereo tremolo!
  - **STM32H743** (2 MiB Flash, 1 MiB SRAM): **Exceeds internal SRAM by ~5× and fills ~99% of Flash**!
  - **RP2350** (520 KiB SRAM): **Exceeds SRAM by ~10×**!
  - **ESP32-S3** (512 KiB internal SRAM, optional PSRAM): **Exceeds internal SRAM by ~10×** (and audio DSP should not run heap-allocated objects from slow SPI PSRAM)!
  - **ESP32-P4** (768 KiB internal SRAM): **Exceeds internal SRAM by ~6.5×**!

## 5. Sanitizers Status (ASan / UBSan / LSan)
- **Measured Local Limitation (Honest Reporting)**: Attempting to compile the `san` configuration (`g++ 12.2.0 -std=c++20 -O1 -g -fsanitize=address,undefined`) against `gea_runtime.h` (56,492 lines / 2.75 MB) **exhausted the container's 4,096 MiB RAM (2,915 MiB available, 0 swap)** even with `--jobs 1`, causing the Linux OOM killer to hang the container during the first translation unit.
- Therefore, **ASan / UBSan / LSan remain `UNVERIFIED` locally in this 4 GB container** — NOT claimed as passing!
- **Remediation**: The `san` configuration is fully wired into `native/CMakeLists.txt`, `tools/geastack/build.mjs`, `tools/geastack/run-audit.mjs` (including honest `ptrace`/LSan detection), and `.github/workflows/m1-native-dsp.yml` (`native-audit` job running on 16 GB `ubuntu-latest` GitHub Actions runners).
