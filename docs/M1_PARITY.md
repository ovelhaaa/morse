# M1 Numerical Parity & Determinism Report (TypeScript vs GeaStack C++20)

## 1. Methodology & Non-Negotiable Tolerances
Every parity scenario is executed identically through:
1. **Canonical Reference**: `src/dsp/MorseProcessor.ts` running in Node.js v22 (V8 IEEE-754 float64 + Float32Array I/O).
2. **Native Candidate**: GeaStack-compiled C++20 (`native/build/<config>/bin/morse_native_parity`) built strictly **without `-ffast-math`** (`-fno-fast-math` enforced across `release`, `o2`, and `debug`).

Deterministic Float32 little-endian input signals (`tools/fixtures/signals.ts`: DC, stereo sines, asymmetric stereo, Xorshift32 PRNG noise, chirp, impulse train, and NaN/+Inf/-Inf stress buffers) and sample-timed event scripts (`PARAM`, `STEP`, `BANK`, `PLAY`, `PAUSE`, `STOP`, `RESET`, `RESTART`, `PANIC`, `RELEASE_PANIC`, `PROCESS`) are replayed identically by both engines.

**Hard Pass Criteria (never relaxed)**:
- `maxAbsError <= 1e-5`
- `rmsError <= 1e-6`
- Zero `NaN` or `Infinity` outputs
- Exact match on final `currentStep`, `cycleCount`, `playingBank`, `pendingBank`, `chainPosition`, `transportState`, and `|stepPhase_TS - stepPhase_CPP| <= 1e-9`

## 2. Executive Parity Summary

| Build Config | Compiler Flags | Suite | Scenarios | `BIT_EXACT` | `PASS_WITHIN_TOL` | `FAIL` | Stereo Frames Compared | Worst `maxAbsError` | Worst `rmsError` |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|
| **`release`** | `g++ 12.2 -std=c++20 -O3 -fno-fast-math` | **FULL** (`P00` + `P01..P40`) | **69** | **69** | 0 | 0 | **1,620,866** | **`0.00e+0`** | **`0.00e+0`** |
| **`release`** | `g++ 12.2 -std=c++20 -O3 -fno-fast-math` | QUICK | **29** | **29** | 0 | 0 | 557,498 | **`0.00e+0`** | **`0.00e+0`** |
| **`o2`** | `g++ 12.2 -std=c++20 -O2 -fno-fast-math` | QUICK | **29** | **29** | 0 | 0 | 557,498 | **`0.00e+0`** | **`0.00e+0`** |
| **`debug`** | `g++ 12.2 -std=c++20 -O0 -g -fno-fast-math` | QUICK | **29** | **29** | 0 | 0 | 557,498 | **`0.00e+0`** | **`0.00e+0`** |

**Total Float32 output samples compared in FULL Release**: `3,241,732` samples (`1,620,866` stereo frames) with **0 bitwise differences (`Uint32Array` equality = 100%)**.

## 3. Section 1 PoC Independent Reproduction (`P00`)
The external preliminary experiment (48 kHz, 120 BPM, `1/16`, length 4, gate 75%, attack 1 ms, release 1 ms, depth 100%, mix 100%, steps 1–2 active and tied, DC = 1.0, 12,000 samples) was independently reproduced inside this repository as scenario `P00`:
- **Result**: **`BIT_EXACT`** (`maxAbsError = 0.00e+0`, `rmsError = 0.00e+0`, `bitwiseDiffSamples = 0`, exact state match).

## 4. Full Scenario Coverage Matrix (`P00`–`P40`)
All 69 scenarios in `tools/parity/reports/parity-full-release.json` passed as **`BIT_EXACT`**:

| Category | Scenario IDs | Coverage Highlights | Result |
|---|---|---|---|
| Section 1 PoC & Ties | `P00`, `P01`, `P02` | Tied steps 0→1, untied silence gap, circular all-tied 4-step loop over 3 cycles | **3/3 `BIT_EXACT`** |
| Silence & Unity | `P03`, `P04` | All steps muted (strict 0.0), Depth 0% unity passthrough | **2/2 `BIT_EXACT`** |
| Envelope Shapes | `P05`–`P08` | `linear`, `smooth`, `exponential`, `optical` with long attack/release & accents | **4/4 `BIT_EXACT`** |
| Ratchets & Overrides | `P09`, `P40` | Ratchets `x2/x3/x4`, per-step `gateOverride`, extreme `0.1 ms` att/rel, 1% & 100% gate | **2/2 `BIT_EXACT`** |
| Stereo Engine | `P10`–`P13` | `offset` (+3), `inverse`, `independent` L/R, `monoToStereo` fold | **4/4 `BIT_EXACT`** |
| Odd Lengths & Swing | `P14` | 7-step odd pattern with 66.67% triplet swing | **1/1 `BIT_EXACT`** |
| A/B Chaining & Bank Switch | `P15`–`P21` | All 6 modes (`A`, `B`, `AB`, `AABB`, `AAAB`, `ABBA`) with mid-chain param automation + quantized/immediate bank switch | **7/7 `BIT_EXACT`** |
| Transport & Live Automation | `P22`, `P23`, `P39` | Play/Pause/Restart/Stop/Panic/ReleasePanic, live BPM & step edits, smooth Bypass crossfade, unsnapped startup ramps | **3/3 `BIT_EXACT`** |
| All 14 Musical Divisions | `P24_0`–`P24_13` | `1/1`, `1/2`, `1/4`, `1/8`, `1/16`, `1/32`, `1/64`, `1/4T..1/32T`, `1/4D..1/16D` @ 123.4 BPM | **14/14 `BIT_EXACT`** |
| Non-Integer BPMs | `P25`–`P29` | `73.7`, `91.3`, `123.4`, `137.9`, `179.5` BPM (`1/16T`, 7-step, 57% swing) | **5/5 `BIT_EXACT`** |
| Multi-Sample-Rate | `P30`–`P32` | `44,100 Hz`, `48,000 Hz`, `96,000 Hz` (independent stereo) | **3/3 `BIT_EXACT`** |
| Block-Size Invariance | `P33`–`P36` | `1`, `16`, `32`, `64`, `127`, `256`, `257`, `512`, `1024`, and variable `[1, 7, 32, 127, 64, 257, 512, 13]` | **4/4 `BIT_EXACT`** |
| NaN / Inf Resilience | `P37` | `NaN`, `+Infinity`, `-Infinity` input sanitization | **1/1 `BIT_EXACT`** |
| All 16 Factory Presets | `P38_01`–`P38_16` | Complete verification of all 16 factory presets (both A and B banks, L and R channels) | **16/16 `BIT_EXACT`** |

## 5. 10-Minute Long-Run Clock Drift Audit (28,800,000 Samples)
Tested under worst-case fractional timing: **48,000 Hz**, **123.4 BPM**, **`1/16T`**, **7 steps**, **57% swing**, **600 seconds (`28,800,000` stereo frames)** in 512-frame blocks:

| Metric | TypeScript (`Clock`) | GeaStack C++20 (`morse_native_parity`) | Difference |
|---|---:|---:|---:|
| Final `currentStep` | `4` | `4` | **`0`** |
| Final `cycleCount` | `1057` | `1057` | **`0`** |
| Final `stepPhase` | `0.8771929824572599` | `0.8771929824572599` | **`0.000e+0`** |
| Analytical Expected Cycles | `1057.714285714286` | `1057.714285714286` | **`0.000e+0`** |
| Execution Wall Time | `286.53 ms` (Clock only) | `16,436.87 ms` (Full DSP) | — |

## 6. Why Parity Is Bit-Exact (and Platform Caveats)
1. **Identical IEEE-754 `double` Arithmetic**: GeaStack lowers every TypeScript `number` scalar in `src/dsp/` to IEEE-754 `double` (`1,906` `double` occurrences across DSP units vs `127` `float` for `Float32Array` I/O boundaries) and wraps multiplications with `gea::float64Product(...)` while GCC runs with `-fno-fast-math`.
2. **glibc `libm` vs V8**: On x86_64 Linux, `Math.cos`, `Math.exp`, `Math.pow`, and `Math.sqrt` match glibc `libm` closely enough that after rounding to `Float32Array` output samples, **zero** ULP differences appeared across 3.24M samples.
3. **Cross-Platform Caveat**: On macOS (Apple `libSystem`), Windows (UCRT), or ARM/MCU libm implementations (`newlib`/`arm_math`), transcendental functions (`cos`, `exp`, `pow`) may differ by 1–2 ULPs in `double` (still well inside `1e-5` / `1e-6`, though not guaranteed `BIT_EXACT` across OS/arch).
4. **Native Runner Stress Tests (`morse_native_runner`)**: Passed 9/9 checks on both `release` and `debug` (Section 1 smoke, 2-instance isolation, 16-slot capacity enforcement, 50 create/process/telemetry/destroy lifecycle cycles, NaN/Inf mutations, null/zero-frame/double-destroy guards).
