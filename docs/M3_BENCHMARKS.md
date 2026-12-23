# MORSE M3.0 — Performance, Latency, Footprint & Real-Time Benchmarks (`v0.3.0 experimental`)

All measurements below were collected **directly on this Linux x86_64 machine** (`g++ 12.2.0`, `-std=c++20 -O3 -fno-fast-math -DGEA_RUNTIME_COMPACT_ALLOCATION=1`, `-DMORSE_M27_WRAP_MALLOC` linker-wrapped `malloc/calloc/realloc/free` interceptor) on the M3.0 `1080×620` canonical UI (`18,794`-line GeaStack C++20 output) linked with the canonical GeaStack C++20 DSP. Raw JSON artifact: [`experiments/geastack-ui/artifacts/m3_benchmarks.json`](../experiments/geastack-ui/artifacts/m3_benchmarks.json).

---

## 1. Audio Thread Performance & Zero-Allocation Gate (`48 kHz / 128 frames`, budget = `2,666.67 µs`)

| Scenario | Description | Instances | Median (`p50`) | `p95` | `p99` | `p99.9` | Max | `p99` % Budget | RT Allocs |
|---|---|---:|---:|---:|---:|---:|---:|---:|---:|
| **A** | DSP only (editor closed) | 1 | `7.03 µs` | `9.47 µs` | `36.62 µs` | `70.12 µs` | `274.56 µs` | `1.37%` | **`0`** |
| **B** | DSP + M3.0 Editor open (idle telemetry) | 1 | `7.03 µs` | `8.32 µs` | `12.78 µs` | `72.98 µs` | `97.55 µs` | `0.48%` | **`0`** |
| **C** | DSP + M3.0 Editor open + live knob/step edits | 1 | `7.10 µs` | `10.55 µs` | `17.41 µs` | `58.22 µs` | `98.82 µs` | `0.65%` | **`0`** |
| **D** | DSP + dense sample-accurate automation (`64 ev/blk`) | 1 | `130.70 µs` | `183.07 µs` | `246.67 µs` | `395.04 µs` | `626.17 µs` | `9.25%` | **`0`** |
| **E** | DSP + Host Sync + mid-block Div/Swing/Steps changes | 1 | `12.58 µs` | `37.35 µs` | `64.85 µs` | `220.26 µs` | `756.11 µs` | `2.43%` | **`0`** |
| **F** | `4` concurrent instances + shared M3.0 GUI thread | 4 | `7.13 µs` | `10.49 µs` | `25.04 µs` | `79.18 µs` | `219.02 µs` | `0.94%` | **`0`** |
| **G** | `8` concurrent instances + shared M3.0 GUI thread | 8 | `7.26 µs` | `15.15 µs` | `21.35 µs` | `71.40 µs` | `317.03 µs` | `0.80%` | **`0`** |

**Key takeaway**: Opening the full M3.0 `1080×620` faceplate with live 256-point canonical envelope visualization and active knob/step editing adds **`+0.07 µs` (`+1.0%`)** at median (`7.03 µs -> 7.10 µs`) and **`0` RT allocations** across every single block and concurrency scenario.

---

## 2. UI Command Generation, DPI Scaling & Memory Footprint

| Metric | Measured Value | Target / Budget | Status |
|---|---:|---:|---|
| **`UI_B` `renderFrame` (idle telemetry, `1080×620`)** | `p50 = 211.19 µs`, `p95 = 294.82 µs`, `p99 = 419.43 µs` | `< 4,000 µs` (60 FPS budget = `16.6 ms`) | **PASS (`~78×` faster than 60 FPS)** |
| **`UI_C` `renderFrame` (active drag/edit, `1080×620`)** | `p50 = 190.03 µs`, `p95 = 228.73 µs`, `p99 = 309.03 µs` | `< 4,000 µs` | **PASS** |
| **UI Heap Allocations / Frame** | **`0`** | `0` | **PASS** |
| **Closed Editor CPU Cost** | **`0.0 µs`** | `0.0 µs` | **PASS** |
| **Editor Open + 1st Frame + Close (avg)** | `831.72 µs` (`0.83 ms`, `heap = 0 B`) | `< 10 ms` | **PASS** |
| **`MorsePluginEngine` Object Size** | `16,488 B` (`~16.1 KiB`) | Compact | **PASS** |
| **`CommandSnapshot` Stack/Member Size** | `229,392 B` (`~224 KiB`, `2048` cmds + `16 KiB` text + `4096` poly pts) | Bounded static | **PASS** |
| **Partial Dirty Area (`playhead / knob / step`)** | `55.0% / 47.4% / 99.4%` | `< 100%` | **PASS** |

### DPI Command Generation vs Software Offscreen Rasterizer (`M27GuiAndConcurrencyTests`)
| Scale | Resolution | Commands | `cmdGen` (GeaStack C++20) | Offscreen SW Rasterizer | Allocs / Frame |
|---:|---|---:|---:|---:|---:|
| `100%` | `1080 × 620` | `448` | `250.39 µs` (`0.25 ms`) | `9.16 ms` | `0` |
| `125%` | `1350 × 775` | `448` | `248.34 µs` (`0.25 ms`) | `14.08 ms` | `0` |
| `150%` | `1620 × 930` | `448` | `243.40 µs` (`0.24 ms`) | `18.28 ms` | `0` |
| `200%` | `2160 × 1240` | `448` | `238.92 µs` (`0.24 ms`) | `28.53 ms` | `0` |

> **Note**: In the real VST3 plugin (`MORSE_GUI_BACKEND=VSTGUI`), rendering uses hardware/OS-accelerated vector `VSTGUI::CDrawContext` (Direct2D/GDI+ on Windows, Cairo on Linux) — NOT the software offscreen rasterizer above (which is used solely for headless PNG verification captures).

---

## 3. GeaStack Strict Compilation Metrics (`@geastack/compiler@1.0.101`, NO `--dynamic-fallback`)

- **UI Core (`npm run ui:generate`)**: `60.72 s`, `18,794` generated C++20 lines (`morse_ui_entry.cpp`), `0` errors, `0` dynamic fallbacks.
- **DSP Core (`npm run native:generate`)**: `30.63 s`, `10` translation units (`9,048` lines), `0` errors, `0` dynamic fallbacks.
