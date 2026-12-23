# MORSE M3.0 — Canonical Rhythm Envelope Visualization (`v0.3.0 experimental`)

## 1. Design Goal: Truthful DSP Representation (Zero Decorative Waveforms)

Region C (`RHYTHM ENVELOPE`, `y = 268..364`, `1040×96 px`) renders the **exact musical amplitude modulation curve** applied by MORSE's DSP engine across one full pattern cycle (`ENVELOPE_CURVE_POINTS = 256` samples). It is **not** a decorative sine/square mockup — every musical articulation is faithfully reflected:

- **Active Steps & Levels**: Proportional vertical gain (`0.0..1.0`) including Accents (`1.00`) vs normal steps (`0.85`) and arbitrary custom levels (`0.10..1.00`).
- **Tie Bridges (Sustained Phrases)**: Connected steps remain open continuously across step boundaries with zero intermediate release/re-attack, including linear amplitude glides across differently accented tied steps and circular wrap ties (`last step -> step 1`).
- **Staccato & Per-Step Gate Overrides**: Narrowed gate duration (`25%` default staccato or custom `5%..100%` override) immediately sharpens the pulse width in the curve.
- **Ratchet (`x2 / x3 / x4`)**: Subdivides the step into crisp repeated sub-envelopes inside the step slice.
- **Envelope Shape (`Linear`, `Smooth`, `Exponential`, `Optical`)**, **Attack (`0.1–150 ms`)**, **Release (`0.1–250 ms`)**, **Global Gate (`5%–100%`)**, and **Depth (`0%–100%` floor elevation)**.
- **Swing (`50%–75%` DSP / `0%–100%` UI)**: Shifts both the curve's step durations and the background vertical step-grid lines proportionally.
- **Stereo Modes**:
  - `Linked`: Single safety-orange L/R curve (`#F36A21`) with translucent orange area fill (`CMD_FILL_POLYGON` + `CMD_STROKE_POLYLINE`).
  - `Offset`: Dual L (orange) + R (amber `#F2AD42`) curves with exact circular step shift (`+0..31`).
  - `Inverse`: Dual L (orange) + R (amber) with R inverted before Depth (`applyDepth(1 - env, depth)`).
  - `Independent`: Dual L (orange) + R (amber) independently computed from Bank's L and R step tables.
- **Bypass State**: Curve desaturates to neutral graphite/silver so bypassed processing is visually unmistakable at a glance.

---

## 2. Numerical Equivalence vs Canonical DSP (`U16` & `U17`)

`experiments/geastack-ui/src/core/MorseEnvelopePreview.ts` implements the exact mathematical formulation of `src/dsp/Envelope.ts::sampleCycleEnvelopeCurve()`, structured in flat typed arrays so GeaStack compiles it to zero-allocation native C++20.

Verified by Vitest `U16` and `U17` (`src/tests/m3-ui.test.ts`):
- Tested across all 4 shapes (`Linear`, `Smooth`, `Exponential`, `Optical`), Ties (including circular wrap), Staccato (`0.20`), Ratchets (`x2`, `x3`, `x4`), Swing (`65%`), Depth (`82%`), and Stereo modes (`Offset +4`, `Inverse`, `Independent`).
- **Measured error**: `maxAbsDiff < 1e-6` across all `256` curve points for both L and R channels.
- **Web TS vs Native GeaStack C++20 (`U24`)**: `maxAbsDiff < 1e-6` across all `256` points.

---

## 3. Caching & Zero-Recompute Playhead Invariant (`U18`)

The envelope curve is cached inside `MorseEnvelopePreviewCache` and invalidated **only** when a structural or shaping parameter changes (step edit, bank switch, preset load, Gate, Attack, Release, Depth, Shape, Swing, BPM, Division, Steps, Stereo Mode, Stereo Offset).

- **Live Playhead Updates (`updateTelemetry`)**: Move only the lightweight vertical playhead cursor (`2` vector commands: vertical line + top orange dot) without recomputing any of the 256 curve points.
- **Verified (`U18`)**: Across `200` consecutive playhead/telemetry updates and frame renders, `envelopeCache.computeCount` increased by **`0`**.
