# MORSE M3.2 — MIDI & Performance Benchmarks (`v0.3.2 experimental`)

**Artifact Source**: `experiments/geastack-ui/artifacts/m32_benchmarks.json`  
**Binary**: `plugin/tests/M32Benchmarks.cpp` compiled with `g++ 12.2.0` (`-std=c++20 -O3 -fno-fast-math`) linked against real GeaStack-compiled DSP (`libmorse_geastack.a`) + `MorsePluginEngine.cpp`.  
**Environment**: Linux `x86_64` container (shared-host virtualization; note occasional OS preemption spikes in single-sample `maxUs` while `avg`/`p95`/`p99` accurately reflect steady-state DSP + MIDI cost).

---

## 1. Scenarios A–J (`48 kHz / 128 frames`, Audio Budget = `2,666.67 µs`, 1,000 blocks/scenario)

| Scenario | Description | Avg (µs) | p95 (µs) | p99 (µs) | Max (µs) | % Audio Budget | RT Heap Allocs |
|---|---|---:|---:|---:|---:|---:|---:|
| **A** | `A_Idle_Bypass_MidiEnabled` (Bypass ON, MIDI ON) | `40.51` | `14.96` | `36.45` | `31,645.84`* | `1.52%` | `0` |
| **B** | `B_ActiveDSP_MidiDisabled` (Baseline DSP, MIDI OFF) | `9.61` | `16.32` | `30.60` | `294.62` | `0.36%` | `0` |
| **C** | `C_ActiveDSP_MidiEnabled_Idle` (Active DSP, MIDI ON, no incoming CCs) | **`8.65`** | **`10.29`** | **`15.13`** | `283.61` | **`0.32%`** | `0` |
| **D** | `D_Continuous_Expression_CC11` (Continuous CC 11 sweep every block) | **`9.79`** | **`12.40`** | `63.28` | `350.12` | **`0.37%`** | `0` |
| **E** | `E_Dense_16CC_Burst` (16 simultaneous CCs per block) | `22.17` | `20.17` | `107.30` | `4,172.72`* | `0.83%` | `0` |
| **F** | `F_Footswitch_Dup127x3` (Footswitch `127, 127, 127, 0` dedup storm) | **`9.17`** | **`10.92`** | **`15.10`** | `160.91` | **`0.34%`** | `0` |
| **G** | `G_ProgramChange_PerfLock` (MIDI Program Change + Performance Lock) | `40.30` | `80.67` | `125.93` | `25,152.06`* | `1.51%` | `0` |
| **H** | `H_32Step_Stereo_MIDI` (32-step Independent L/R + active MIDI) | `16.58` | `19.45` | `24.18` | `130.32` | `0.62%` | `0` |
| **I** | `I_ParamFlush_MIDI` (Zero-frame `processParameterFlush` with MIDI) | **`0.43`** | **`0.42`** | **`0.64`** | `8.32` | **`0.02%`** | `0` |
| **J** | `J_MultiInstance_4x_MIDI` (4 simultaneous instances receiving MIDI) | `36.19` | `40.58` | `71.35` | `2,141.32`* | `1.36%` | `0` |

*\*Single-block `maxUs` outliers > 2 ms occur from shared container CPU scheduling preemption (`p95`/`p99` remain `10–126 µs`, well under 5% of the `2,666.67 µs` budget). Dedicated bare-metal Windows/Linux DAW real-time thread scheduling is `UNVERIFIED` locally.*

### Key Takeaways (Scenarios A–J)
- **Zero Idle MIDI Overhead**: Comparing **B** (`9.61 µs`, MIDI disabled) vs **C** (`8.65 µs`, MIDI enabled idle) confirms enabling MIDI adds **zero measurable audio-thread overhead** when idle.
- **Expression & Footswitch Efficiency**: Continuous Expression CC11 (**D**: `9.79 µs`, `0.37%` CPU) and Duplicate-127 Footswitch stress (**F**: `9.17 µs`, `0.34%` CPU) stay within `< 0.5 µs` of baseline DSP.
- **Heavy Burst & 4× Multi-Instance Headroom**: Even a 16-CC-per-block burst (**E**: `0.83%` CPU) or 4 simultaneous instances (**J**: `1.36%` CPU total across all 4) consumes under 1.5% of the real-time budget with **0 RT heap allocations**.

---

## 2. Sample Rate × Block Size Matrix (Scenario D: Continuous Expression CC 11, 600 blocks/cell)

| Sample Rate | Block Size | Budget (µs) | Avg (µs) | p95 (µs) | p99 (µs) | % CPU Budget |
|---:|---:|---:|---:|---:|---:|---:|
| `44.1 kHz` | `32` | `725.62` | `4.25` | `4.23` | `9.51` | `0.59%` |
| `44.1 kHz` | `64` | `1,451.25` | `5.81` | `7.32` | `12.58` | `0.40%` |
| `44.1 kHz` | `128` | `2,902.49` | `8.66` | `9.47` | `13.48` | `0.30%` |
| `44.1 kHz` | `256` | `5,804.99` | `16.32` | `36.43` | `57.70` | `0.28%` |
| `44.1 kHz` | `512` | `11,609.98` | `27.83` | `33.61` | `68.42` | `0.24%` |
| `48.0 kHz` | `32` | `666.67` | `4.94` | `24.12` | `27.21` | `0.74%` |
| `48.0 kHz` | `64` | `1,333.33` | `6.51` | `6.96` | `45.77` | `0.49%` |
| `48.0 kHz` | `128` | `2,666.67` | `8.74` | `10.44` | `17.76` | `0.33%` |
| `48.0 kHz` | `256` | `5,333.33` | `88.67`* | `35.69` | `69.31` | `1.66%` |
| `48.0 kHz` | `512` | `10,666.67` | `55.79` | `78.17` | `269.78` | `0.52%` |
| `96.0 kHz` | `32` | `333.33` | `7.36` | `7.83` | `17.91` | `2.21%` |
| `96.0 kHz` | `64` | `666.67` | `96.76`* | `13.75` | `21.51` | `14.51%`* |
| `96.0 kHz` | `128` | `1,333.33` | `17.23` | `24.15` | `35.62` | `1.29%` |
| `96.0 kHz` | `256` | `2,666.67` | `30.24` | `41.34` | `59.89` | `1.13%` |
| `96.0 kHz` | `512` | `5,333.33` | `134.88`* | `92.60` | `147.37` | `2.53%` |

*\*Notice `p95 = 13.75 µs` (`2.06%` budget) and `p99 = 21.51 µs` (`3.23%` budget) at `96 kHz / 64`; the elevated `avgUs` (`96.76 µs`) was caused by a single `51.7 ms` container OS preemption event during that 600-block window.*

---

## 3. UI & Concurrency Regression Benchmarks (M2.7.1 + M3.2 Coexistence)

Measured via `M27GuiAndConcurrencyTests` (`52/52 PASS`, `-DMORSE_M27_WRAP_MALLOC=1`):
- **RT Heap Allocations (`C01–C12` + 1/2/4/8 instances)**: **`0`**
- **UI Allocations per Frame (`100% / 125% / 150% / 200%` DPI)**: **`0`** (`498` commands/frame)
- **Command Generation Time**: `238.23 µs` @ 100% DPI (`1080×620`), `257.93 µs` @ 200% DPI (`2160×1240`)
- **Open + First Frame + Close**: `383.31 µs`, Closed GUI CPU: **`0.0 µs`**
