# MORSE M3.2 — Stage Performance Mode & Performance Lock (`v0.3.2 experimental`)

## 1. Stage Performance Mode (`EDIT <-> PERFORM`)

Guitarists and live performers standing 1.5–2.5 meters from a laptop monitor cannot easily read compact sequencer micro-controls mid-song. M3.2 adds a dedicated **Performance Mode** directly inside the canonical `1080×620` GeaStack UI (scaling smoothly `80%–200%`).

### Visual & Ergonomic Layout
- **Top Status Strip**: Giant high-contrast **Preset Name & Number**, **BPM** (with `HOST SYNC` / `INT` indicator), **Division**, **Chain Mode**, and live **MIDI Activity LED** (lights briefly on verified MIDI activity).
- **Center Stage Strip**:
  - Large **Rhythm Envelope** + **16-Step Stage Bar Indicator** with high-contrast playhead tracking.
  - **Key Readouts**: `DEPTH`, `MIX`, `GATE`, `OUTPUT` (`0.0 dB` safe reference).
- **Bottom Giant Footswitch-Style Touch/Click Targets**:
  - **`BANK A / BANK B`** (large toggle showing active & pending quantized bank).
  - **`BYPASS / ACTIVE`** (unmistakable orange/graphite status block).
  - **`TAP TEMPO`** (oversized hit zone).
  - **`LOCK GRID`** toggle (prevents accidental step clicks during performance while still allowing visual monitoring).

### Strict Audio Isolation Guarantee
- Toggling `EDIT <-> PERFORM` emits **strictly `UI_EVENT_UI_FLAGS_CHANGED`** (`kUiFlagPerformanceMode`).
- It emits **zero** parameter change events, **zero** step edits, **zero** clock/phase resets, and **zero** DSP calls.
- Verified in `src/tests/m32-ui-midi-performance.test.ts` and persisted safely inside the `v2` plugin state block so reopening the editor restores your preferred view mode.

---

## 2. Performance Lock (`LOCK` Modal)

During a live set, changing presets via MIDI Program Change or footswitches (`Prev/Next Preset`) can ruin a performance if the incoming preset suddenly overrides the band's tempo, switches off Host Sync, blasts `+6 dB` Output, or wipes a custom MIDI pedalboard map.

**Performance Lock** provides an 8-bit independent protection mask (`uint32_t perfLockMask`):

| Bit | Mask Constant | Protected Parameters / State |
|---:|---|---|
| `0` | `kPerfLockBpm` (`0x01`) | Internal BPM (`102`) |
| `1` | `kPerfLockDivision` (`0x02`) | Musical Division (`103`) |
| `2` | `kPerfLockDepth` (`0x04`) | Depth (`108`) |
| `3` | `kPerfLockMix` (`0x08`) | Mix (`111`) |
| `4` | `kPerfLockOutput` (`0x10`) | Output dB (`112`) |
| `5` | `kPerfLockSync` (`0x20`) | Host Sync toggle (`101`) |
| `6` | `kPerfLockStereo` (`0x40`) | Stereo Mode (`113`) & Stereo Offset (`114`) |
| `7` | `kPerfLockMidi` (`0x80`) | Active MIDI Profile & CC Slot Assignments |

### Enforced Everywhere
- **C++20 Plugin Engine (`MorsePluginEngine`)**: Enforced on `loadFactoryPreset()` (UI & host), MIDI `Program Change` (`0..15`), and MIDI `Prev/Next Preset` actions.
- **User Preset Load**: Loading a `.morsepreset` respects all locked bits (`MorseUserPreset.h` & `webMidiPreview.ts`).
- **MIDI Settings Modal**: `LOCK ALL` and `CLEAR ALL` one-click buttons for fast soundcheck setup.
- **Verified**: Covered by `P01–P05` in `M32MidiAndPerformanceTests.cpp` and `src/tests/m32-ui-midi-performance.test.ts`.
