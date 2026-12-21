# M2 Experimental VST3 Integration (`plugin/vst3/`)

## 1. Plugin Metadata & Identifiers
| Field | Value |
|---|---|
| Plugin Name | `MORSE` (`MORSE — Rhythmic Tremolo`) |
| Version | `0.2.0` (experimental foundation) |
| Category | `Fx|Modulation` (`Modulation / Tremolo / Effect`) |
| Vendor | `MORSE Audio Lab` |
| Processor FUID | `0x4D525345, 0x50524F43, 0x00020200, 0x9A7C3E11` |
| Controller FUID | `0x4D525345, 0x4354524C, 0x00020200, 0x4B82D5F2` |
| Algorithmic Latency | `0` samples (`getLatencySamples() == 0`) |
| Tail Samples | `kNoTail` |
| Sample Precision | 32-bit float (`kSample32`) |
| Bus Arrangements | Stereo→Stereo, Mono→Mono, Mono→Stereo |
| Audio Engine | Real GeaStack-generated C++20 DSP via `morse_c_api.h` (`MorseInstance*`) — **zero** Node.js/`geatsc` runtime dependencies, **never** uses manual benchmark ref |

## 2. Component Architecture (`plugin/vst3/`)
- **`MorseProcessor` (`AudioEffect`)**:
  - Wraps `morse_plugin::MorsePluginEngine` + fixed-capacity `SampleAccurateAutomationQueue`.
  - Extracts `ProcessContext` (`kPlaying`, `kTempoValid`, `kProjectTimeMusicValid`, `kCycleValid`/`kCycleActive`, `projectTimeSamples`) and `IParameterChanges` (`IParamValueQueue` sample offsets) on every `process()` call without allocating.
  - Handles flush-only (`numSamples == 0`) parameter updates cleanly.
  - Implements `getState`/`setState` using versioned `MRSE` binary serialization with CRC-32 validation and a 1 MiB safety cap.
- **`MorseController` (`EditController`)**:
  - Registers all 19 stable parameters (`100..118`) with `kCanAutomate`, `kIsBypass` (ID `100`), `kIsProgramChange` (ID `118`), and `kIsList` for stepped parameters.
  - Exposes exact normalized↔plain conversions (including logarithmic Attack/Release) and formatted string readouts (`getParamStringByValue`) for generic DAW host UIs.
  - Syncs controller parameter state on `setComponentState`.
  - Custom graphical editor (WebView/native GUI) is intentionally deferred to M3.
- **`MorseFactory.cpp`**: Standard `BEGIN_FACTORY_DEF` registering both `MorseProcessor` (`kDistributable`, `kManyInstances`) and `MorseController`.

## 3. Honest Verification Status
- **Verified Locally (`25/25 PASS`, `release` & `release-compact`)**: Full host simulation (`plugin/tests/HostSimulation.cpp`, `PluginParity.cpp`, `PluginStateTests.cpp`) driving `MorsePluginEngine` over the real GeaStack-compiled DSP (`V01–V25`, Layer C `16/16 BIT_EXACT`, Layer D `5/5 BIT_EXACT`, `0` RT allocs/deallocs).
- **`UNVERIFIED` Locally (Delegated to `.github/workflows/plugin.yml`)**:
  - Compiling/linking `MORSE.vst3` against Steinberg VST3 SDK `v3.7.12_build_20` (CMake and VST3 SDK are not installed in this container).
  - Running Steinberg's official `validator` CLI against `MORSE.vst3`.
  - Loading `MORSE.vst3` inside real desktop DAWs (Reaper, Bitwig, Ardour, Cubase, Ableton Live, FL Studio, Logic).
