# MORSE Parity Report (QUICK / release / gcc_perfile_O3)

- Generated: 2026-12-21T15:04:08.711Z
- Layer A (Current TS vs Current C++): **29** scenarios (29 BIT_EXACT, 0 PASS_WITHIN_TOL, 0 FAIL)
- Total stereo frames compared: **695,490** (1,390,980 Float32 samples)
- Layer A worst maxAbsError: `0.000e+0` (limit `0.00001`), worst rmsError: `0.000e+0` (limit `0.000001`)
- Layer B (Current C++ vs Immutable M1 Baseline): **26** checked (26 BIT_EXACT, 0 PASS_WITHIN_TOL, 0 FAIL) | worstMaxAbs=`0.000e+0` worstRms=`0.000e+0`

| ID | Scenario | SR | Frames | Layer A | MaxAbs | RMS | Layer B (vs M1) |
|---|---|---:|---:|---|---:|---:|---|
| P00 | Section 1 PoC (120 BPM, 1/16, len=4, gate=75%, att/rel=1ms, tie 0->1, DC=1, 12000 samples) | 48000 | 12000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P01 | Adjacent untied steps (Gate 75%, silence gap) | 48000 | 12000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P02 | Circular all-tied 4-step pattern across 3 loops | 48000 | 36000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P03 | All steps muted (Depth 100%, Mix 100%) | 48000 | 8192 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P04 | Depth 0% unity passthrough with output gain 0 dB | 48000 | 8192 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P05 | Envelope shape: linear (long attack/release + accents) | 48000 | 24000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P08 | Envelope shape: optical (long attack/release + accents) | 48000 | 24000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P09 | Ratchets x2/x3/x4 with per-step gateOverride | 48000 | 24000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P10 | Stereo mode: offset (offset=3) | 48000 | 24000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P11 | Stereo mode: inverse | 48000 | 24000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P12 | Stereo mode: independent | 48000 | 24000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P14 | Odd 7-step pattern with 66.67% triplet swing | 48000 | 32000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P17 | Chain mode AB with mid-chain parameter automation | 48000 | 48000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P20 | Chain mode ABBA with mid-chain parameter automation | 48000 | 48000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P21 | Quantized bank switch at cycle boundary + immediate bank switch | 48000 | 48000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P22 | Transport lifecycle (Play/Pause/Restart/Stop/Panic/ReleasePanic) | 48000 | 32000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P23 | Live BPM change, live step edit, and smooth Bypass toggle | 48000 | 32000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P24_9 | Division 1/16T @ 123.4 BPM | 48000 | 16384 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P24_12 | Division 1/8D @ 123.4 BPM | 48000 | 16384 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P27 | Non-integer BPM 123.4 (1/16T, 7-step, swing 57%) | 48000 | 24000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P30 | Sample rate 44100 Hz (123.4 BPM, 1/16T, independent stereo) | 44100 | 22050 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P32 | Sample rate 96000 Hz (123.4 BPM, 1/16T, independent stereo) | 96000 | 48000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P34 | Irregular prime block sizes (16, 127, 257) | 48000 | 12000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P36 | Variable mixed block sizes (1, 7, 32, 127, 64, 257, 512, 13) | 48000 | 12000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P37 | NaN / +Inf / -Inf input sanitization parity | 48000 | 4096 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P38_01 | Factory Preset 01: 01. CLASSIC CHOP (2 cycles) | 48000 | 24000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | PARTIAL_LENGTH |
| P38_03 | Factory Preset 03: 03. MORSE CODE (2 cycles) | 48000 | 24000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | PARTIAL_LENGTH |
| P38_16 | Factory Preset 16: 16. FRACTURED GLASS (2 cycles) | 48000 | 24000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | PARTIAL_LENGTH |
| P39 | Unsnapped parameter smoothers ramp parity from sample 0 | 48000 | 8192 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
