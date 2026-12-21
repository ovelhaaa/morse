# M2 Plugin State, Presets & Web JSON Interchange (`MorsePluginState.h`)

## 1. Stable Parameter Map (`MorseParameterIds.h`)
All **19 plugin parameters** use permanent numeric IDs (`100..118`) decoupled from array order:
- `100` Bypass (`bool`, `kIsBypass`), `101` Sync Mode (`Internal`/`Host Sync`), `102` BPM (`30..300`, linear), `103` Division (`0..13`, 14 stepped divisions), `104` Steps (`1..32`), `105` Gate (`0.01..1.0`), `106` Attack (`0.1..150 ms`, **logarithmic** matching `src/state/parameters.ts`), `107` Release (`0.1..250 ms`, **logarithmic**), `108` Depth (`0..1`), `109` Shape (`Linear/Smooth/Exponential/Optical`), `110` Swing (`0.50..0.75`), `111` Mix (`0..1`), `112` Output (`-24..+12 dB`), `113` Stereo Mode (`Linked/Offset/Inverse/Independent`), `114` Stereo Offset (`0..31`), `115` Pattern Bank (`A/B`), `116` Chain Mode (`A/B/AB/AABB/AAAB/ABBA`), `117` Quantize Switch (`Off/On`), `118` Factory Preset (`0..15`, `kIsProgramChange`).

## 2. Canonical Factory Preset Synchronization (`MorseFactoryPresets.h`)
- Auto-generated directly from `src/presets/factoryPresets.ts` via `tools/geastack/generate-presets-header.ts` (`npm run m2:presets:generate`).
- Contains all **16 factory presets** (default index `2`: `03. MORSE CODE`), including Euclidean Bjorklund patterns (`13. EUCLID FIVE`) and independent stereo weaves (`16. FRACTURED GLASS`), tagged with source SHA-256 (`a112c92db52a...`).
- CI runs `npm run m2:presets:check` on every PR so Web and Native factory presets can never drift.

## 3. Versioned Binary State Format (`MRSE` v1)
Fixed little-endian layout (`1,784` bytes total):
- `[0..3]` Magic bytes `'M','R','S','E'`
- `[4..7]` Format version (`uint32 = 1`)
- `[8..11]` Parameter count (`uint32 = 19`)
- `[12..15]` Flags (`bit 0 = monoToStereo`)
- `[16..243]` `19 × (uint32 paramId + float64 plainValue)` — ID-keyed for forward compatibility
- `[244..1779]` `4 × 32 × 12 B` step tables (`Bank A L`, `Bank A R`, `Bank B L`, `Bank B R`: `enabled`, `tieToNext`, `ratchet`, pad, `float32 level`, `float32 gateOverride`)
- `[1780..1783]` Trailing **CRC-32** over all preceding bytes.

### Corruption & Validation Guards (`V21`)
`deserializePluginStateBinary()` validates length, magic, CRC-32, version, parameter count (`<= 256`), and clamps every parameter & step into valid ranges before committing to `outState`. Verified rejection of:
- Bit-flipped payload -> `BadChecksum`
- Truncated buffer (`0..size-1`) -> `Truncated`
- Bad magic -> `BadMagic`
- Future version (`v99` with valid CRC) -> `UnsupportedVersion`
- Audio recall after `getStateBinary()` -> `setStateBinary()` -> **`0` bit mismatches**.

## 4. Web MORSE JSON Interchange (`V22`)
`exportPluginStateToWebJson()` and `importPluginStateFromWebJson()` convert directly between `MorsePluginStateData` and Web MORSE's `MorsePreset` JSON schema (`version: 1`). Verified clean round-trip across 6 distinct factory presets (straight, tied, ratchets, Euclidean, odd-7, independent stereo) plus rejection of malformed JSON.
