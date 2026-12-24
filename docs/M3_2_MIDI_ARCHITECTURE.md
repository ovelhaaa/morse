# MORSE M3.2 — MIDI Architecture (`v0.3.2 experimental`)

## 1. Architectural Principle: Host-Owned MIDI (Zero Raw Port Opening)

MORSE **never** opens physical OS MIDI ports (WinMM, CoreMIDI, ALSA, JACK) from inside the VST3 plugin. All MIDI hardware devices are owned and routed exclusively by the DAW host (e.g., REAPER), preventing device contention, multi-instance lockups, and real-time audio instability.

All MIDI-driven parameter changes enter the DSP through the exact same real-time safe `SampleAccurateAutomationQueue` and `MorsePluginEngine::applySingleParamOnAudioThread()` path used by DAW automation. **Zero changes were made to `src/dsp/*.ts`.**

---

## 2. Steinberg VST3 SDK 3.8.1 Integration

### 2.1 Processor (`plugin/vst3/MorseProcessor.{h,cpp}`)
- **Event Input Bus**: `addEventInput(STR16("MIDI In"), 1)` registers a standard 16-channel VST3 event input bus alongside stereo Audio In/Out.
- **Process Pipeline**:
  1. Reads host `inputParameterChanges`:
     - Canonical parameter IDs (`100..118`) route into `SampleAccurateAutomationQueue` and record an honest `MidiEventSource::HostParamChange` telemetry entry (without fabricating channel or CC numbers).
     - Internal VST3 MIDI mapping proxy parameter IDs (`kParamMidiSlotBase + 0..31` = `2000..2031`, `kParamMidiLearnCcBase + 0..119` = `2100..2219`, `kParamMidiProgramChange` = `2300`) route into `MorsePluginEngine::processMidiSlotEventOnAudioThread()`, `processRawMidiCcOnAudioThread()`, and `processProgramChangeOnAudioThread()`.
  2. Reads host `inputEvents` (`kLegacyMIDICCOutEvent` when supplied by hosts that forward raw CC events) via `processRawMidiCcOnAudioThread()`.
  3. Consumes UI-originated MIDI profile / Performance Lock / UI flag updates via lock-free atomic snapshots (zero locks, zero allocations on the audio thread).
  4. Publishes MIDI monitor telemetry through a wait-free `MorseMidiTelemetryMailbox` (`TripleBuffer`-style atomic snapshot) read periodically by the Controller/UI at 30 Hz.

### 2.2 Controller (`plugin/vst3/MorseController.{h,cpp}`)
- **`IMidiMapping::getMidiControllerAssignment(busIndex, channel, midiControllerNumber, id)`**:
  - Exposes **active user/profile CC slots** (`0..119` — strictly rejecting reserved Channel Mode CCs `120..127`) as VST3 proxy parameter IDs (`kParamMidiSlotBase + slotIdx`).
  - When **MIDI Learn is armed**, dynamically maps all non-reserved CCs `0..119` to `kParamMidiLearnCcBase + cc` so the Processor receives the exact physical CC number the musician moves, even if it was previously unmapped!
  - Maps `Steinberg::Vst::kCtrlProgramChange` (`130`) to `kParamMidiProgramChange` (`2300`) when `programChangeEnabled == 1`.
  - Triggers `componentHandler->restartComponent(kMidiCCAssignmentChanged)` whenever the MIDI profile, slot assignments, or Learn armed state changes.
- **`IMidiLearn::onLiveMIDIControllerInput(busIndex, channel, midiCC)`**:
  - Implemented directly for hosts that invoke VST3 `IMidiLearn` natively (e.g., Cubase, REAPER Learn integration), updating the armed target slot cleanly on the UI thread and notifying the Processor via non-RT `IMessage`.
- **`IUnitInfo::getUnitByBus(type, dir, busIndex, channel, unitId)`**:
  - Returns `kRootUnitId` (`0`) for `kEvent` / `kInput` bus `0` across all 16 channels so DAWs resolve MIDI Program Change against MORSE's 16-entry `ProgramList`.

---

## 3. Modular C++20 Real-Time MIDI Core (`plugin/common/midi/`)

| Header | Responsibility | RT Safety |
|---|---|---|
| `MorseMidiMapping.h` | Slot POD (`32` max slots), target kinds (`Parameter` / `Action`), modes (`Direct`, `Momentary`, `Toggle`, `Absolute`, `Trigger`), curves (`Linear`, `Exp`, `Log`, `S-Curve`), reserved CC guard (`120..127`), safe `OUTPUT <= 0.0 dB` bounds | Pure `constexpr`/inline POD, zero alloc |
| `MorseMidiProfile.h` | 6 built-in profiles, `findSlotByChannelCc()`, `.morsemidi` JSON export/import & validation | Built-in/lookup RT-safe; JSON UI-thread only |
| `MorseMidiActions.h` | Per-slot edge detector (deduplicates repeated `127, 127, 127, 0`), Expression **Pickup / Soft Takeover** (`kPickupTolerance = 0.03` + crossing detection), sample-accurate `MorseTapTempoTracker` (`<150 ms` bounce rejection, `30..300 BPM` clamp) | Zero alloc, zero locks, deterministic |
| `MorseMidiTelemetry.h` | Fixed-capacity ring buffer (16 entries) + lock-free `MorseMidiTelemetryMailbox` distinguishing `MidiController`, `HostMidiMapping`, `HostParamChange`, `ProgramChange`, `MidiLearn`, `MidiIgnored` | Wait-free atomic publish/read, zero alloc |
| `MorseMidiLearn.h` | Armed/Captured/Rejected/Cancelled state machine; strictly rejects CCs `120..127`, handles conflict resolution cleanly | UI/Audio synchronized via `IMessage` |
| `MorseMidiRouter.h` | Complete RT router tying channel filter, profile lookup, Pickup, footswitch state, Tap Tempo, Prev/Next Preset, Restart Pattern, Program Change, Performance Lock, and Telemetry together | Zero alloc, verified under `-DMORSE_WRAP_ALLOC` |

---

## 4. Threading & Memory Guarantees

- **Audio Thread**: Strictly **0 heap allocations**, **0 mutexes**, **0 file I/O**, **0 `std::string`** construction. Verified by `M32MidiAndPerformanceTests` linked with `-DMORSE_WRAP_ALLOC -Wl,--wrap=malloc/calloc/realloc/free` across all 44 checks.
- **UI / Controller Thread**: Owns JSON parsing (`.morsemidi`, `.morsepreset`), atomic disk saves (temp-file + rename), `IMessage` IPC (`kMsgIdMidiConfig`, `kMsgIdPerfLock`, `kMsgIdUiFlags`, `kMsgIdMidiLearn`, `kMsgIdMidiTelemetry`), and 30 Hz UI telemetry polling.
- **Web Preview Isolation**: `src/utils/webMidiPreview.ts` mirrors the C++20 routing rules exclusively for the browser preview (`?view=native-editor`) and explicitly labels itself as Web preview only — never affecting the native VST3 binary.
