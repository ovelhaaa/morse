# MORSE Preset Format Specification (v1)

MORSE presets are stored as versioned, strictly validated JSON documents. Audio source selections, microphone permissions, loaded local audio files, and live monitoring states are intentionally excluded from presets.

## Single Preset Export Envelope

```json
{
  "format": "morse-preset",
  "version": 1,
  "exportedAt": "2026-12-19T12:00:00.000Z",
  "preset": {
    "id": "user-1766145600000",
    "name": "MORSE CODE USER",
    "category": "User",
    "description": "Saved user rhythmic preset.",
    "isFactory": false,
    "version": 1,
    "params": {
      "bpm": 122.0,
      "division": "1/16",
      "length": 16,
      "swing": 0.5,
      "gate": 0.72,
      "attackMs": 2.0,
      "releaseMs": 4.5,
      "depth": 1.0,
      "shape": "smooth",
      "outputDb": 0.0,
      "mix": 1.0,
      "stereoMode": "linked",
      "stereoOffset": 0,
      "monoToStereo": false,
      "chainMode": "A",
      "quantizeBankSwitch": true
    },
    "patterns": {
      "A": { "L": [/* 32 Step objects */], "R": [/* 32 Step objects */] },
      "B": { "L": [/* 32 Step objects */], "R": [/* 32 Step objects */] }
    }
  }
}
```

## Preset Bank Export Envelope

```json
{
  "format": "morse-preset-bank",
  "version": 1,
  "exportedAt": "2026-12-19T12:00:00.000Z",
  "presets": [ /* Array of MorsePreset objects */ ]
}
```

## Step Object Schema

Each channel stores all 32 steps (`MAX_STEPS = 32`) so inactive steps outside the current `length` are preserved when reducing and later expanding pattern length.

| Field | Type | Range / Rule |
| --- | --- | --- |
| `enabled` | `boolean` | Active (`true`) or muted (`false`) |
| `tieToNext` | `boolean` | Valid only when current and next active step are both enabled with `ratchet === 1` |
| `level` | `number` | Clamped to `[0.0, 1.0]` |
| `ratchet` | `number` | Integer clamped to `[1, 4]` |
| `gateOverride` | `number \| null` | `null` (use global gate) or clamped to `[0.01, 1.0]` |

## Validation & Sanitization

On import (`src/state/persistence.ts`), `validateAndSanitizePreset` enforces:

1. Numeric finiteness check and strict range clamping for every parameter (`bpm ∈ [30, 300]`, `length ∈ [1, 32]`, `swing ∈ [0.5, 0.75]`, `gate ∈ [0.01, 1.0]`, `attackMs ∈ [0.1, 150]`, `releaseMs ∈ [0.1, 250]`, `depth ∈ [0, 1]`, `mix ∈ [0, 1]`, `outputDb ∈ [-24, 12]`, `stereoOffset ∈ [0, 31]`).
2. Enum allow-listing for `division`, `shape`, `stereoMode`, and `chainMode`.
3. Full tie consistency normalization across all 4 stored pattern buffers (`A.L`, `A.R`, `B.L`, `B.R`).
