# MORSE M2.7.1 — End-to-End GUI-to-Audio Validation (`E01–E15`)

## 1. Signal Path Audited

Every test in `plugin/tests/M271EndToEndAudioTests.cpp` exercises the **full real native chain**:

```
Pointer Gesture (x, y, modifiers)
  -> GeaStack-Compiled TS UI (MorseMiniUiInstance)
    -> UiEventQueue drain
      -> Atomic Step Batch / Parameter Dispatch (MorseUiEventDispatcher contract)
        -> MorsePluginEngine (lock-free TripleBuffer -> morse_c_api -> GeaStack C++20 DSP)
          -> Real Stereo Audio Output (RMS, peak, envelope continuity, bit-exact diff)
```

## 2. Minimal Ergonomic Refinements Verified

- **Shift Fine-Drag (`modifiers & 1`)**: 4× finer incremental drag (`dragLastY` tracked with zero jump when toggling Shift mid-drag).
- **Double-Click Reset (`modifiers & 4`)**: Resets knobs to canonical default or steps to clean active state.
- **Right-Click / Ctrl+Click Ratchet (`modifiers & 8`)**: Cycles `1x -> 2x -> 3x -> 4x -> 1x` with `x2/x3/x4` visual badge.
- **Clickable Tie Bridges**: Direct hit-areas between adjacent steps, including `16 -> 17` across pages and circular wrap `(len - 1) -> 0`, with emerald continuation visual bridge and hover affordance.
- **Live Drag Readout & Bank Feedback**: High-contrast floating value readout during drag, pending quantized bank ring, and high-contrast playhead indicator.
- **Host Dirty Hygiene**: `IComponentHandler2::setDirty(true)` is invoked strictly on user-initiated GUI edits and **never** during `setComponentState()` restore or mouse hover.

## 3. Verification Results (`E01–E15`)

| Scenarios | What Was Measured on Real Audio Output | Result |
|---|---|---:|
| `E01–E04` | Depth drag (0% -> 100% modulation depth delta), Gate drag (RMS increase), Mix/Bypass transparency, Double-click reset, Shift 4× fine-drag precision | **PASS** |
| `E05–E10` | Step toggle, atomic Tie bridge click (eliminates silence gap between step 0 and 1), Alt+Click Staccato (reduces RMS vs Tie), Right-click Ratchet, Bank A/B & Chain isolation, Division & Preset recall | **PASS** |
| `E11–E15` | `getStateBinary()`/`setStateBinary()` bit-exact audio recall (`maxDiff = 0.0`) after GUI Tie+Staccato+Ratchet edits, zero-dirty restore (`0` outgoing UI events), Host Sync playhead & `effectiveBpm`, zero-hover edits, headless audio continuity when editor destroyed | **PASS** |

**Total**: `3/3 groups (E01–E15) PASS` locally on native C++20 compact build.
