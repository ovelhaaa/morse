# MORSE — Rhythmic Tremolo

**MORSE** is a real-time programmable rhythmic amplitude sequencer and studio tremolo processor running directly in the browser via a sample-accurate **Web Audio API `AudioWorkletProcessor`**. Designed as a functional DSP laboratory toward a future **VST3** audio plugin and embedded hardware implementation, MORSE turns continuous audio signals (synthesizers, guitars, pads, loops) into expressive rhythmic phrases using rests, ties, accents, ratchets, swing, and stereo modulation.

## Key Features

- **Sample-Accurate `AudioWorklet` DSP Core**: Pure TypeScript, zero-allocation audio processing loop with fixed-size typed arrays (`Float32Array`/`Uint8Array`), independent of React and the DOM.
- **Independent Step Continuity (Tie Engine)**: Connect consecutive active steps seamlessly across step and loop boundaries without releasing or re-attacking, including smooth level glides between differently accented tied steps.
- **1–32 Step Polymetric Sequencer**: 14 musical divisions (straight, triplets, dotted), odd step lengths, 5 edit modes (`GATE`, `TIE`, `LEVEL`, `REPEAT`, `LENGTH`), per-step gate override, `x1–x4` ratchets, 64-level Undo/Redo, and pattern transformations.
- **Exact Envelope Oscilloscope**: Real-time canvas visualization calculated from the exact same pure mathematical functions (`src/dsp/Envelope.ts`) as the AudioWorklet, with a toggleable real-time output audio waveform view.
- **4 Stereo Processing Modes**: `Linked`, `Offset` (circular 0–31 step shift), `Inverse` (complementary L/R envelopes applied before Depth), and `Independent` (separate L & R patterns with `L`, `R`, `BOTH`, `Copy`, and `Swap`).
- **Dual Pattern Banks (A / B) & Chaining**: Edit Bank B while Bank A plays, switch banks quantized to the next cycle boundary, or chain cycles (`A`, `B`, `AB`, `AABB`, `AAAB`, `ABBA`).
- **3 Real Audio Sources**: Internal 4-timbre polyphonic **Demo Synth** (with `HOLD` and clock-synced Auto Progression), **Audio File Player** (WAV/MP3/OGG drag-and-drop with waveform seek and native looping), and **Live Instrument/Mic Input** (`getUserMedia` with feedback-safe muted monitoring by default).
- **Generative Tools & Presets**: Bjorklund Euclidean rhythm generator, musical controlled randomizer, 16 distinct factory presets, BPM Lock, user preset storage, JSON single/bank import & export, and `localStorage` session persistence.

## Installation & Commands

```bash
# Install dependencies
npm install

# Run development server (port 3000)
npm run dev

# Run TypeScript strict type-check
npm run lint

# Run automated DSP & preset test suite (Vitest)
npm test

# Build production bundle (including compiled AudioWorklet)
npm run build
```

## Quick Start Guide

1. Keep **DEMO SYNTH** selected (default) and press **PLAY** (or `Space`). MORSE automatically engages the Demo Synth sustain (`Am7` Warm Pad) and slices it through the default `03. MORSE CODE` pattern.
2. Click any step cell to activate or mute it; drag horizontally in `GATE` mode to paint steps.
3. Click the narrow bridge connector between two active steps to **Tie** them into one unbroken phrase bar—listen to the smooth continuity versus separated staccato articulations.
4. Switch between `LEVEL`, `REPEAT` (`x1–x4` ratchets), and `LENGTH` (per-step gate override) modes, or right-click any step to open the Step Inspector.
5. Sculpt the feel with **ATTACK**, **GATE**, **RELEASE**, **SHAPE** (`Linear`, `Smooth`, `Exp`, `Optical`), **DEPTH**, **SWING**, and **STEREO** controls.
6. Switch source to **AUDIO FILE** to drop a WAV/MP3 loop, or **LIVE INPUT** (with headphones) to process guitar or hardware synths.

## Tie Rules (Ligaduras)

- Two active consecutive steps with `tieToNext = true` remain open across their boundary with **no Release** at step N and **no Attack** at step N+1.
- The closing Gate and Release are applied only to the final step of a tied group.
- If tied steps have different `level` values, MORSE smoothly glides between the levels without dipping to silence.
- Circular ties (`last step → step 1`) are supported. When all steps are active and tied circularly with equal levels, amplitude remains constant with zero periodic retriggering.
- Ties cannot cross muted steps. Muting a step removes dependent incoming/outgoing ties.
- Ratcheted steps (`ratchet > 1`) cannot participate in ties; setting ratchet `> 1` clears adjacent ties, and creating a tie normalizes involved steps to `ratchet = 1`.

## Clock & Envelope Formulas

See [`docs/DSP.md`](docs/DSP.md) for complete derivations of the sample-accurate clock accumulator, swing pairing equations, envelope curve shapes, dry/wet linear interpolation, and C++/WASM porting guide.

See [`docs/PRESET_FORMAT.md`](docs/PRESET_FORMAT.md) for the versioned JSON schema and validation rules.

See [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md) for the module graph, worklet messaging protocol, and AudioNode routing.

## Known Limitations

- **Browser Audio Unlock**: Per browser autoplay policies, Web Audio playback initializes on the first user gesture (e.g., pressing `PLAY`, `HOLD`, or loading audio).
- **Live Input in Iframes**: Embedded preview iframes may restrict `navigator.mediaDevices.getUserMedia`; when blocked, MORSE displays a clear diagnostic notice inside the Live Input panel.
- **External Clock Sync**: DAW/MIDI PPQ sync is not simulated in the browser; `Clock.setExternalQuarterNotePosition()` is prepared as the hook for future VST3/WASM host synchronization.

## Experimental Native DSP PoC (M1 — GeaStack)

MORSE includes an experimental, reproducible native C++20 verification pipeline investigating `@geastack/compiler@1.0.101` (`geatsc`) over the canonical TypeScript DSP (`src/dsp/`), without replacing the canonical TS implementation or changing the web app:

```bash
npm run test:dsp          # Canonical TS DSP tests (Vitest, 23 tests)
npm run native:generate   # Compile src/dsp/ -> native/generated/ via geatsc (no --dynamic-fallback)
npm run native:configure  # Configure CMake (or direct g++20 fallback)
npm run native:build      # Build C++20 C API + runner, parity, allocation, benchmark binaries
npm run native:test       # Run native C++20 lifecycle/isolation/stress tests
npm run parity:quick      # Run 29-scenario TS-vs-C++ parity suite
npm run parity:full       # Run full 69-scenario parity suite + 10-minute clock drift audit
npm run native:allocations # Run linker-wrapped dynamic heap allocation audit
npm run native:benchmark  # Run GeaStack vs manual C++20 reference benchmarks
npm run native:audit      # Run static codegen, precision, binary footprint & sanitizer audit
```

See [`docs/M1_RESULTS.md`](docs/M1_RESULTS.md) for the consolidated engineering verdict across desktop, VST3, WebAssembly, and embedded MCU targets (along with `docs/M1_BASELINE.md`, `docs/M1_GEASTACK.md`, `docs/M1_PARITY.md`, `docs/M1_REALTIME_AUDIT.md`, `docs/M1_BENCHMARKS.md`, and `docs/GEADSP_RESEARCH_NOTES.md`).

