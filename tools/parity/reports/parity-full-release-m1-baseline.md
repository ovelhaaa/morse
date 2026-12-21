# MORSE Parity Report (FULL / release / m1-baseline)

- Generated: 2026-12-20T23:51:57.190Z
- Layer A (Current TS vs Current C++): **69** scenarios (69 BIT_EXACT, 0 PASS_WITHIN_TOL, 0 FAIL)
- Total stereo frames compared: **4,480,926** (8,961,852 Float32 samples)
- Layer A worst maxAbsError: `0.000e+0` (limit `0.00001`), worst rmsError: `0.000e+0` (limit `0.000001`)
- Layer B (Current C++ vs Immutable M1 Baseline): **69** checked (69 BIT_EXACT, 0 PASS_WITHIN_TOL, 0 FAIL) | worstMaxAbs=`0.000e+0` worstRms=`0.000e+0`

| ID | Scenario | SR | Frames | Layer A | MaxAbs | RMS | Layer B (vs M1) |
|---|---|---:|---:|---|---:|---:|---|
| P00 | Section 1 PoC (120 BPM, 1/16, len=4, gate=75%, att/rel=1ms, tie 0->1, DC=1, 12000 samples) | 48000 | 12000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P01 | Adjacent untied steps (Gate 75%, silence gap) | 48000 | 12000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P02 | Circular all-tied 4-step pattern across 3 loops | 48000 | 36000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P03 | All steps muted (Depth 100%, Mix 100%) | 48000 | 8192 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P04 | Depth 0% unity passthrough with output gain 0 dB | 48000 | 8192 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P05 | Envelope shape: linear (long attack/release + accents) | 48000 | 24000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P06 | Envelope shape: smooth (long attack/release + accents) | 48000 | 24000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P07 | Envelope shape: exponential (long attack/release + accents) | 48000 | 24000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P08 | Envelope shape: optical (long attack/release + accents) | 48000 | 24000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P09 | Ratchets x2/x3/x4 with per-step gateOverride | 48000 | 24000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P10 | Stereo mode: offset (offset=3) | 48000 | 24000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P11 | Stereo mode: inverse | 48000 | 24000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P12 | Stereo mode: independent | 48000 | 24000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P13 | Mono-to-Stereo fold with Offset stereo modulation | 48000 | 16384 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P14 | Odd 7-step pattern with 66.67% triplet swing | 48000 | 32000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P15 | Chain mode A with mid-chain parameter automation | 48000 | 48000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P16 | Chain mode B with mid-chain parameter automation | 48000 | 48000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P17 | Chain mode AB with mid-chain parameter automation | 48000 | 48000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P18 | Chain mode AABB with mid-chain parameter automation | 48000 | 48000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P19 | Chain mode AAAB with mid-chain parameter automation | 48000 | 48000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P20 | Chain mode ABBA with mid-chain parameter automation | 48000 | 48000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P21 | Quantized bank switch at cycle boundary + immediate bank switch | 48000 | 48000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P22 | Transport lifecycle (Play/Pause/Restart/Stop/Panic/ReleasePanic) | 48000 | 32000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P23 | Live BPM change, live step edit, and smooth Bypass toggle | 48000 | 32000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P24_0 | Division 1/1 @ 123.4 BPM | 48000 | 16384 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P24_1 | Division 1/2 @ 123.4 BPM | 48000 | 16384 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P24_2 | Division 1/4 @ 123.4 BPM | 48000 | 16384 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P24_3 | Division 1/8 @ 123.4 BPM | 48000 | 16384 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P24_4 | Division 1/16 @ 123.4 BPM | 48000 | 16384 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P24_5 | Division 1/32 @ 123.4 BPM | 48000 | 16384 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P24_6 | Division 1/64 @ 123.4 BPM | 48000 | 16384 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P24_7 | Division 1/4T @ 123.4 BPM | 48000 | 16384 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P24_8 | Division 1/8T @ 123.4 BPM | 48000 | 16384 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P24_9 | Division 1/16T @ 123.4 BPM | 48000 | 16384 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P24_10 | Division 1/32T @ 123.4 BPM | 48000 | 16384 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P24_11 | Division 1/4D @ 123.4 BPM | 48000 | 16384 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P24_12 | Division 1/8D @ 123.4 BPM | 48000 | 16384 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P24_13 | Division 1/16D @ 123.4 BPM | 48000 | 16384 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P25 | Non-integer BPM 73.7 (1/16T, 7-step, swing 57%) | 48000 | 24000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P26 | Non-integer BPM 91.3 (1/16T, 7-step, swing 57%) | 48000 | 24000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P27 | Non-integer BPM 123.4 (1/16T, 7-step, swing 57%) | 48000 | 24000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P28 | Non-integer BPM 137.9 (1/16T, 7-step, swing 57%) | 48000 | 24000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P29 | Non-integer BPM 179.5 (1/16T, 7-step, swing 57%) | 48000 | 24000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P30 | Sample rate 44100 Hz (123.4 BPM, 1/16T, independent stereo) | 44100 | 22050 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P31 | Sample rate 48000 Hz (123.4 BPM, 1/16T, independent stereo) | 48000 | 24000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P32 | Sample rate 96000 Hz (123.4 BPM, 1/16T, independent stereo) | 96000 | 48000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P33 | Block size = 1 sample (per-sample invocation) | 48000 | 12000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P34 | Irregular prime block sizes (16, 127, 257) | 48000 | 12000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P35 | Power-of-two block sizes (32, 64, 256, 512, 1024) | 48000 | 12000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P36 | Variable mixed block sizes (1, 7, 32, 127, 64, 257, 512, 13) | 48000 | 12000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P37 | NaN / +Inf / -Inf input sanitization parity | 48000 | 4096 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P38_01 | Factory Preset 01: 01. CLASSIC CHOP (2 cycles) | 48000 | 192000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P38_02 | Factory Preset 02: 02. EIGHTH PULSE (2 cycles) | 48000 | 195255 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P38_03 | Factory Preset 03: 03. MORSE CODE (2 cycles) | 48000 | 188853 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P38_04 | Factory Preset 04: 04. BROKEN FUNK (2 cycles) | 48000 | 217359 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P38_05 | Factory Preset 05: 05. SPACE ROCK (2 cycles) | 48000 | 235103 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P38_06 | Factory Preset 06: 06. MOTORIK (2 cycles) | 48000 | 174546 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P38_07 | Factory Preset 07: 07. TRIPLET RIDE (2 cycles) | 48000 | 202106 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P38_08 | Factory Preset 08: 08. TAPE STUTTER (2 cycles) | 48000 | 182858 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P38_09 | Factory Preset 09: 09. SOFT OPTICAL (2 cycles) | 48000 | 250435 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P38_10 | Factory Preset 10: 10. SHOEGAZE (2 cycles) | 48000 | 411429 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P38_11 | Factory Preset 11: 11. STEREO RUNNER (2 cycles) | 48000 | 185807 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P38_12 | Factory Preset 12: 12. PING PONG (2 cycles) | 48000 | 192000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P38_13 | Factory Preset 13: 13. EUCLID FIVE (2 cycles) | 48000 | 180000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P38_14 | Factory Preset 14: 14. ODD SEVEN (2 cycles) | 48000 | 86897 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P38_15 | Factory Preset 15: 15. TECHNO GATE (2 cycles) | 48000 | 169412 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P38_16 | Factory Preset 16: 16. FRACTURED GLASS (2 cycles) | 48000 | 180000 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P39 | Unsnapped parameter smoothers ramp parity from sample 0 | 48000 | 8192 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |
| P40 | Extreme envelope bounds (0.1 ms att/rel, 1% & 100% gate, impulse train) | 48000 | 16384 | BIT_EXACT | 0.00e+0 | 0.00e+0 | BIT_EXACT |

## 10-Minute Clock Drift Audit (28,800,000 samples)
- Status: **PASS**
- Config: 48000 Hz, 123.4 BPM, 1/16T, length=7, swing=0.57
- Final step: TS=4, C++=4, Analytical=4
- Cycles: TS=1057, C++=1057, Analytical=1057
- TS vs C++ stepPhase diff: `0.000e+0`
- C++ vs independent analytical cycles diff: `0.000e+0`
