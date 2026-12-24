# MORSE M3.2 — MIDI Compatibility & Default CC Map (`v0.3.2 experimental`)

## 1. Supported MIDI Message Matrix

| Message Type | Range / Values | Behavior in MORSE | Reserved / Safety Guard |
|---|---|---|---|
| **Control Change (CC)** | `CC 0..119`, Channels `1..16` (or `Omni`) | Routed to up to `32` programmable slots (Parameters or Actions) | `CC 120..127` (Channel Mode Messages: All Sound Off, Reset All Controllers, All Notes Off, etc.) are **strictly rejected** by MIDI Learn, manual slot editor, JSON import, and RT router |
| **Program Change (PC)** | `PC 0..15` (`1..16` 1-based) | Loads Factory Presets `01..16` respecting active **Performance Lock** mask | `PC >= 16` or out-of-range values are safely ignored (logged as ignored in Monitor without glitching audio or corrupting preset state) |
| **MIDI Channel Filter** | `Omni` (`0`) or `Ch 1..16` | Global filter + per-slot channel override | Mismatched channels are safely ignored with zero parameter mutation |
| **Note On / Note Off / Pitch Bend / SysEx** | N/A in M3.2 | Ignored safely on the event bus (zero alloc, zero DSP impact) | Reserved for future melodic/sync milestones |

---

## 2. Built-In MIDI Profiles (6 Ready-to-Use Setups)

| ID | Profile Name | Slots | Target Scenario |
|---|---|---:|---|
| `0` | **Empty** | `0` | Clean slate — no CC mappings active until learned or added |
| `1` | **MORSE Performance Default** | `20` | Complete canonical mapping table below (expression, knobs, 4 footswitches, transport/preset actions) |
| `2` | **Two Footswitches** | `2` | Minimal guitar pedalboard: `CC 80` Bypass (Toggle), `CC 81` Bank A/B (Toggle) |
| `3` | **Four Footswitches** | `4` | Live gig pedalboard: `CC 80` Bypass, `CC 81` Bank A/B, `CC 85` Tap Tempo, `CC 87` Next Preset |
| `4` | **Expression Pedal** | `4` | Expression-focused with **Pickup ON**: `CC 11` Depth (S-Curve), `CC 1` Mix (Linear), `CC 7` Output (EaseOut, capped `<= 0.0 dB`), `CC 80` Bypass |
| `5` | **Keyboard Controller** | `7` | Synth/MIDI keyboard: `CC 1` Depth, `CC 74` Gate, `CC 71` Swing, `CC 73` Attack, `CC 72` Release, `CC 64` Sustain -> Bypass (Momentary), `CC 81` Bank A/B |

---

## 3. Canonical Default CC Table (`MORSE Performance Default`)

| CC | Target | Kind | Mode | Curve | Range / Safety |
|---:|---|---|---|---|---|
| **11** | `DEPTH` (`108`) | Parameter | Direct | Linear | `0% – 100%` |
| **20** | `MIX` (`111`) | Parameter | Direct | Linear | `0% – 100%` |
| **21** | `GATE` (`105`) | Parameter | Direct | Linear | `1% – 100%` |
| **22** | `ATTACK` (`106`) | Parameter | Direct | Linear | `0.1 – 150 ms` |
| **23** | `RELEASE` (`107`) | Parameter | Direct | Linear | `0.1 – 250 ms` |
| **24** | `SWING` (`110`) | Parameter | Direct | Linear | `0% – 100%` (`0.50–0.75`) |
| **25** | `STEPS` (`104`) | Parameter | Direct | Linear | `1 – 32` |
| **26** | `DIVISION` (`103`) | Parameter | Direct | Linear | `1/1 .. 1/16D` |
| **27** | `SHAPE` (`109`) | Parameter | Direct | Linear | `Linear / Smooth / Exp / Optical` |
| **28** | `OUTPUT` (`112`) | Parameter | Direct | Linear | **`-24.0 dB .. 0.0 dB` (safe cap — prevents accidental `+12 dB` live blast)** |
| **29** | `STEREO OFFSET` (`114`) | Parameter | Direct | Linear | `0 – 31` |
| **80** | `BYPASS` (`100`) | Parameter | Toggle | Linear | Rising edge (`>= 64`), dedupes repeated `127` |
| **81** | `BANK A/B` (`115`) | Parameter | Toggle | Linear | Rising edge (`>= 64`), respects `QUANTIZE` |
| **82** | `CHAIN` (`116`) | Parameter | Direct | Linear | `A / B / AB / AABB / AAAB / ABBA` |
| **83** | `QUANTIZE` (`117`) | Parameter | Toggle | Linear | Rising edge (`>= 64`) |
| **85** | `TAP TEMPO` | Action | Trigger | — | Sample-accurate avg (4 taps), rejects `<150 ms` bounce, clamps `30..300 BPM` |
| **86** | `PREV PRESET` | Action | Trigger | — | Steps backward `01..16` respecting Performance Lock |
| **87** | `NEXT PRESET` | Action | Trigger | — | Steps forward `01..16` respecting Performance Lock |
| **88** | `RESTART PATTERN` | Action | Trigger | — | Restarts phase cleanly on step 1 |
| **89** | `PERFORMANCE MODE` | Action | Trigger | — | Requests `EDIT <-> PERFORM` UI toggle (zero audio impact) |

---

## 4. DAW Host Compatibility Notes

- **REAPER (Primary Target)**: Supports both VST3 `IMidiMapping` (`MIDI In` event bus -> parameter translation) and REAPER's own FX Param Learn. When using REAPER's own Param Learn directly on canonical parameters `100..118`, MORSE's **Honest MIDI Monitor** truthfully displays `HOST PRM` (never fabricating a fake MIDI channel or CC). When routing MIDI directly to the track's FX input, MORSE processes all configured CCs, Footswitches, Expression curves, Pickup, Tap Tempo, and Program Changes natively via `IMidiMapping` / `inputEvents`.
- **Standalone / Web Preview (`?view=native-editor`)**: Supports optional Web MIDI API (`navigator.requestMIDIAccess()`) on Chromium-based browsers when explicitly enabled by clicking **Connect Web MIDI**, plus a built-in diagnostic Virtual MIDI Controller drawer. **Important**: Web MIDI is strictly a browser preview tool and does **not** prove native VST3 MIDI behavior in REAPER.
- **No MIDI Hardware Connected**: MORSE operates 100% identically to M3.1 with zero CPU penalty (`avg=8.65 µs` MIDI-enabled idle vs `9.61 µs` MIDI-disabled at `48 kHz / 128`).
