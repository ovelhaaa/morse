# MORSE MIDI Hardware Specification — ESP32 USB-MIDI Pedalboard Reference (`v0.3.2`)

> **Scope Note**: This document is a **hardware & MIDI protocol specification** for building a custom USB-MIDI / DIN-MIDI guitar pedalboard (e.g., ESP32-S3 / ESP32-S2 native USB-MIDI or ESP32 + USB-MIDI bridge) designed to control MORSE inside REAPER or any VST3 host. **No ESP32 firmware source code is included in this repository.**

---

## 1. Transport & Channel Recommendations

- **Transport**: Class-compliant **USB-MIDI** (plug-and-play on Windows 10/11, Linux ALSA/PipeWire, and macOS CoreMIDI without custom drivers).
- **Default Channel**: **MIDI Channel 1** (`status byte 0xB0` for CC, `0xC0` for Program Change). MORSE defaults to **Omni**, and users with multi-effect rigs can isolate MORSE to a dedicated channel (e.g., `Ch 2` or `Ch 5`) in `MIDI Settings`.
- **Reserved CCs (MUST NOT SEND for Controls)**: Never assign physical switches or pedals to **`CC 120..127`** (Channel Mode Messages). MORSE strictly rejects `CC 120..127`.

---

## 2. Canonical MORSE Control Change (CC) Map

The pedalboard firmware should default to MORSE's built-in **`MORSE Performance Default`** table so it works zero-config immediately upon plugging into REAPER:

| CC | Status Byte (Ch 1) | Function | Control Type | Recommended Values |
|---:|---|---|---|---|
| **11** | `0xB0 0x0B vv` | **Expression Pedal → `DEPTH`** | Continuous (10kΩ TRS pot) | `0..127` (hysteresis ±1 LSB, rate-limited ≤ 100 Hz) |
| **20** | `0xB0 0x14 vv` | `MIX` (Dry/Wet) | Continuous knob / Exp 2 | `0..127` |
| **21** | `0xB0 0x15 vv` | `GATE` | Continuous knob | `0..127` |
| **22** | `0xB0 0x16 vv` | `ATTACK` | Continuous knob | `0..127` |
| **23** | `0xB0 0x17 vv` | `RELEASE` | Continuous knob | `0..127` |
| **24** | `0xB0 0x18 vv` | `SWING` | Continuous knob | `0..127` |
| **25** | `0xB0 0x19 vv` | `STEPS` (`1..32`) | Rotary encoder / knob | `0..127` |
| **26** | `0xB0 0x1A vv` | `DIVISION` (`1/1..1/16D`) | Rotary encoder / knob | `0..127` |
| **27** | `0xB0 0x1B vv` | `SHAPE` (`LIN/SMTH/EXP/OPT`) | Rotary encoder / knob | `0..127` |
| **28** | `0xB0 0x1C vv` | `OUTPUT` (capped `≤ 0.0 dB` in default map) | Continuous knob | `0..127` |
| **29** | `0xB0 0x1D vv` | `STEREO OFFSET` | Rotary encoder / knob | `0..127` |
| **80** | `0xB0 0x50 vv` | **FS1 — `BYPASS`** | Momentary SPST footswitch | Press = `127`, Release = `0` |
| **81** | `0xB0 0x51 vv` | **FS2 — `BANK A / B`** | Momentary SPST footswitch | Press = `127`, Release = `0` |
| **82** | `0xB0 0x52 vv` | `CHAIN MODE` | Encoder / selector | `0..127` (`A/B/AB/AABB/AAAB/ABBA`) |
| **83** | `0xB0 0x53 vv` | `QUANTIZE` | Footswitch | Press = `127`, Release = `0` |
| **85** | `0xB0 0x55 vv` | **FS3 — `TAP TEMPO`** | Momentary soft-touch switch | Press = `127`, Release = `0` |
| **86** | `0xB0 0x56 vv` | **FS5 — `PREV PRESET`** | Momentary SPST footswitch | Press = `127`, Release = `0` |
| **87** | `0xB0 0x57 vv` | **FS4 — `NEXT PRESET`** | Momentary SPST footswitch | Press = `127`, Release = `0` |
| **88** | `0xB0 0x58 vv` | **FS6 — `RESTART PATTERN`** | Momentary SPST footswitch | Press = `127`, Release = `0` |
| **89** | `0xB0 0x59 vv` | `TOGGLE PERFORMANCE MODE` | Long-press / auxiliary switch | Press = `127`, Release = `0` |

---

## 3. Footswitch Electrical & Protocol Best Practices

1. **Always Send Clean Press (`127`) & Release (`0`) Pairs**:
   - Even if you want Toggle behavior in MORSE, configure physical hardware switches as **Momentary (`127` on press, `0` on release)**.
   - This allows the musician to switch between `Toggle`, `Momentary`, `Absolute`, and `Trigger` inside MORSE's UI without reflashing the ESP32!
2. **Hardware/Software Debounce**:
   - Apply a `15–25 ms` debounce window on mechanical SPST footswitches (`<= 5 ms` on soft-touch Tap Tempo switches for tight timing).
   - **Redundancy Safety**: Even if an external pedalboard repeats `127, 127, 127, 0`, MORSE's RT edge detector deduplicates identical high states (`Toggle` / `Trigger` fire once per physical press), and Tap Tempo rejects intervals `< 150 ms` as mechanical bounce.
3. **Avoid Continuous Polling Spam**:
   - Only emit a CC message when the quantized 7-bit value (`0..127`) **actually changes**! Never continuously stream unchanged CC frames in a tight loop.

---

## 4. Expression Pedal ADC Conditioning Guidelines

- **ADC Filtering**: Use a 10kΩ linear-taper TRS expression pedal (`Tip = Wiper`, `Ring = 3.3V`, `Sleeve = GND`) with a light EMA filter + `±1.5 LSB` hysteresis deadband before mapping to 7-bit `0..127`.
- **End-Stop Calibration**: Reserve `2%` deadzone at heel (`0`) and toe (`127`) so the musician can reliably hit exact `0` (0%) and `127` (100%) every time.
- **Rate Limiting**: Cap expression CC output at `60–100 Hz` (`10–16 ms` minimum interval between non-identical values) to keep USB-MIDI and DAW automation buses crisp and low-jitter.
- **Pickup Compatibility**: Because MORSE supports **Pickup / Soft Takeover**, the pedalboard does **not** need motorized feedback or host state readback when changing presets.

---

## 5. Program Change Specification

- Send standard 2-byte **Program Change**: `0xC0 <program>` (Ch 1), where `<program>` is `0..15` (corresponding to MORSE Factory Presets `01. CLASSIC CHOP` through `16. FRACTURED GLASS`).
- If a bank-up/down controller accidentally sends `16..127`, MORSE ignores out-of-range Program Changes safely without audio glitches.

---

## 6. Recommended Pedalboard Layouts

### Layout A — 2-Footswitch Mini (`Two Footswitches` Profile)
- **FS1**: `CC 80` (`BYPASS`, Toggle)
- **FS2**: `CC 81` (`BANK A/B`, Toggle)
- *(Optional TRS Expression Jack)*: `CC 11` (`DEPTH`)

### Layout B — 4-Footswitch Stage (`Four Footswitches` Profile)
- **FS1**: `CC 80` (`BYPASS`)
- **FS2**: `CC 81` (`BANK A/B`)
- **FS3**: `CC 85` (`TAP TEMPO` — soft-touch switch recommended)
- **FS4**: `CC 87` (`NEXT PRESET`)
- **EXP1**: `CC 11` (`DEPTH`)

### Layout C — 6-Footswitch Full Performance Rig (`MORSE Performance Default`)
- **Bottom Row**: **FS1** `CC 80` (`BYPASS`) · **FS2** `CC 81` (`BANK A/B`) · **FS3** `CC 85` (`TAP TEMPO`)
- **Top Row**: **FS4** `CC 86` (`PREV PRESET`) · **FS5** `CC 87` (`NEXT PRESET`) · **FS6** `CC 88` (`RESTART PATTERN`) — *Long-press FS6 (>700 ms): `CC 89` (`PERFORMANCE MODE`)*
- **EXP1**: `CC 11` (`DEPTH`) · **EXP2 (optional)**: `CC 20` (`MIX`) or `CC 28` (`OUTPUT ≤ 0 dB`)
