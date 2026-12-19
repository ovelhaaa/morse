# MORSE DSP Technical Specification

The MORSE DSP kernel (`src/dsp/`) is completely decoupled from React, DOM APIs, and Web Audio nodes so that every mathematical routine can be translated directly to C++17 / VST3 or compiled to WebAssembly.

## 1. Sample-Accurate Clock (`src/dsp/Clock.ts`)

Timing is driven strictly by sample counting inside the `AudioWorkletProcessor`.

```text
quarterNoteSeconds = 60.0 / BPM
nominalStepSeconds = quarterNoteSeconds * divisionMultiplier
nominalStepSamples = nominalStepSeconds * sampleRate
```

### Division Multipliers (relative to `1/4 = 1.0`)

| Division | Straight | Triplet (`× 2/3`) | Dotted (`× 1.5`) |
| --- | --- | --- | --- |
| `1/1` | `4.0` | — | — |
| `1/2` | `2.0` | — | — |
| `1/4` | `1.0` | `0.6666667` | `1.5` |
| `1/8` | `0.5` | `0.3333333` | `0.75` |
| `1/16` | `0.25` | `0.1666667` | `0.375` |
| `1/32` | `0.125` | `0.0833333` | — |
| `1/64` | `0.0625` | — | — |

### Zero-Drift Accumulation & Live Tempo Changes

- `stepSampleCursor` (IEEE-754 float64) increments by exactly `1.0` per sample.
- When `stepSampleCursor >= currentStepDurationSamples`, the exact remainder (`stepSampleCursor -= currentStepDurationSamples`) carries over into the next step, eliminating cumulative rounding drift across arbitrary sample rates (44.1 kHz, 48 kHz, 96 kHz) and fractional divisions (triplets).
- When BPM, division, length, or swing changes mid-step, `stepSampleCursor` is proportionally rescaled (`phase * newStepDurationSamples`) to preserve musical phase without restarting the pattern.

### Swing Formula

For `swing ∈ [0.50, 0.75]` (`0.50` = straight, `0.6667` ≈ triplet swing):

```text
firstStepDuration  = 2 * nominalDuration * swing
secondStepDuration = 2 * nominalDuration * (1 - swing)
```

Total pair duration (`first + second`) always equals `2 * nominalDuration`. In odd-length patterns, the final unpaired step retains its `nominalDuration`.

## 2. Envelope Mathematics (`src/dsp/Envelope.ts`)

For a single articulation slice of duration `sliceDur` (full step, or `stepDur / ratchet` for ratcheted steps):

```text
gateDur = sliceDur * gateFraction    (gateFraction ∈ [0.01, 1.0])
```

- Attack and Release fit strictly inside `gateDur`.
- If `attackSec + releaseSec > gateDur`, both are scaled proportionally by `gateDur / (attackSec + releaseSec)` so silence windows are never involuntarily overwritten by long release times.
- **Gate = 100% behavior**: For untied consecutive active steps at `Gate = 100%`, `gateDur === sliceDur`, producing zero artificial silence while still executing the configured Attack/Release re-articulation at step edges. Use **Tie** for completely seamless continuity with zero boundary modulation.

### Curve Shapes (`t ∈ [0, 1]`)

- **Linear**: Attack `f(t) = t`, Release `g(t) = 1 - t`
- **Smooth** (raised half-cosine): Attack `0.5 * (1 - cos(πt))`, Release `0.5 * (1 + cos(πt))`
- **Exponential** (`k = 4.5`, exact endpoints):
  - Attack: `(1 - exp(-k * t)) / (1 - exp(-k))`
  - Release: `(exp(-k * t) - exp(-k)) / (1 - exp(-k))`
- **Optical** (asymmetric smooth opto-inspired response, not a physical circuit claim):
  - Attack: `(0.5 * (1 - cos(πt)))^0.72`
  - Release: `((1 - t)^2 * (3 - 2(1 - t)))^1.45`

## 3. Gain Application & Parameter Smoothing (`src/dsp/MorseProcessor.ts`)

```text
envelopeGain = (1 - depth) + depth * envelope
wet          = input * envelopeGain
processed    = ((1 - mix) * input + mix * wet) * outputGain
output       = (1 - activeMix) * input + activeMix * processed
```

- Linear dry/wet interpolation is strictly used because dry and wet signals are phase-correlated.
- `depth`, `mix`, `outputGain`, `activeMix` (bypass/transport), and `panicGain` are smoothed per sample via one-pole exponential smoothers (`GainSmoother`) to prevent clicks.
- No hidden limiter, compressor, or waveshaper is inserted in the audio path.
- Every input and output sample is checked against `NaN`/`Infinity`.

## 4. C++ / VST3 / WebAssembly Porting Notes

- `PackedPattern` uses fixed-size contiguous arrays (`32` elements: `uint8_t[32]` and `float[32]`), mapping 1:1 to a stack/struct POD in C++.
- `MorseProcessor::processBlock` performs zero dynamic allocations, zero closures, and zero string operations inside the sample loop.
- Replace `AudioWorkletProcessor.port.onmessage` with lock-free SPSC queues (e.g., atomics or `moodycamel::ReaderWriterQueue`) in a VST3 `AudioEffect::process()`.
- Wire VST3 host `ProcessContext::projectTimeMusic` into `Clock::setExternalQuarterNotePosition()` when syncing to a DAW transport.
