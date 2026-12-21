# M2 Real-Time Validation — Allocations, Buffer Safety & Parity

## 1. Hard Real-Time Allocation Audit
Measured with GNU linker wrapping (`-Wl,--wrap=malloc/calloc/realloc/free`) under hard failure gates (`--fail-on-rt-allocation --fail-on-rt-deallocation --fail-on-trace-overflow`):

| Target / Config | RT Phases / Blocks | RT Allocs | RT Deallocs | RT Bytes | Overflow | Negative Fixture | Verdict |
|---|---|---:|---:|---:|---:|---|---|
| `morse_native_alloc_trace` (`release`) | 11 RT phases | **0** | **0** | **0** | 0 | 3/3 PASS | **PASS** |
| `morse_native_alloc_trace` (`release-compact`) | 11 RT phases | **0** | **0** | **0** | 0 | 3/3 PASS | **PASS** |
| `morse_native_concurrency_test` (`release` & `compact`) | 18 scenarios (up to 64 inst) | **0** | **0** | — | — | — | **PASS** |
| `morse_plugin_host_tests` V25 (`release` & `compact`) | 400 full plugin blocks (Host Sync + automation + UI + seek + loop + pre-roll + telemetry) | **0** | **0** | — | — | — | **PASS** |

Lifecycle phases (`INIT`, `CONFIG`, `DESTROY`) are tracked separately from RT audio callbacks.

## 2. Memory Profile & Lifecycle Retention (`1..64` Instances + `100` Cycles)
| Metric | `release` (Default Pool) | `release-compact` (`COMPACT_ALLOCATION=1`) | Improvement |
|---|---:|---:|---:|
| Post-`morse_runtime_init()` live heap | `3,826,615 B` | **`17,335 B`** | **221× smaller** |
| 1 active instance live heap | `4,866,146 B` | **`39,826 B`** | **122× smaller** |
| Marginal heap per instance | `+22,491 B` | **`+22,491 B`** | Identical |
| 64 active instances RSS | `16,272 KB` | **`12,652 KB`** | `-22.2%` |
| Retained after destroying all 64 instances | `6,035,453 B` | **`30,717 B`** | **196× smaller** |
| Net heap growth across 100 create/destroy cycles | **`0 B`** (`6,037,051 -> 6,037,051`) | **`0 B`** (`32,315 -> 32,315`) | **Zero leak** |

## 3. Buffer, Mono, Chunking & Denormal Safety (`BS01–BS09`)
Executed via `morse_native_buffer_safety_test` (`release`): **9/9 PASS**:
- `BS01`: Zero-frame & negative-frame calls safe no-ops.
- `BS02`: Null pointer guards (`handle`, `in_l`, `out_l`).
- `BS03`: Mono-to-mono (`in_r == NULL, out_r == NULL`) finite & stable.
- `BS04`: Mono-to-stereo (`in_r == NULL, out_r != NULL`) bit-exact with duplicated stereo input across all 4 stereo modes (`linked`, `offset`, `inverse`, `independent`).
- `BS05`: In-place processing (`in_l == out_l`, `in_r == out_r`) **0 bit mismatches** vs out-of-place.
- `BS06`: Arbitrary chunking (`1..8192` frames, including sizes > `max_block_frames`) **0 bit mismatches**.
- `BS07`: Unaligned float pointer offsets (`+1`, `+2`, `+3` floats) bit-exact.
- `BS08`: NaN, `+Inf`, `-Inf`, and subnormal (`1e-38f`) inputs sanitized with `ScopedDenormalGuard` (FTZ/DAZ restored cleanly).
- `BS09`: **120** sample-rate × block-size combinations (`8` SRs `22050..192000 Hz` × `15` block sizes `0,1..8192`) + `0`-sample impulse latency verification.

## 4. Four-Layer Parity Summary
| Layer | Description | Result | Max Abs Diff | Bit Mismatches |
|---|---|---|---:|---:|
| **Layer A** | Canonical TS (`MorseProcessor`) vs Native C ABI v2 (`69` scenarios, `4,480,926` frames) | **69/69 BIT_EXACT** | `0.000e+0` | `0` |
| **Layer B** | Browser-equivalent Float32 boundary (`69` scenarios) | **69/69 BIT_EXACT** | `0.000e+0` | `0` |
| **10-Min Drift** | `28,800,000` samples @ 48 kHz continuous clock check | **PASS** | `0.000e+0` | `0` |
| **Layer C** | Standalone C ABI v2 vs `MorsePluginEngine` (`16` factory presets, V23) | **16/16 BIT_EXACT** | `0.000e+0` | `0` |
| **Layer D** | Host-simulated plugin (variable blocks, mono, mid-block automation, continuous Host Sync, bypass, V24) | **5/5 BIT_EXACT** | `0.000e+0` | `0` |
