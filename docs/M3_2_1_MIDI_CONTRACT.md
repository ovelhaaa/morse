# MORSE M3.2.1 — Canonical MIDI Contract (Single Source of Truth)

**Version**: `0.3.2.1 experimental`  
**Contract Version**: `2`  
**Canonical Schema**: [`shared/midi/morse_midi_schema.json`](../shared/midi/morse_midi_schema.json)  
**Generator & Drift Gate**: [`tools/geastack/generate-midi-contract.ts`](../tools/geastack/generate-midi-contract.ts) (`npm run midi:contract:generate`, `npm run midi:contract:check`)

---

## 1. Motivation (Why M3.2.1 Unified the Contract)

During the M3.2.1 baseline audit (`docs/M3_2_1_BASELINE.md`), multiple silent drifts existed between the C++20 engine, the GeaStack TypeScript UI, and the browser Web MIDI Preview:

| Drift Area | M3.2 State | M3.2.1 Canonical Resolution |
|---|---|---|
| Slot Capacity | C++ `32` vs TS UI `24` (UI silently dropped slots `24..31`) | Unified `maxMidiSlots = 24` across schema, C++20, TS UI, and Web Preview |
| Mode Enum Naming | C++ `MidiSlotMode::Direct = 0` vs Web `Continuous` | Unified `Direct=0, Absolute=1, Momentary=2, Toggle=3, Trigger=4` |
| Built-in Profiles | Divergent slot counts and CCs between C++, TS UI, and Web Preview | Generated directly from `shared/midi/morse_midi_schema.json` for all 6 profiles (`0, 20, 2, 4, 4, 7`) |
| Action IDs | C++ had 14 actions (`0..13`), TS UI/Web only exposed 6 (`0..5`) | Unified `0..13` (`ToggleBypass`, `SetBypassOn`, `SetBypassOff`, `ToggleSync`, `ToggleQuantize` included everywhere) |
| Performance Lock Bit 6 | C++ `kPerfLockBypass = 1<<6` vs TS UI label `"STEREO"` | Unified bit 6 = `Bypass` across C++20, TS UI, and docs (`0xFF` all 8 bits) |
| `syncMidiHeaderFromHost` | Clamped `profileId` to `[0..5]`, silently overwriting `Custom (6)` | Fixed clamp to `[0..6]` (`MIDI_PROFILE_CUSTOM`) |

---

## 2. Generated Artifacts & CI Enforcement

Running `npm run midi:contract:generate` deterministically writes:

1. `plugin/common/midi/MorseMidiContract.generated.h` (C++20 `constexpr` enums, limits, `MorseMidiCanonicalSlotSpec`, and built-in profile tables)
2. `experiments/geastack-ui/src/midi/MorseMidiContract.generated.ts` (strict GeaStack-compatible TypeScript constants and `populateCanonicalBuiltinProfile()`)

CI executes `npm run midi:contract:check` in **all 6 GitHub Actions jobs** (`parity-and-demos`, `linux-x64-generic`, `linux-x64-gui`, `windows-x64-generic`, `windows-x64-gui`, `linux-sanitizers`). Any manual drift fails CI immediately.

---

## 3. Canonical Binary Enums (ABI-Preserved)

### 3.1 Target Kinds (`MidiTargetKind`)
| ID | Name | Semantics |
|---|---|---|
| `0` | `Parameter` | Canonical VST3 ParamID `100..118` |
| `1` | `Action` | Canonical `MidiActionId` `0..13` |
| `2` | `None` | Unassigned / inactive |

### 3.2 Slot Modes (`MidiSlotMode`)
| ID | Name | Behavior |
|---|---|---|
| `0` | `Direct` | Continuous CC `0..127` with Curve (`Linear/Exp/Log/SCurve`), `minNorm..maxNorm`, `invert`, and optional Pickup / Soft Takeover |
| `1` | `Absolute` | Threshold switch (`>= 64` -> `maxNorm`, `< 64` -> `minNorm`) |
| `2` | `Momentary` | Active (`maxNorm`) while held (`>= 64`), inactive (`minNorm`) on release (`< 64`) |
| `3` | `Toggle` | Flips state on rising edge (`< 64 -> >= 64`); deduplicates repeated `127` presses and ignores release |
| `4` | `Trigger` | Fires one-shot edge action on rising edge (`< 64 -> >= 64`) |

### 3.3 Curves (`MidiCurve`)
`Linear = 0`, `Exp = 1`, `Log = 2`, `SCurve = 3`.

### 3.4 Canonical Actions (`MidiActionId`)
| ID | Name | Execution Thread | Notes |
|---|---|---|---|
| `0` | `None` | — | No-op |
| `1` | `TapTempo` | Audio (RT) | Sample-clock delta; `< 150 ms` bounce rejection; `30–300 BPM` clamp; blocked when `Sync=ON` or `kPerfLockBpm` |
| `2` | `PrevPreset` | Audio (RT) | Wraps factory preset `0..15`, respects `audioPerformanceLockMask()` |
| `3` | `NextPreset` | Audio (RT) | Wraps factory preset `0..15`, respects `audioPerformanceLockMask()` |
| `4` | `RestartPattern` | Audio (RT) | Sample-accurate sub-block split via `pendingRestartOffsets_[16]` |
| `5` | `TogglePerformanceMode` | Audio -> UI | Increments `perfModeToggleSeq`; open editor toggles `kUiFlagPerformanceMode` (zero audio impact) |
| `6` | `SelectBankA` | Audio (RT) | Emits `kParamPattern = 0.0` |
| `7` | `SelectBankB` | Audio (RT) | Emits `kParamPattern = 1.0` |
| `8` | `ToggleBankAB` | Audio (RT) | Flips `kParamPattern` (`0.0 <-> 1.0`) |
| `9` | `ToggleBypass` | Audio (RT) | Flips `kParamBypass` (`0.0 <-> 1.0`; Momentary/Absolute supported) |
| `10` | `SetBypassOn` | Audio (RT) | Forces `kParamBypass = 1.0` |
| `11` | `SetBypassOff` | Audio (RT) | Forces `kParamBypass = 0.0` |
| `12` | `ToggleSync` | Audio (RT) | Flips `kParamSync` |
| `13` | `ToggleQuantize` | Audio (RT) | Flips `kParamQuantize` |

### 3.5 Performance Lock Mask (`0xFF`)
| Bit | Constant | Protected State on Preset Load |
|---|---|---|
| `0` (`0x01`) | `kPerfLockBpm` | Internal BPM (`kParamBpm`) + Tap Tempo guard |
| `1` (`0x02`) | `kPerfLockDivision` | Rhythmic Division (`kParamDivision`) |
| `2` (`0x04`) | `kPerfLockDepth` | Tremolo Depth (`kParamDepth`) |
| `3` (`0x08`) | `kPerfLockMix` | Dry/Wet Mix (`kParamMix`) |
| `4` (`0x10`) | `kPerfLockOutput` | Output Gain (`kParamOutput`) |
| `5` (`0x20`) | `kPerfLockSync` | Host Sync Mode (`kParamSync`) |
| `6` (`0x40`) | `kPerfLockBypass` | Bypass state (`kParamBypass`) |
| `7` (`0x80`) | `kPerfLockMidiProfile` | Active MIDI Profile (`midiProfile`) |

---

## 4. Safety Invariants & Built-In Profiles

- **Reserved Channel Mode CCs (`120..127`)**: Rejected unconditionally by `isReservedMidiCc()`, `sanitizeMidiSlot()`, `MorseMidiLearnController`, `MorseMidiRouter`, TS UI, and Web MIDI Preview.
- **Output Safe Ceiling**: All built-in Output CC mappings clamp `maxNorm = 0.6666667` (`0.0 dB` plain on `[-24..+12 dB]`), preventing accidental PA volume boosts.
- **6 Built-In Profiles + Custom (`6`)**:
  - `0` — `Empty` (`0` slots)
  - `1` — `MORSE Performance Default` (`20` slots)
  - `2` — `Two Footswitches` (`2` slots: `CC80` Bypass, `CC81` Bank A/B)
  - `3` — `Four Footswitches` (`4` slots: `CC80`, `CC81`, `CC85`, `CC87`)
  - `4` — `Expression Pedal` (`4` slots: `CC11` Depth S-Curve + Pickup, `CC1` Mix + Pickup, `CC7` Output `<= 0 dB` Log + Pickup, `CC80` Bypass)
  - `5` — `Keyboard Controller` (`7` slots: `CC1`, `CC74`, `CC71`, `CC73`, `CC72`, `CC64` Bypass Momentary, `CC81` Bank A/B)
  - `6` — `Custom Profile` (user-modified slots up to `24`)

---

## 5. Verification

- `npm run midi:contract:check`: **PASS**
- `src/tests/m321-midi-contract-and-ui.test.ts`: **PASS**
- `plugin/tests/M321StabilizationTests.cpp` Group A (`A01–A12`): **12/12 PASS**
