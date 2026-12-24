# MORSE — Rhythmic Tremolo

**Experimental VST3 0.3.2.1** · [M3.2.1 Stabilization Results](docs/M3_2_1_RESULTS.md) · [Guia de Testes REAPER PT-BR](docs/M3_2_1_REAPER_TEST_GUIDE.md) · [Guia MIDI PT-BR](docs/MORSE_MIDI_PT_BR.md) · [Manual do Usuário PT-BR](docs/MORSE_MANUAL_PT_BR.md) · [REAPER Quickstart PT-BR](docs/REAPER_QUICKSTART_PT_BR.md)

**MORSE** is a real-time programmable rhythmic amplitude sequencer and studio tremolo processor running directly in the browser via a sample-accurate **Web Audio API `AudioWorkletProcessor`**. MORSE also runs as an experimental VST3 plugin on Windows and Linux. It turns continuous audio signals (synthesizers, guitars, pads, loops) into expressive rhythmic phrases using rests, ties, accents, ratchets, swing, and stereo modulation.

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

- See [`docs/M2_BUILD.md`](docs/M2_BUILD.md), [`docs/M2_VST3.md`](docs/M2_VST3.md), [`docs/M2_BENCHMARKS.md`](docs/M2_BENCHMARKS.md), and [`docs/M2_RESULTS.md`](docs/M2_RESULTS.md) for M2 documentation.

## M2.5 — Plugin Correctness & First DAW Build (`v0.2.5 experimental`)

M2.5 hardens the host-agnostic engine and VST3 wrapper (`MORSE` v`0.2.5 experimental`, generic DAW editor) on top of the exact canonical TypeScript DSP compiled via `@geastack/compiler@1.0.101`, and delivers the first Steinberg-validated `MORSE.vst3` binary on Linux `x86_64`:

- **Audit Fixes Verified (`73/73` `morse_plugin_host_tests`)**:
  - **P0-1**: Wait-free Audio→Host persistent state mirror (`TripleBuffer`), RT-safe zero-frame `processParameterFlush()`, and `internalBpm` isolation under `Host Sync` (`S01–S12` PASS).
  - **P0-2**: Atomic complete 19-parameter + 4-bank snapshots (`P01–P10` PASS, `16/16` presets `BIT_EXACT`).
  - **P0-3**: Sample-accurate per-segment sub-block `HostSyncTracker` (`H01–H16` PASS, `maxAudioDiff=0`, `0` bit mismatches).
  - **P1**: Zero-alloc dense automation coalescing, critical discrete-event prioritization, and deterministic final-value latching up to `4,096` events/block (`A01–A10` PASS, `0` RT allocs).
- **Verified Linux `x86_64` `MORSE.vst3` (Steinberg VST3 SDK `v3.7.12_build_20`)**:
  - Compiled in `Release` with `GEA_RUNTIME_COMPACT_ALLOCATION=1` and `SMTG_ENABLE_VSTGUI_SUPPORT OFF` (`MORSE.so` `2.55 MiB`, 4 std C/C++ libs only, zero GUI deps, `EditControllerEx1` + `IUnitInfo` 16-preset `ProgramList` + `IProcessContextRequirements`).
  - **Official Steinberg `validator`**: **`47 tests passed, 0 tests failed`**.
  - **Layer E Loaded Binary Test (`morse_vst3_layer_e_test`)**: **`[Layer E PASS]`** (`BIT_EXACT` audio, partial-chunk `IBStream`, P0-1 persistence, 0-frame flush, corrupt-stream guard).
  - **Performance**: `0.34%` median CPU (1 inst Host Sync + automation, `48 kHz / 128`), `~22.46 KB/instance`, `0` RT allocations across all `11/11` phases.
- **Honest Current Boundaries (M2.5)**:
  - **Windows `x64` (`clang-cl`)**: Configured in `native/CMakeLists.txt`, `plugin/CMakeLists.txt`, and `.github/workflows/plugin.yml` (`-G "Visual Studio 17 2022" -A x64 -T ClangCL`), **not built locally** (Linux-only environment) — awaits GitHub Actions `windows-latest` execution.
  - **Full GeaStack Sanitizers**: Pure-C++ `plugin/common/` passed ASan+UBSan+LSan and TSan (`30,000` iterations, `0` races) locally; full multi-TU GeaStack sanitizers are wired in `.github/workflows/sanitizers.yml`.
  - **DAW Auditory Tests**: Not executed in this headless environment — follow the 15-test manual guide in [`docs/M2_5_REAPER_TEST_GUIDE.md`](docs/M2_5_REAPER_TEST_GUIDE.md).
- **M2.5 Documentation**: [`M2_5_RESULTS.md`](docs/M2_5_RESULTS.md) · [`M2_5_VST3_BUILD.md`](docs/M2_5_VST3_BUILD.md) · [`M2_5_VALIDATION.md`](docs/M2_5_VALIDATION.md) · [`M2_5_BENCHMARKS.md`](docs/M2_5_BENCHMARKS.md) · [`M2_5_STATE_CORRECTNESS.md`](docs/M2_5_STATE_CORRECTNESS.md) · [`M2_5_HOST_SYNC.md`](docs/M2_5_HOST_SYNC.md) · [`M2_5_AUTOMATION.md`](docs/M2_5_AUTOMATION.md) · [`M2_5_REALTIME.md`](docs/M2_5_REALTIME.md) · [`M2_5_REAPER_TEST_GUIDE.md`](docs/M2_5_REAPER_TEST_GUIDE.md).

## M2.6 — VST3 Stabilization & GeaStack Native GUI Feasibility (`v0.2.6`)

M2.6 stabilizes the `MORSE.vst3` v`0.2.6` plugin across A/B bank selection, dense automation performance, Controller/Processor 16-preset synchronization, and Windows `x64` packaging, while executing an empirical feasibility study and working C++20/Web Mini Editor PoC (`experiments/geastack-ui/`) for GeaStack-compiled native plugin GUIs:

- **Part A — VST3 Stabilization (`85/85` `morse_plugin_host_tests` PASS, `0` RT allocs)**:
  - **A/B Bank UI Selection (`B01–B12`)**: Fixed `applyBankSelection` and Host Sync bank handoff so UI/parameter bank selection works immediately in Free-Run, Stopped, Chain, and Host Sync modes with zero lost edits or audio glitches.
  - **Dense Automation Queue**: Replaced per-event linear scans with O(1) per-parameter indexing + compact coalescing (`15.5×–19.4×` speedup, `3,747 µs → 227 µs` at `2,432` events/block, `0` RT allocs).
  - **16-Preset Controller / Processor Consistency**: `MorseController` and `MorseProcessor` synchronize `ProgramList` changes via `restartComponent(kParamValuesChanged)` and audio-thread `outputParameterChanges`, preserving customized states on `setComponentState` with `0` feedback loops.
  - **Windows `x64` Build & Packaging Hardening**: Normalized `geatsc` invocation (`process.execPath`), POSIX path handling, and `.github/workflows/plugin.yml` release artifacts (`MORSE-v0.2.6-Windows-x64.zip` and `MORSE-v0.2.6-Linux-x64.zip` + `.sha256`).
- **Part B — GeaStack Native GUI Feasibility (`experiments/geastack-ui/`, isolated behind `MORSE_ENABLE_EXPERIMENTAL_GUI=OFF`)**:
  - **Audit Verdict**: Architecture A (`@geastack/engine` + `@geastack/windows`/`@geastack/linux`) is **`NO-GO`** for VST3 due to process-wide singletons (`Document::instance()`), standalone event loops, and `GPL-3.0-only` target crates. Architecture B (`@geastack/compiler@1.0.101` Apache-2.0 only + `RenderCommandBuffer` + native rasterizer) is **`GO`**, and Architecture D (shared GeaStack-compiled TS UI logic + VSTGUI host view) is **`GO (Recommended M3 Path)`**.
  - **Working Shared Mini Editor PoC (`900×420`)**: Canonical TypeScript UI compiled cleanly by `geatsc` (`5,516/5,516` native carriers, `0` boxed, `0` refusals), rendering identically on Web Canvas 2D (`3/3` Vitest PASS) and a zero-dep C++20 RGBA8888 software rasterizer linked to `MorsePluginEngine` (`44.5–53.0 µs` command generation, `4.37 ms` raster @ 100% DPI, `0` allocs/frame, `BIT_EXACT` DSP coexistence).
  - **Verified Linux `x86_64` Binaries**: Stable `MORSE.vst3` v`0.2.6` (`MORSE_ENABLE_EXPERIMENTAL_GUI=OFF`, `2.59 MiB`) and Experimental GUI build (`MORSE_ENABLE_EXPERIMENTAL_GUI=ON`, `+285.1 KiB`) both pass Steinberg `validator` (`47/47 PASS, 0 FAIL`) and Layer E loaded-binary verification (`BIT_EXACT`, `maxDiff=0`).
- **Honest Unverified Items**: Windows `x64` CI build (`windows-latest`) and interactive desktop DAW listening/UI sessions (REAPER, Bitwig, Ableton, Cubase) remain `UNVERIFIED` in this Linux container environment.
- **M2.6 Documentation**: [`M2_6_RESULTS.md`](docs/M2_6_RESULTS.md) · [`M2_6_BASELINE.md`](docs/M2_6_BASELINE.md) · [`M2_6_CORRECTNESS.md`](docs/M2_6_CORRECTNESS.md) · [`M2_6_AUTOMATION_BENCHMARKS.md`](docs/M2_6_AUTOMATION_BENCHMARKS.md) · [`M2_6_WINDOWS_BUILD.md`](docs/M2_6_WINDOWS_BUILD.md) · [`M2_6_GEASTACK_GUI_RESEARCH.md`](docs/M2_6_GEASTACK_GUI_RESEARCH.md) · [`M2_6_GUI_ARCHITECTURE.md`](docs/M2_6_GUI_ARCHITECTURE.md) · [`M2_6_GUI_BENCHMARKS.md`](docs/M2_6_GUI_BENCHMARKS.md).

## M2.7 — Native Plugin Consolidation & VSTGUI Integration (`v0.2.7 experimental`)

M2.7 upgrades MORSE to **Steinberg VST3 SDK `v3.8.1_build_84` (MIT License)**, fixes Windows LF/CRLF preset determinism, completes canonical parameter/step bindings with non-RT Processor↔Controller `IMessage` sync, and replaces the M2.6 offscreen PoC with a **real, host-embedded native VSTGUI vector editor** compiled from canonical TypeScript via `@geastack/compiler@1.0.101` (zero `--dynamic-fallback`, zero JUCE, zero WebView/Electron, zero software bitmap blitting):

- **Windows LF/CRLF Fix & Licensing**: Added `.gitattributes`, `tools/geastack/text-normalize.mjs`, `THIRD_PARTY_NOTICES.md`, and 6 Vitest determinism tests (`39/39` Vitest PASS total).
- **Real Embedded Native VSTGUI Editor (`MORSE_GUI_BACKEND=VSTGUI`)**:
  - Canonical GeaPanel + MORSE TS UI (`experiments/geastack-ui/src/`) -> GeaStack C++20 (`8,891` lines, `102–113 µs` command generation @ 100%–200% DPI, `0` allocs/frame) -> pure vector `VSTGUI::CDrawContext` (`MorseVstguiRenderer`, `MorseVstguiView`, `MorseVstguiEditor`).
  - Partial dirty-region invalidation (`27.95%` playhead, `22.15%` knob, `42.32%` step), open-only 30 FPS timer (`0.0 µs` closed), proportional resize `675×315..1800×840`, and `IPlugViewContentScaleSupport` (`100%–200%` DPI).
  - Canonical bindings: Bank A/B strictly maps to `kParamPattern` (preserving `kParamChain`), Swing `0.50..0.75` ↔ `0..100%`, all 14 divisions, 1–32 steps (page 1/2), tie/staccato/Independent L-R via non-RT `IMessage`, consumable `UiEventQueue` (`0` hover edits, `0` feedback loops), and live DSP playhead + `effectiveBpm`.
- **Verified Linux `x86_64` Builds & Tests (`v3.8.1_build_84` MIT)**:
  - **Generic (`MORSE_GUI_BACKEND=NONE`)**: `2.2 MB`, 0 GUI runtime deps, strictly 3 exported symbols (`GetPluginFactory`, `ModuleEntry`, `ModuleExit`), Steinberg `validator` **47/47 PASS**, Layer E **PASS**.
  - **Native VSTGUI (`MORSE_GUI_BACKEND=VSTGUI`)**: `3.6 MB`, 0 `gtkmm`/`sqlite3` runtime deps, strictly 3 exported symbols, Steinberg `validator` **47/47 PASS**, Layer E **PASS**, `morse_plugin_host_tests` **85/85 PASS**, `morse_m27_gui_concurrency_tests` **40/40 PASS** (1/2/4/8 instances `BIT_EXACT diff=0`, `0` RT allocs, 100 open/close cycles), and real Xvfb X11 host-window embedding `morse_vstgui_host_window_test` **28/28 PASS** (including 4 real `XGetImage` PNGs at 100%/150%/200%, 100 real X11 open/close cycles with 0 leaked timers/FDs, and 4 concurrent X11 windows).
  - **Sanitizers**: ASan+UBSan and TSan passed locally on `PluginCommonSanitizerTest`, `AtomicTelemetryMailbox(effectiveBpm)`, `MorseUiMessages`, and `morse_rasterizer` (`0` errors, `0` races).
- **Four Independent CI Artifacts (`.github/workflows/plugin.yml`)**: `MORSE-v0.2.7-{Linux,Windows}-x64-{Generic,GUI}.zip` + `.sha256` (do not install Generic and GUI variants simultaneously).
- **Honest Unverified Items**: Windows `x64` CI runs (`windows-latest`), full GeaStack-linked ASan/TSan (`linux-sanitizers` 16 GB CI runner), and physical desktop REAPER DAW sessions remain `UNVERIFIED` in this headless 4 GB Linux container.
- **M2.7 Documentation**: [`M2_7_RESULTS.md`](docs/M2_7_RESULTS.md) · [`M2_7_BASELINE.md`](docs/M2_7_BASELINE.md) · [`M2_7_WINDOWS_FIX.md`](docs/M2_7_WINDOWS_FIX.md) · [`M2_7_SDK_MIGRATION.md`](docs/M2_7_SDK_MIGRATION.md) · [`M2_7_VSTGUI_INTEGRATION.md`](docs/M2_7_VSTGUI_INTEGRATION.md) · [`M2_7_PARAMETER_BINDINGS.md`](docs/M2_7_PARAMETER_BINDINGS.md) · [`M2_7_THREAD_SAFETY.md`](docs/M2_7_THREAD_SAFETY.md) · [`M2_7_GUI_BENCHMARKS.md`](docs/M2_7_GUI_BENCHMARKS.md) · [`REAPER_QUICKSTART.md`](docs/REAPER_QUICKSTART.md) · [`GEAPANEL_RESEARCH.md`](docs/GEAPANEL_RESEARCH.md).

## M2.7.1 — First Playable Windows Build (`v0.2.7.1 experimental`)

M2.7.1 eliminates the Windows CI `npx ENOENT` failure, hardens Windows `clang-cl` CMake/packaging, unifies canonical musical articulation rules across DSP, Web, and Native GeaStack UI, strengthens same-instance concurrency and tail-latency verification, and adds deterministic offline WAV demos and PT-BR/EN REAPER guides:

- **Windows Build & Clean Packaging**: Replaced all `npx` script/test invocations with `tools/geastack/run-tsx.mjs` (`process.execPath` + `--import tsx`), added `NOMINMAX`/`WIN32_LEAN_AND_MEAN`/`MORSE_ALLOC_NO_WRAP=1` guards, and updated `.github/workflows/plugin.yml` to build and package clean SHA-256-verified ZIPs (`MORSE-v0.2.7.1-{Windows,Linux}-x64-{GUI,Generic}.zip` + `MORSE-v0.2.7.1-Audio-Demos.zip`).
- **Canonical Articulation & Atomic Multi-Step Edits (`M01–M25`, `E01–E15`)**: Unified `Tie` vs `Staccato` (`gateOverride=0.25`), `Mute` property recovery, `Accent`, `Ratchet`, `16->17` cross-page Ties, and circular wrap across `src/dsp/PatternEngine.ts`, `experiments/geastack-ui/src/core/MorseArticulation.ts`, and `plugin/common/MorsePluginState.h`, delivered via single atomic `kMsgIdStepBatchEdit` `IMessage` + `IComponentHandler2::setDirty(true)`. Added Shift 4× fine-drag, double-click reset, right-click Ratchet, and clickable Tie bridges (`66/66` Vitest PASS, `4/4` native M01–M25 PASS, `3/3` native E01–E15 PASS, `69/69 BIT_EXACT` DSP parity).
- **Same-Instance Concurrency & 22× Live-Edit Speedup**: Added `C01–C12` same-instance concurrency stress (`52/52` PASS, `0` RT allocs, `0` non-finite samples across 1/2/4/8 instances, 44.1/48/96 kHz, variable blocks `32..512`, Host Sync, dense automation, state save/restore, open/close cycling) and audio-thread dirty-step diffing in `MorsePluginEngine::applyPatternsOnAudioThread` (Scenario C live GUI+audio `p50=7.34 µs`, `p99=16.61 µs`, `0.62%` audio budget @ `48 kHz / 128`, `0` RT allocs).
- **Offline WAV Demos & REAPER Guides**: Run `npm run demo:render` to generate 9 deterministic 48 kHz / 24-bit stereo WAVs (`dist-demos/01_Dry.wav`..`09_Ratchet.wav` + `manifest.json`, `0` clipping, Tie/Staccato RMS ratio `1.96×`). Follow [`docs/REAPER_QUICKSTART_PT_BR.md`](docs/REAPER_QUICKSTART_PT_BR.md) or [`docs/REAPER_QUICKSTART.md`](docs/REAPER_QUICKSTART.md) for desktop REAPER testing.
- **Honest Unverified Items**: Windows `x64` CI build (`windows-latest`), Linux VSTGUI `v0.2.7.1` bundle rebuild (local container lacks `cmake`/X11/Cairo dev headers), full GeaStack sanitizer CI run, and physical desktop REAPER sessions remain `UNVERIFIED` locally until executed on CI / desktop.
- **M2.7.1 Documentation**: [`M2_7_1_RESULTS.md`](docs/M2_7_1_RESULTS.md) · [`M2_7_1_BASELINE.md`](docs/M2_7_1_BASELINE.md) · [`M2_7_1_WINDOWS_BUILD.md`](docs/M2_7_1_WINDOWS_BUILD.md) · [`M2_7_1_ARTICULATION.md`](docs/M2_7_1_ARTICULATION.md) · [`M2_7_1_END_TO_END.md`](docs/M2_7_1_END_TO_END.md) · [`M2_7_1_CONCURRENCY.md`](docs/M2_7_1_CONCURRENCY.md) · [`M2_7_1_BENCHMARKS.md`](docs/M2_7_1_BENCHMARKS.md) · [`REAPER_QUICKSTART_PT_BR.md`](docs/REAPER_QUICKSTART_PT_BR.md).

## M3.0 — Professional GUI & Musical Experience (`v0.3.0 experimental`)

M3.0 transforms the functional M2.7.2 native plugin into a tactile hardware-inspired rhythmic audio effect (`1080×620`, scalable `80%–200%`), preserving 100% of the canonical TypeScript DSP, 19 parameter IDs (`100..118`), 16 factory presets, deterministic VST3 FUIDs, zero-allocation RT audio thread, and the validated Windows `clang-cl` + Ninja CI pipeline:

- **Industrial Hardware Design System & GeaPanel Toolkit (`experiments/geastack-ui/src/`)**:
  - Warm anodized aluminum faceplate (`#EAE6DF`), recessed dark graphite display bays (`#1C1E21`), safety-orange musical accent (`#FF5A1F`), muted teal stereo-R curve (`#2AA89B`), amber Tie bridges (`#E69F00`), crisp typography, zero neon/raster textures, and zero technology labels in the UI.
  - Reusable **GeaPanel** vector primitives (`Panel`, `RotaryKnob`, `SegmentedSelector`, `ToggleButton`, `StepGrid`, `EnvelopeView`, `Popover`, `HeaderBar`, `FooterBar`) compiled from a single canonical TypeScript source via `@geastack/compiler@1.0.101` (`18,794` C++20 lines, **NO `--dynamic-fallback`**) into a 13-opcode `RenderCommandBuffer` (`CMD_STROKE_POLYLINE=12`, `CMD_FILL_POLYGON=13`, `kMaxCommands=2048`, `kMaxPolyPoints=4096`, `kMaxTextArena=16384`).
  - Shared rendering backends: **VSTGUI** vector `CDrawContext` (`plugin/vst3/MorseVstguiRenderer.cpp`), **C++20 offscreen rasterizer**, and **Web Canvas 2D** live native-editor preview (`?view=native-editor` or `/native-preview`, leaving the original Web app in `src/App.tsx` intact).
- **Real-Time `RHYTHM ENVELOPE` & Musical Sequencer UX**:
  - Exact cycle-wide amplitude envelope curve using canonical DSP envelope math (`< 1e-6` error vs `src/dsp/Envelope.ts`, `0` recomputes on idle), displaying stereo L/R curves in `OFFSET`/`INVERSE`/`INDEP` modes, beat/step gridlines, and synchronized live playhead.
  - Direct sequencer gestures: click ON/OFF (preserving step properties), horizontal drag paint, vertical drag level, `Shift+Click` Accent, `Alt+Click` / bottom-strip Staccato, clickable Tie bridges (including `16→17` and circular wrap), right-click **Step Inspector** popover (`Level`, `Ratchet 1x–4x`, `Gate Override`, `Staccato`, `Tie`, `Reset`), **Pattern Tools** popover (`Invert`, `Shift L/R`, `Euclid`, `Random`, `Clear`), 32-level **Undo/Redo**, **Copy A→B / B→A**, **Tap Tempo**, and `◀/▶` preset selector.
- **Verified Local Tests, Captures & Benchmarks (`v0.3.0`)**:
  - `npm test`: **96/96 PASS** (`U01–U25` M3.0 UI suite including `U24` Web TS vs native C++20 `RenderCommandBuffer` exact equivalence, DSP, articulation, preset determinism, and Mini Editor suites).
  - Native C++20 suites: `morse_plugin_host_tests` **85/85 PASS**, `M271ArticulationTests` **4/4 groups PASS** (`M01–M25`), `M271EndToEndAudioTests` **3/3 groups PASS** (`E01–E15`), `M27GuiAndConcurrencyTests` **52/52 PASS** (`G01–G25` + `C01–C12`, `BIT_EXACT diff=0`, **`0` RT mallocs**), `npm run m2:presets:check` **PASS**, `npm run demo:render` **9/9 WAVs PASS**.
  - **Benchmarks (`48 kHz / 128` samples)**: DSP closed `p50=7.03 µs`, GUI idle `7.03 µs`, GUI active edits `7.10 µs`, 8 instances `7.26 µs`, UI render `190–211 µs` (`0.20 ms`), open+first-frame+close `831.72 µs`, **`0` RT allocations** across all scenarios.
  - **10 C++20 Offscreen Rasterized Captures**: Generated and visually verified across Default, Complex Pattern, Envelope Detail, Step Inspector, Pattern Tools, Bank B, Stereo Indep, Knob Drag, 150% DPI, and 200% DPI (`experiments/geastack-ui/artifacts/m3_captures/`).
- **Honest Unverified Items (Local Container)**: Windows `x64` CI build (`windows-latest`), Linux VSTGUI X11 build + Steinberg `validator`, full GeaStack-linked ASan/TSan (`linux-sanitizers`), and physical REAPER desktop sessions are wired in `.github/workflows/plugin.yml` and remain `UNVERIFIED` locally.
- **M3.0 Documentation**: [`M3_RESULTS.md`](docs/M3_RESULTS.md) · [`M3_DESIGN_SYSTEM.md`](docs/M3_DESIGN_SYSTEM.md) · [`M3_UI_ARCHITECTURE.md`](docs/M3_UI_ARCHITECTURE.md) · [`M3_ENVELOPE_VISUALIZATION.md`](docs/M3_ENVELOPE_VISUALIZATION.md) · [`M3_INTERACTIONS.md`](docs/M3_INTERACTIONS.md) · [`M3_GEAPANEL.md`](docs/M3_GEAPANEL.md) · [`M3_BENCHMARKS.md`](docs/M3_BENCHMARKS.md) · [`REAPER_QUICKSTART_PT_BR.md`](docs/REAPER_QUICKSTART_PT_BR.md).

## M3.1 — Stability, Interaction & Musical Workflow (`v0.3.1 experimental`)

M3.1 preserves the user-approved M3.0 sound **bit-for-bit** (strict DSP freeze across `src/dsp/*.ts`, 16 factory presets, 19 parameter IDs `100..118`, and FUIDs) while fixing P0 stability issues and upgrading interaction safety, precision, and musical programming workflow:

- **Frozen DSP & Bit-Exact Audio Proof**: `9/9` rendered WAV demos match the M3.0 baseline **SHA-256 bit-for-bit** (`0` clipping, `1.96×` Tie/Staccato RMS ratio), `npm run parity:full` **69/69 `BIT_EXACT`** (`0.000e+0` 10-min clock drift), and `npm run m2:presets:check` **PASS** (`sha256:a112c92db52a`).
- **P0 Stability Fixes**:
  - **Linux X11 200% DPI `BadMatch`**: Upgraded `.github/workflows/plugin.yml` `xvfb-run` virtual screen to `2560x1440x24` and hardened `plugin/tests/VstguiHostWindowTest.cpp` (`XSetErrorHandler`, `IsViewable` + root-clamped `XGetImage`, all 5 HiDPI scales `100%–200%`, and real X11 `LeaveNotify` drag safety test).
  - **Legacy M1 `morse_native_runner` `SIGSEGV`**: Fixed use-after-free in `native/runner/morse_native_runner.cpp` (verified `0` failures in Debug & Release).
- **Interaction Safety & Ergonomics**:
  - Replaced synthetic `(-1000, -1000)` exit coordinates with dedicated `pointerLeave()` / `pointerEnter()` / `captureLost()` across TS (`PointerState.ts`), C++ bridge, VSTGUI (`MorseVstguiView`), and Web preview (`NativeEditorPreview.tsx`), plus explicit sentinel rejection so dragging past window edges never jumps parameters.
  - **DAW-safe keyboard policy**: All host shortcuts (`Space`, `R`, `Ctrl+S`) pass through unconsumed except when the direct numeric entry modal (`OVERLAY_NUMERIC_EDIT`) is open.
  - **Precision Controls**: `OUTPUT` `0.0 dB` precision detent mark & drag zone, primary/secondary knob visual hierarchy, and direct numeric input on knob readouts and free-run BPM.
- **Musical Workflow Upgrades**:
  - **Bank A/B `FOLLOW` & Clarity**: Toggleable `FOLLOW` playback mode, explicit `EDITING B · PLAYING A` badge, and high-contrast playhead cue over muted steps.
  - **Multi-Step Selection (`OVERLAY_SELECTION_TOOLS`)**: `Shift+Drag` contiguous selection with atomic batch `COPY / PASTE / MUTE / ACCENT / STACC / CLEAR` and single-step Undo.
  - **Configurable Euclidean & Controlled `MUTATE`**: Interactive Bjorklund (`Steps / Pulses / Rotation`) with full Undo restoring previous `activeLength`, plus deterministic seeded `MUTATE` (`LOW / MED / HIGH`, `Keep Ties / Accents / Downbeat`).
  - **512-Point `RHYTHM ENVELOPE`**: Peak-preserving narrow-gate/32-step/4×-ratchet sampling, true swing-aligned gridlines, and selection range shading (`0` allocs/frame).
- **Verified Local Results (`v0.3.1`)**:
  - `npm test`: **116/116 PASS** (7 files, including `S01–S25` M3.1 stability/workflow suite and `U24` Web vs C++20 512-pt equivalence).
  - Strict GeaStack (`@geastack/compiler@1.0.101`, **NO `--dynamic-fallback`**): `26,193` C++20 lines, `gea_runtime.h` `ODR_IDENTICAL` between DSP & UI.
  - Native C++20 suites: `morse_plugin_host_tests` **85/85 PASS**, `morse_plugin_common_sanitizer_test` **PASS**, `M01–M25` **4/4 PASS**, `E01–E15` **3/3 PASS**, `G01–G25` + `C01–C12` **52/52 PASS** (`BIT_EXACT diff=0`, `rtAllocs=0`, `allocs/frame=0` across 100%–200% DPI).
  - Benchmarks (`48 kHz / 128`): DSP `p50=7.18 µs` (closed/idle), `7.26 µs` (active edits), `7.50 µs` (8 instances), UI 512-pt `renderFrame` `p50=243.34 µs` (idle) / `289.62 µs` (active), **`0` allocs** across all scenarios.
  - 10 C++20 offscreen rasterized captures visually verified (`experiments/geastack-ui/artifacts/m31_captures/`).
- **Honest Unverified Items (Local Container)**: Windows `x64` CI (`windows-x64-{generic,gui}`), Linux VSTGUI X11 bundle + Steinberg `validator` (`linux-x64-gui`), full multi-TU GeaStack sanitizers (`linux-sanitizers`), and physical desktop REAPER sessions remain `UNVERIFIED` locally until executed on GitHub Actions / desktop.
- **M3.1 Documentation**: [`M3_1_RESULTS.md`](docs/M3_1_RESULTS.md) · [`M3_1_INTERACTION_SAFETY.md`](docs/M3_1_INTERACTION_SAFETY.md) · [`M3_1_MUSICAL_WORKFLOW.md`](docs/M3_1_MUSICAL_WORKFLOW.md) · [`M3_1_DSP_REGRESSION.md`](docs/M3_1_DSP_REGRESSION.md) · [`M3_1_GUI_BENCHMARKS.md`](docs/M3_1_GUI_BENCHMARKS.md) · [`M3_1_GEAPANEL.md`](docs/M3_1_GEAPANEL.md) · [`M3_1_LINUX_RECOVERY.md`](docs/M3_1_LINUX_RECOVERY.md) · [`MORSE_MANUAL_PT_BR.md`](docs/MORSE_MANUAL_PT_BR.md) · [`REAPER_QUICKSTART_PT_BR.md`](docs/REAPER_QUICKSTART_PT_BR.md).

## M3.2 — MIDI & Performance Edition (`v0.3.2 experimental`)

M3.2 transforms MORSE into a stage-ready, hands-free performance rhythmic effect for guitarists, live pedalboards, expression pedals, MIDI controllers, and future ESP32 USB-MIDI hardware — while strictly preserving the frozen M3.0/M3.1 DSP **bit-for-bit** (`src/dsp/*.ts`, 16 factory presets, 19 canonical VST3 parameter IDs `100..118`, and deterministic FUIDs unchanged):

- **Native VST3 MIDI Architecture (Host-Owned — Zero Raw Port Opening)**:
  - Implements Steinberg VST3 SDK 3.8.1 `addEventInput("MIDI In")`, `IMidiMapping`, `IMidiLearn`, `IUnitInfo::getUnitByBus`, and `restartComponent(kMidiCCAssignmentChanged)` across `MorseProcessor` and `MorseController`.
  - Complete modular RT-safe C++20 MIDI stack (`plugin/common/midi/`): 32 programmable slots, 6 built-in profiles (`Empty`, `MORSE Performance Default`, `Two Footswitches`, `Four Footswitches`, `Expression Pedal`, `Keyboard Controller`), strict rejection of reserved CCs `120–127`, safe `OUTPUT <= 0.0 dB` default range, expression curves (`Linear`, `Exp`, `Log`, `S-Curve`) with **Pickup / Soft Takeover**, footswitch modes (`Momentary`, `Toggle`, `Absolute`, `Trigger`) with duplicate-`127` deduplication, sample-accurate Tap Tempo (`<150 ms` bounce rejection, `30–300 BPM` clamp), Program Change (`0..15` with out-of-range ignore), and **Honest MIDI Monitor** (explicitly distinguishing `MIDI CC` vs `Host Param Change` without inventing channel/CC numbers).
- **Stage Performance Mode, Performance Lock & User Presets**:
  - **Performance Mode (`EDIT <-> PERFORM`)**: High-contrast stage view (`PRESET`, `BPM`, `BANK A/B`, `BYPASS`, `TAP`, `LOCK GRID`) emitting strictly `UI_EVENT_UI_FLAGS_CHANGED` with **zero** DSP/audio/clock side effects.
  - **Performance Lock**: Independent lock mask for `BPM`, `Division`, `Depth`, `Mix`, `Output`, `Sync`, `Stereo`, and `MIDI Config` respected across UI preset loads and MIDI Program Change.
  - **User Presets & `v2` State Persistence**: Atomic `.morsepreset` and `.morsemidi` JSON formats + `v2` `MRSE` CRC-32 binary state with 100% backward compatibility for `v1` M2.5–M3.1 projects.
- **P0 Musical Workflow Bug Fix — `Keep Tie Groups` in `MUTATE`**:
  - Fixed tie-group preservation in `experiments/geastack-ui/src/core/MorsePatternTools.ts`: pre-fix audit failed **`756 / 1000` seeds** (Keep Density OFF) and **`787 / 1000` seeds** (Keep Density ON); post-fix achieves **`0 / 1000` failures** across all combinations, amounts (`0/25/50/100%`), circular wraps, and odd lengths (`m32-mutate-keep-ties.test.ts`).
- **Optional Web MIDI Preview + Virtual MIDI Controller Diagnostic Drawer**:
  - Explicitly user-triggered `Connect Web MIDI` in `?view=native-editor` (Web preview only — clearly labeled as non-VST3) plus a collapsible diagnostic Virtual MIDI Controller drawer below the hardware faceplate.
- **Verified Local Results (`v0.3.2`)**:
  - **Frozen DSP Proof**: `npm run parity:full` **69/69 `BIT_EXACT`** (`0.000e+0` 10-min drift), `npm run m2:presets:check` **PASS**, `npm run demo:render` **9/9 WAVs PASS** (`1.96×` Tie/Staccato RMS ratio).
  - **Tests**: `npm test` **129/129 PASS** (9 files, including `U24` Web vs Native C++20 `RenderCommandBuffer` exact equivalence at `498` commands, `m32-mutate-keep-ties.test.ts`, and `m32-ui-midi-performance.test.ts`), `morse_m32_tests` **44/44 PASS** (`MIDI01–MIDI30` + `P01–P15`, **`0` RT heap allocations** under `--wrap=malloc`), `morse_plugin_host_tests` **85/85 PASS**, `morse_native_alloc_trace` **0 RT allocs**, `morse_native_buffer_safety_test` **9/9 PASS**, `morse_native_concurrency_test` **18/18 PASS**, `M01–M25` **4/4 PASS**, `E01–E15` **3/3 PASS**, `G01–G25` + `C01–C12` **52/52 PASS** (`rtAllocs=0`).
  - **Strict GeaStack (`@geastack/compiler@1.0.101`, NO `--dynamic-fallback`)**: `34,183` C++20 lines, `gea_runtime.h` `ODR_IDENTICAL`, and 10 C++20 offscreen rasterized captures visually verified (`experiments/geastack-ui/artifacts/m32_captures/`, `overflow=0`).
  - **Benchmarks (`48 kHz / 128`)**: Active DSP MIDI disabled `avg=9.61 µs` (`0.36% CPU`), MIDI enabled idle `avg=8.65 µs` (`0.32% CPU`), continuous Expression CC11 `avg=9.79 µs` (`0.37% CPU`), 16-CC burst `avg=22.17 µs` (`0.83% CPU`), 4× instances MIDI `avg=36.19 µs` (`1.36% CPU`).
- **Honest Unverified Items (Local Container)**: Windows `x64` CI (`windows-x64-{generic,gui}`), Linux VSTGUI X11 bundle + Steinberg `validator` + Layer E (`linux-x64-{generic,gui}`), full multi-TU GeaStack sanitizers (`linux-sanitizers`), desktop REAPER sessions, and physical MIDI hardware controllers remain `UNVERIFIED` locally until executed on GitHub Actions / desktop hardware.
- **M3.2 Documentation**: [`M3_2_RESULTS.md`](docs/M3_2_RESULTS.md) · [`M3_2_MIDI_ARCHITECTURE.md`](docs/M3_2_MIDI_ARCHITECTURE.md) · [`M3_2_MIDI_COMPATIBILITY.md`](docs/M3_2_MIDI_COMPATIBILITY.md) · [`M3_2_PERFORMANCE_MODE.md`](docs/M3_2_PERFORMANCE_MODE.md) · [`M3_2_PRESET_FORMAT.md`](docs/M3_2_PRESET_FORMAT.md) · [`M3_2_MUTATE_FIX.md`](docs/M3_2_MUTATE_FIX.md) · [`M3_2_BENCHMARKS.md`](docs/M3_2_BENCHMARKS.md) · [`MORSE_MIDI_PT_BR.md`](docs/MORSE_MIDI_PT_BR.md) · [`MORSE_MIDI_HARDWARE_SPEC.md`](docs/MORSE_MIDI_HARDWARE_SPEC.md).

## M3.2.1 — MIDI Integration & Performance Stabilization (`v0.3.2.1 experimental`)

M3.2.1 stabilizes the end-to-end MIDI, VST3, GeaStack UI, Performance Lock, and disk-backed User Preset architecture introduced in M3.2 without modifying a single line of `src/dsp/*.ts`, `src/presets/factoryPresets.ts`, canonical parameter IDs `100..118`, or VST3 FUIDs:

- **Single Source of Truth MIDI Contract (`shared/midi/morse_midi_schema.json`)**:
  - Auto-generates both `plugin/common/midi/MorseMidiContract.generated.h` and `experiments/geastack-ui/src/midi/MorseMidiContract.generated.ts` via `npm run midi:contract:generate` and enforces drift-free builds in CI via `npm run midi:contract:check`.
  - Unifies `maxMidiSlots = 24`, all 6 built-in profiles (`Empty`, `MORSE Performance Default` 20 slots, `Two Footswitches` 2, `Four Footswitches` 4, `Expression Pedal` 4, `Keyboard Controller` 7, plus `Custom = 6`), all 5 slot modes (`Direct`, `Absolute`, `Momentary`, `Toggle`, `Trigger`), all 14 canonical actions (`0..13`), and all 8 Performance Lock bits (`0xFF`, aligning bit 6 to `Bypass`).
- **Critical M3.2 Integration Bug Fixes**:
  - **VST3 SDK 3.8.1 Compilation**: Fixed unqualified enums (`ControllerNumbers::kAfterTouch`, `kCtrlAllNotesOff`, `RestartFlags::kMidiCCAssignmentChanged`), missing `ivstcomponent.h`, and `MorseUiEventDispatcher.h` struct field mismatches (`lastEvent.*`, `learnedChannel`, `learnedCc`).
  - **Silent MIDI Profile Wipe (`readMidiProfileFromUi`)**: Fixed `slotCount == 0` wipe by invoking `recomputeMidiProfileSlotCount()` before `sanitizeMidiProfile()` and allowing `profileId == 6` (`Custom`) in `syncMidiHeaderFromHost`.
  - **RT Concurrency & Audio Accuracy**: Eliminated data race on `hostState_.performanceLockMask` in `MorseProcessor.cpp` (`audioPerformanceLockMask()`), added `fromMidi` echo guard on `outputParameterChanges`, fixed `SampleAccurateAutomationQueue` default constructor list-head initialization (`-1`), implemented sample-accurate `RestartPattern` (`CC88`) sub-block splitting (`pendingRestartOffsets_[16]`), re-armed Pickup / Soft Takeover on external UI/host edits, and wired `CC89` (`TogglePerformanceMode`) cleanly to open editors.
  - **Real Native User Presets on Disk (`MorseUserPresetStore.h`)**: Atomic temp-file + rename `.morsepreset` persistence (`%APPDATA%/MORSE/Presets/` on Windows, `~/.local/share/MORSE/Presets/` on Linux) wired end-to-end across `MorseController`, `MorseProcessor` (`kMsgIdLoadUserPreset`), `MorseUiEventDispatcherCore`, `MorseVstguiEditor`, and numeric-only GeaStack FFI.
  - **Headless SDK-Independent Dispatcher Testing**: Extracted `IMorseUiHostAdapter` + `MorseUiEventDispatcherCore` so the exact native compiled UI + dispatcher + `MorsePluginEngine` + `MorseUserPresetStore` runs locally and in CI sanitizers (`morse_m321_tests`).
- **Verified Local Results (`v0.3.2.1`)**:
  - `npm run midi:contract:check` **PASS** · `npm run m2:presets:check` **PASS** · `npm test` **133/133 PASS (10 files)** · `npm run parity:full` **69/69 `BIT_EXACT`** (`0.000e+0` 10-min drift) · `npm run demo:render` **9/9 WAVs PASS** (`1.96×` Tie/Staccato RMS ratio).
  - Strict GeaStack (`@geastack/compiler@1.0.101`, NO `--dynamic-fallback`): `35,025` C++20 lines, `gea_runtime.h` `ODR_IDENTICAL`.
  - Native C++20 suites: `morse_m321_tests` **66/66 PASS** (Groups A–G, **`0` RT allocs** under `--wrap=malloc`, **66/66 PASS under ASan+UBSan with `detect_leaks=1`**), `morse_m32_tests` **44/44 PASS** (`--wrap=malloc` + ASan+UBSan), `morse_plugin_host_tests` **85/85 PASS**, `PluginCommonSanitizerTest` **PASS** (ASan+UBSan), `M01–M25` **4/4 PASS**, `E01–E15` **3/3 PASS**, `G01–G25` + `C01–C12` **52/52 PASS**.
- **Honest Unverified Items (Local Container)**: GitHub Actions CI runs (`windows-x64-{generic,gui}`, `linux-x64-{generic,gui}`, `linux-sanitizers` TSan), real VST3 `.vst3`/`.so` bundle linking against Steinberg SDK 3.8.1, official Steinberg `validator`, desktop REAPER sessions, and physical MIDI hardware remain **`UNVERIFIED`** locally until executed on CI / desktop hardware.
- **M3.2.1 Documentation**: [`M3_2_1_BASELINE.md`](docs/M3_2_1_BASELINE.md) · [`M3_2_1_MIDI_CONTRACT.md`](docs/M3_2_1_MIDI_CONTRACT.md) · [`M3_2_1_MIDI_INTEGRATION.md`](docs/M3_2_1_MIDI_INTEGRATION.md) · [`M3_2_1_USER_PRESETS.md`](docs/M3_2_1_USER_PRESETS.md) · [`M3_2_1_REALTIME_AUDIT.md`](docs/M3_2_1_REALTIME_AUDIT.md) · [`M3_2_1_REAPER_TEST_GUIDE.md`](docs/M3_2_1_REAPER_TEST_GUIDE.md) · [`M3_2_1_RESULTS.md`](docs/M3_2_1_RESULTS.md).
