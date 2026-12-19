# MORSE Application Architecture

## Directory Structure

```text
src/
  dsp/                 # Pure, zero-DOM, C++/WASM-portable DSP engine
    DspTypes.ts        # Fixed-size typed arrays, enums, math helpers
    Clock.ts           # Sample-accurate phase accumulator & swing
    Envelope.ts        # Pure envelope shapes & cycle curve renderer
    GainSmoother.ts    # One-pole click-free parameter smoothing
    PatternEngine.ts   # Tie rules, shift, reverse, Bjorklund, randomizer
    StereoEngine.ts    # Linked, Offset, Inverse, Independent modes
    Sequencer.ts       # Dual-bank A/B sequencer & pattern chaining
    MorseProcessor.ts  # Full stereo block processor + metering + scope

  worklets/
    morse.worklet.ts   # AudioWorkletProcessor wrapper bundled via Vite ?worker&url

  audio/               # Web Audio API orchestration (main thread)
    AudioEngine.ts     # Singleton-safe engine managing AudioContext & Worklet
    AudioRouting.ts    # Click-free source selector & safety mute stage
    DemoSynth.ts       # 4-timbre polyphonic Web Audio chord synth
    AudioFilePlayer.ts # decodeAudioData player with native loop & seek
    AudioInput.ts      # getUserMedia input with feedback-safe monitoring

  state/
    parameters.ts      # Defaults, log knob mapping, strict sanitization
    pattern.ts         # Dual-bank state helpers & concise preset notation
    persistence.ts     # Versioned JSON import/export & localStorage state

  presets/
    factoryPresets.ts  # 16 curated musical factory presets

  components/          # Vintage industrial hardware UI components
    MorseLogo.tsx
    Transport.tsx
    PresetBrowser.tsx
    AudioSourcePanel.tsx
    EnvelopeDisplay.tsx
    MainSequencer.tsx
    StepCell.tsx
    TieConnector.tsx
    RotaryKnob.tsx
    StereoPanel.tsx
    PatternPanel.tsx
    LevelMeter.tsx
    SettingsPanel.tsx

  utils/
    tapTempo.ts        # Median-filtered outlier-resistant Tap Tempo

  tests/
    dsp.test.ts        # Vitest automated verification suite (Tests 1–17)
```

## Real-Time Audio Signal Graph

```text
[DemoSynth] ──┐
[FilePlayer] ─┼─► [AudioRouting (Smooth Source Gates)] ─► [Input Gain]
[LiveInput] ──┘                                                │
                                                               ▼
                  [AudioDestination] ◄─ [Safety Mute] ◄─ [MORSE AudioWorklet]
                                                          ├─ Input Peak/RMS
                                                          ├─ Rhythmic Envelope DSP
                                                          ├─ Output Gain
                                                          └─ Output Peak/RMS + Scope
```

## Thread Communication

- **Main Thread → AudioWorklet**: Compact message payloads only on discrete user edits (`params`, `pattern`, `transport`, `selectBank`, `panic`). Never per-sample or timer-polled.
- **AudioWorklet → Main Thread**: Sample-counted telemetry snapshot emitted at ~30 Hz (`Math.round(sampleRate / 30)` samples) carrying exact `stepIndex`, `cycleProgress`, `playingBank`, `pendingBank`, `cycleCount`, stereo Peak/RMS levels, and a 128-sample decimated waveform snapshot.
- **UI Rendering**: `EnvelopeDisplay` and `LevelMeter` read the telemetry ref inside `requestAnimationFrame` without triggering unnecessary full-tree React re-renders.
