# MORSE M3.2 — User Presets, MIDI Profiles & `v2` State Persistence (`v0.3.2 experimental`)

## 1. Binary Plugin State (`MRSE` v2 with Full v1 Backward Compatibility)

MORSE preserves 100% compatibility with all existing DAW projects (`.rpp`) saved by `v0.2.5`, `v0.2.6`, `v0.2.7`, `v0.3.0`, and `v0.3.1` (`MRSE` format `v1`).

### Binary Layout (`plugin/common/MorsePluginState.h`)
- **`v1` Header & Payload (unchanged)**:
  - Magic `"MRSE"`, `formatVersion = 1`, 19 canonical parameters (`100..118`), 4 full 32-step banks (`A.L`, `A.R`, `B.L`, `B.R`), CRC-32 checksum.
- **`v2` Extension (appended cleanly when `formatVersion = 2`)**:
  - Preserves exact `v1` payload layout followed by:
    - `perfLockMask` (`uint32_t`)
    - `uiFlags` (`uint32_t` — `kUiFlagPerformanceMode`, `kUiFlagGridLocked`)
    - `MorseMidiProfileData` (`midiEnabled`, `programChangeEnabled`, `channelFilter`, `profileId`, `profileName[48]`, `slotCount`, `slots[32]`)
    - Full-payload CRC-32 covering both core state and M3.2 extension.
- **Loading Behavior**:
  - Loading a **`v1` blob** (from M2.5–M3.1 projects) succeeds with `StateLoadStatus::Ok`, restores all 19 params and 4 banks bit-identically, and initializes M3.2 fields to safe defaults (`MORSE Performance Default`, `perfLockMask = 0`, `uiFlags = 0`).
  - Loading a **corrupted / truncated / bad-CRC blob** fails cleanly with an error status without modifying live audio state or crashing.
  - Verified by `P06–P11` in `M32MidiAndPerformanceTests.cpp`.

---

## 2. User Preset File Format (`.morsepreset`)

Human-readable UTF-8 JSON persisted via atomic write (`<file>.tmp` -> rename) in `plugin/common/MorseUserPreset.h` and mirrored in `src/utils/webMidiPreview.ts`.

### Default Storage Directories
- **Windows**: `%APPDATA%\MORSE\Presets\`
- **Linux**: `${XDG_CONFIG_HOME:-~/.config}/MORSE/Presets/`
- **macOS**: `~/Library/Application Support/MORSE/Presets/`

### Schema (`format: "morsepreset"`, `formatVersion: 1`)
```json
{
  "format": "morsepreset",
  "formatVersion": 1,
  "pluginVersion": "0.3.2",
  "name": "Live Intro Chop",
  "category": "User",
  "favorite": false,
  "params": {
    "bpm": 122.0,
    "divisionIndex": 4,
    "length": 16,
    "gateNorm": 0.7172,
    "attackNorm": 0.4099,
    "releaseNorm": 0.4864,
    "depth": 1.0,
    "shapeId": 1,
    "swingNorm": 0.0,
    "mix": 1.0,
    "outputNorm": 0.6667,
    "stereoMode": 0,
    "stereoOffset": 0,
    "selectedBank": 0,
    "chainMode": 0,
    "quantize": true
  },
  "patterns": {
    "A": { "L": [ /* 32 steps */ ], "R": [ /* 32 steps */ ] },
    "B": { "L": [ /* 32 steps */ ], "R": [ /* 32 steps */ ] }
  }
}
```
- **Safety**: All numeric fields are clamped to canonical ranges on import; invalid/corrupt JSON is rejected safely without altering current plugin state.
- **2-Step Delete Safety**: Inside the User Presets modal, clicking `DEL` arms an explicit bottom confirmation bar (`YES / CANCEL`) so accidental clicks never erase user presets.

---

## 3. MIDI Profile File Format (`.morsemidi`)

Shareable UTF-8 JSON for backing up or sharing controller/pedalboard maps across machines (`format: "morsemidi"`, `formatVersion: 1`).

```json
{
  "format": "morsemidi",
  "formatVersion": 1,
  "pluginVersion": "0.3.2",
  "profileName": "Gig 4-Footswitch + Exp",
  "midiEnabled": true,
  "programChangeEnabled": true,
  "channelFilter": 0,
  "slots": [
    {
      "enabled": true,
      "channel": 0,
      "cc": 11,
      "targetKind": "parameter",
      "targetId": 108,
      "mode": "direct",
      "curve": "scurve",
      "invert": false,
      "pickup": true,
      "minNorm": 0.0,
      "maxNorm": 1.0,
      "threshold": 0.5
    }
  ]
}
```
- **Strict Import Guard**: Any slot referencing reserved CCs `120..127` or invalid target IDs is sanitized/rejected on import (`P12–P15` verified in `M32MidiAndPerformanceTests.cpp`).
