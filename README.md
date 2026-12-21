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

See [`docs/M1_RESULTS.md`](docs/M1_RESULTS.md) for M1 results, [`docs/M1_5_RESULTS.md`](docs/M1_5_RESULTS.md) for the M1.5 optimization lab, and [`docs/M2_RESULTS.md`](docs/M2_RESULTS.md) for the M2 native plugin foundation verdict.

## M2 — Native Audio Plugin Foundation & Experimental VST3 (`plugin/`)

M2 builds a host-agnostic native audio plugin engine (`plugin/common/`) and experimental Steinberg VST3 wrapper (`plugin/vst3/`, `MORSE` v`0.2.0`) directly on top of the **real GeaStack-generated C++20 DSP** (`morse_c_api.h` v2 with unbounded opaque `MorseInstance*` handles — zero Node.js runtime dependency, zero manual DSP reimplementation):

- **Canonical Single Source of Truth**: `src/dsp/` generates `native/generated/` via `@geastack/compiler@1.0.101`, and `src/presets/factoryPresets.ts` auto-generates `plugin/common/MorseFactoryPresets.h` (verified in CI via `npm run m2:presets:check`).
- **Real-Time Safety & Concurrency**: Verified `0` RT allocations / `0` RT deallocations across all 11 DSP RT phases (`morse_native_alloc_trace` + negative self-test) and 400 full plugin host blocks (`V25`), `18/18` concurrency scenarios (`C01–C18`, up to 64 instances across 8 threads), `9/9` buffer/mono/chunking/denormal suites (`BS01–BS09`), and **122× smaller 1-instance heap** under `-DGEA_RUNTIME_COMPACT_ALLOCATION=1` with full multithreading preserved.
- **Four-Layer Bit-Exact Parity**: `69/69` Layer A & B `BIT_EXACT` (`0.000e+0` 10-min drift), `16/16` Layer C `BIT_EXACT` (standalone vs `MorsePluginEngine`), and `5/5` Layer D `BIT_EXACT` (host-simulated blocks, mono, mid-block automation, continuous Host Sync, bypass).
- **Plugin Features**: 19 stable numeric parameters (`100..118`), DAW Host Sync (exact alternating swing, odd lengths, A/B chains, seek, loop, negative PPQ pre-roll, continuity guard, stop passthrough), zero-alloc sample-accurate automation (`256` events/block), versioned `MRSE` binary state with CRC-32, and Web MORSE JSON preset round-trip.

```bash
npm run m2:presets:check  # Verify plugin/common/MorseFactoryPresets.h matches canonical TS
npm run native:generate   # Transpile canonical src/dsp/ -> native/generated/ (C++20)
npm run m2:build:compact  # Build compact-allocation release binaries (recommended plugin default)
npm run m2:alloc:check    # Run hard RT allocation regression gate + negative fixture
npm run m2:concurrency    # Run 18-scenario multi-instance/multi-thread concurrency suite (C01-C18)
npm run m2:buffer-safety  # Run mono, in-place, chunking, denormal & SR matrix suite (BS01-BS09)
npm run m2:plugin:test    # Run 25-scenario plugin host simulation, Layer C/D parity & 0-alloc RT (V01-V25)
npm run m2:benchmark      # Run 5-round M2.3 plugin & C ABI scaling benchmarks
```

**Honest Current Limitations (M2)**:
- Compiled `MORSE.vst3` bundles (Linux GCC/Clang, Windows MSVC), Steinberg `validator` execution, real desktop DAW host testing, and full GeaStack-linked ASan/UBSan/TSan/LSan runs are wired in `.github/workflows/plugin.yml` and `.github/workflows/sanitizers.yml` and remain **`UNVERIFIED`** in this local container (which lacks CMake, Clang, Steinberg VST3 SDK, and 16 GiB RAM/time budget for full 11-TU sanitizer builds). Pure-C++ plugin common modules (`MorseHostSync`, `MorseAutomation`, `MorsePluginState`, `MorseAtomicSnapshot`, `MorseParameterDefinitions`) passed both ASan+UBSan and TSan locally with zero warnings.
- See [`docs/M2_BUILD.md`](docs/M2_BUILD.md), [`docs/M2_VST3.md`](docs/M2_VST3.md), [`docs/M2_BENCHMARKS.md`](docs/M2_BENCHMARKS.md), and [`docs/M2_RESULTS.md`](docs/M2_RESULTS.md) for complete documentation.


