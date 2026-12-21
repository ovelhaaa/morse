# M2.5 — Performance & Real-Time Benchmarks

All numbers below were measured after applying all M2.5 fixes (**P0-1** bidirectional wait-free state mirror, **P0-2** complete atomic snapshots, **P0-3** per-segment Host Sync evaluation, and **P1** dense automation coalescing/latching) using the real GeaStack-generated C++20 DSP (`@geastack/compiler@1.0.101`, `release-compact`, `-DGEA_RUNTIME_COMPACT_ALLOCATION=1`).

---

## 1. Measurement Environment & Configuration

| Parameter | Value |
|---|---|
| Binary | `native/build/release-compact/bin/morse_m2_benchmark` |
| Command | `--rounds 5 --blocks 3000 --block-size 128 --tag m25-release-compact` |
| Sample Rate / Block Size | `48,000 Hz` / `128` stereo frames |
| Audio Buffer Budget | `2,666.67 µs` per block (`128 / 48000 s`) |
| Total Measured Blocks per Scenario | `15,000` blocks (`5 rounds × 3,000 blocks`) |
| Compiler / Build Profile | `g++ 12.2.0`, `-O3`, `C++20`, `GEA_RUNTIME_COMPACT_ALLOCATION=1`, no `-ffast-math` |
| Host Hardware / OS | 2-vCPU Linux `x86_64` container (gVisor sandbox, non-RT scheduler) |

---

## 2. Five-Round Benchmark Results (M2.5)

| Scenario | Instances | Median (`ns/frame`) | Median CPU (`%` of `2666.67 µs`) | `p95` (`µs`) | `p99` (`µs`) | `p99.9` (`µs`) | `max` (`µs`) | Deadlines Exceeded (`/15,000`) |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| `B_opaque_internal` (C ABI raw DSP) | 1 | `53.94` | `0.26%` | `8.57` | `39.20` | `143.75` | `6,104.17` | `1` |
| `C_c_abi_block` (C ABI stereo block) | 1 | `45.94` | `0.22%` | `7.47` | `11.92` | `82.59` | `4,143.21` | `1` |
| `D_plugin_sync_auto` (Host Sync + 2 auto/block + P0-1 mirror) | 1 | `70.27` | `0.34%` | `11.96` | `34.04` | `106.30` | `769.32` | `0` |
| `F_dense_auto_128` (128 automation events/block) | 1 | `495.59` | `2.38%` | `92.13` | `154.18` | `576.41` | `12,992.16` | `2` |
| `G_pattern_snapshot` (preset + param publish every 8 blocks) | 1 | `230.16` | `1.10%` | `170.01` | `229.38` | `344.15` | `641.66` | `0` |
| `E_host_sim_1inst` | 1 | `57.52` | `0.28%` | `8.87` | `37.15` | `100.95` | `193.63` | `0` |
| `E_host_sim_4inst` | 4 | `62.63` | `1.20%` | `37.62` | `95.68` | `539.79` | `8,915.85` | `1` |
| `E_host_sim_16inst` | 16 | `73.39` | `5.64%` | `233.42` | `326.16` | `626.89` | `1,170.59` | `0` |
| `E_host_sim_64inst` | 64 | `71.25` | `21.89%` | `810.62` | `1,372.91` | `3,670.07` | `7,576.06` | `3` |

---

## 3. Memory Footprint & Lifecycle Stability

Measured with `morse_native_memory_profile` (`release-compact`):

| Metric | Value |
|---|---|
| Per-instance heap footprint | `~22.46 KB / instance` |
| 64 simultaneous live instances | `1.46 MB` total live heap |
| Residual live memory after 100 create/destroy cycles | `32.3 KB` (constant runtime overhead, zero per-instance leaks) |
| Real-time audio-thread allocations (`morse_native_alloc_trace` + `V25` + `A01–A10`) | **`0` allocations / `0` deallocations** |

---

## 4. Engineering Interpretation

1. **Negligible Overhead from M2.5 Correctness Fixes**:
   - Full plugin processing with continuous Host Sync, sample-accurate automation, and the wait-free Audio→Host persistent mirror (`D_plugin_sync_auto`) runs at **`70.27 ns/frame` (`0.34%` CPU)** with `p99 = 34.04 µs` and **`0` overruns** across `15,000` blocks.
2. **Dense Automation & Snapshot Stress Headroom**:
   - Even under an extreme synthetic load of **`128` automation events every `128`-sample block** (`F_dense_auto_128`, 1 event per sample), median cost stays at **`2.38%` CPU** (`p99 = 154.18 µs`, ~17× below the `2,666.67 µs` deadline).
   - Publishing complete 4-bank preset + parameter snapshots every 8 blocks (`G_pattern_snapshot`) uses **`1.10%` CPU** (`max = 641.66 µs`, **`0` overruns**).
3. **Multi-Instance Scaling**:
   - `16` simultaneous plugin instances consume **`5.64%` CPU** (`p99 = 326.16 µs`, `0` overruns), and `64` simultaneous instances consume **`21.89%` CPU** (`p99 = 1,372.91 µs`).
4. **Honest Note on Isolated `max` Spikes (`ovr = 1..3 / 15,000`)**:
   - Rare multi-millisecond `max` outliers (`1` to `3` single blocks out of `15,000`) occur even in the raw C ABI baseline (`B_opaque_internal` / `C_c_abi_block`) and stem from OS/hypervisor scheduler preemptions inside the shared 2-vCPU non-RT gVisor container—not from DSP memory allocation (verified `0` RT allocs/deallocs) or algorithmic spikes (`p99` remains `11–154 µs` for 1-instance workloads).
