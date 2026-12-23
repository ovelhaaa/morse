# MORSE M2.7.1 — Performance & Real-Time Predictability Benchmarks

## 1. Benchmark Configuration

- **Binary**: `morse_m271_benchmarks` (`plugin/tests/M271PerformanceBenchmarks.cpp`)
- **Compiler & Flags**: `g++ 12.2.0`, `-std=c++20 -O3 -fno-fast-math -DGEA_RUNTIME_COMPACT_ALLOCATION=1`
- **RT Allocation Trap**: Linux linker `-Wl,--wrap=malloc/calloc/realloc/free` (`MORSE_M27_WRAP_MALLOC=1`)
- **Audio Format**: `48,000 Hz`, `128 frames/block` (**block deadline budget = `2,666.67 µs`**)
- **Raw JSON Output**: `experiments/geastack-ui/artifacts/m271_benchmarks.json`

## 2. Key M2.7.1 Audio-Thread Optimization Discovered by Benchmarking

During initial M2.7.1 profiling of Scenario C (`DSP + Editor open + live knob/step edits`), `applyPatternsOnAudioThread()` pushed all `128` steps (`4 banks/channels × 32 steps`) to `morse_set_step()` on every pattern revision (`p50 = 167.65 µs`, `p99 = 348.27 µs`, `13.06%` budget).

By diffing incoming triple-buffer steps against `audioBank*{L,R}_` (retaining `forceAll = true` on `prepare()` and full state restores), incremental GUI Tie/Staccato/Step edits now invoke `morse_set_step()` only on the `1–4` steps that actually changed:
- **Scenario C `p50`**: `167.65 µs -> 7.34 µs` (**22.8× faster**)
- **Scenario C `p99`**: `348.27 µs -> 16.61 µs` (**21.0× faster**, `0.62%` audio budget)
- **Scenario C `max`**: `6,354.06 µs -> 44.33 µs` (**143× lower tail spike**)

## 3. Scenarios A–G Percentile Table (`48 kHz / 128 frames`, budget = `2,666.67 µs`)

| Scenario | Description | p50 (µs) | p95 (µs) | p99 (µs) | p99.9 (µs) | Max (µs) | Mean ns/frame | p99 % Budget | RT Allocs |
|---|---|---:|---:|---:|---:|---:|---:|---:|---:|
| **A** | DSP only (editor closed, 4,000 blocks) | 7.17 | 9.63 | 38.86 | 70.51 | 129.79 | 62.7 | 1.46% | **0** |
| **B** | DSP + Editor open (idle telemetry) | 7.16 | 8.95 | 30.17 | 66.03 | 211.54 | 60.7 | 1.13% | **0** |
| **C** | DSP + Editor open + live knob/step/Tie edits | 7.34 | 15.05 | 16.61 | 40.21 | 44.33 | 62.9 | 0.62% | **0** |
| **D** | DSP + dense sample-accurate automation (64 ev/blk) | 130.90 | 181.53 | 260.86 | 551.04 | 1499.66 | 1094.0 | 9.78% | **0** |
| **E** | DSP + Host Sync + mid-block Div/Swing/Steps changes | 12.57 | 35.97 | 61.78 | 141.22 | 453.80 | 130.3 | 2.32% | **0** |
| **F** | 4 concurrent instances + shared GUI thread (8,000 blk) | 7.32 | 9.22 | 12.79 | 56.59 | 227.08 | 60.0 | 0.48% | **0** |
| **G** | 8 concurrent instances + shared GUI thread (12,000 blk) | 7.50 | 15.75 | 21.81 | 192.56 | 52203.86* | 238.7 | 0.82% | **0** |

*\*In Scenario G (9 active threads competing on a shared non-RT container without `SCHED_FIFO`), a single OS preemption caused the `52.2 ms` `max` outlier while `p99 = 21.81 µs` (`0.82%` budget) and `p99.9 = 192.56 µs` (`7.22%` budget).*

## 4. UI RenderFrame, Lifecycle & Memory Footprint

| Metric | Measured Value |
|---|---|
| UI `renderFrame` (idle 30 FPS telemetry) | `p50 = 90.46 µs`, `p95 = 130.94 µs`, `p99 = 134.77 µs`, `max = 135.08 µs`, `0` allocs/frame |
| UI `renderFrame` (active drag/step edit) | `p50 = 73.87 µs`, `p95 = 100.73 µs`, `p99 = 148.79 µs`, `max = 189.64 µs`, `0` allocs/frame |
| Closed Editor CPU overhead | `0.0 µs` (30 FPS timer only runs while view is attached) |
| `MorsePluginEngine` object size (`sizeof`) | `16,488 B` (`16.1 KiB`) |
| `MorsePluginEngine` init + `prepare(48k, 128)` | `806.4 µs` (`0` extra tracked heap bytes beyond compact pool) |
| Editor open + 1st frame + close avg (100 cycles) | `110.4 µs` (`CommandSnapshot = 81,928 B`) |
| Partial dirty-rect area (playhead / knob / step) | `27.9%` / `22.1%` / `42.3%` |
| Offline WAV Demo Set (`npm run demo:render`) | 9 stereo 48 kHz / 24-bit WAVs (`8.0s` each, `0` clipped samples, Tie/Staccato RMS ratio `1.96×`) |
