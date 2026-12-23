# MORSE M3.0 — Tactile Interaction & Musical Workflow Specification (`v0.3.0 experimental`)

## 1. Pointer & Modifier Contract

MORSE M3.0 defines an explicit, platform-independent modifier bitmask (`experiments/geastack-ui/src/geapanel/PointerState.ts`) translated identically by VSTGUI (Windows Win32 + Linux X11) and Web Canvas 2D:

| Bit | Constant | Meaning |
|---:|---|---|
| `1` | `POINTER_MOD_SHIFT` | `4×` fine drag precision on knobs/BPM; `Accent` toggle on step pads; reverse cycle on Division box |
| `2` | `POINTER_MOD_ALT` | `Staccato` toggle on step pads |
| `4` | `POINTER_MOD_DOUBLE_CLICK` | Reset knob or internal BPM to canonical default |
| `8` | `POINTER_MOD_RIGHT_OR_CTRL` | Open Contextual **Step Inspector** popover on any step pad |

---

## 2. Control-by-Control Gesture Matrix (Verified by `U01–U22`)

### Rotary Knobs (`Depth`, `Mix`, `Output`, `Gate`, `Attack`, `Release`, `Swing`)
- **Vertical Drag**: Emits strict VST3 automation sequence `Begin -> Change* -> End` (`U02`).
- **Shift + Drag**: Exact `4×` fine-resolution sensitivity (`U03`).
- **Double-Click**: Resets parameter to canonical default (`Depth 100%`, `Mix 100%`, `Output 0.0 dB`, `Gate 75%`, `Attack 2.0 ms`, `Release 4.5 ms`, `Swing 0%`).
- **Mouse Wheel**: Smooth `5%` increments with complete `Begin -> Change -> End` brackets.
- **Hover**: Updates hover ring + footer contextual hint with **zero** outgoing parameter edits (`U01`).

### Clock, Sync, Tap Tempo & Division
- **Host Sync Locked (`DAW LOCK`)**: BPM display turns green (`HOST LOCKED`) and locks out manual drag/wheel/tap edits so DAW tempo is never fought (`U04`).
- **Internal Clock (`INT CLK`)**: BPM display is editable via vertical drag, mouse wheel, double-click (`120.0 BPM`), or **Tap Tempo** (`TAP TEMPO` button using monotonic UI wall-clock `setTimeMs()`, averaging up to 4 taps with `2000 ms` timeout, verified exact at `120.0` & `150.0 BPM` in `U04`).
- **Bidirectional Division (`< [1/16] >`)**: Full 14-option list (`1/1`..`1/16D`) navigated cleanly forward/backward via `<`, `>`, click, or `Shift+Click` (`U05`).

### Step Sequencer (Dominant Focal Workspace)
- **Single Click on Pad**: Toggles step `ON <-> OFF`, preserving custom step level and automatically cleaning adjacent Ties on mute (`U10`).
- **Horizontal Drag Painting**: Moving horizontally (`|dx| > |dy|` past deadzone) locks into paint mode using the initial step's target state (all painted ON or all erased OFF) with **zero re-toggle flicker** on re-entry (`U11`).
- **Vertical Drag Level Editing**: Moving vertically (`|dy| > |dx|` past deadzone) locks into continuous amplitude editing (`10%–100%`) without painting neighbor steps (`U12`).
- **Tie Bridge Click**: Toggles `tieToNext` on adjacent gaps, widened 4-step beat-group gaps, cross-page `16 -> 17` connector, and circular loop wrap (`N -> 1`), enforcing canonical articulation invariants (`U13`, `M07–M18`).
- **Staccato (`Alt+Click` or Bottom Strip Click)**: Toggles short `25%` gate articulation while cleaning outgoing ties (`U14`).
- **Accent (`Shift+Click`)**: Toggles between Normal (`85%`) and Accent (`100%`) preserving Staccato (`U14`, `M04`).
- **Right-Click (`Step Inspector` Popover)**: Anchored cleanly above the clicked pad (`252×188 px`) with `ACTIVE/MUTED`, `STACCATO`, `TIE NEXT`, `LEVEL` slider, `GATE` override slider + `GLOB` auto-reset, and `RATCHET 1x / 2x / 3x / 4x` segmented selector (`U15`).

### Pattern Tools, Banks, Presets & Local Undo/Redo
- **Pattern Tools Popover**: 12 one-click operations (`CLEAR`, `FILL`, `INVERT`, `SHIFT <`, `SHIFT >`, `REVERSE`, `COPY A>B`, `COPY B>A`, `SWAP A/B`, `RANDOM`, `EUCLID 5`, `EUCLID 7`) emitting atomic step batches (`U19`).
- **Preset Bar**: `<` / `>` stepping, 2×8 16-preset dropdown browser, amber `*` modified indicator after manual edits, and `REV` revert action (`U07`).
- **Bank A / B vs Chain**: Switching Bank A/B strictly maps to `kParamPattern` and preserves `Chain Mode` (`A / B / AB / AABB / AAAB / ABBA`) (`U08`).
- **Local 32-Step Undo / Redo**: Every complete user gesture (including multi-step drag paints or Pattern Tool operations) pushes **1** checkpoint onto the non-RT fixed ring buffer (`32` levels) and emits synchronized step updates on Undo/Redo (`U20`).
- **Info / About Modal**: Compact reference of hardware shortcuts (`v0.3.0`) blocking background clicks while open (`U21`).
