# MORSE M3.0 — UI Architecture (`v0.3.0 experimental`)

## 1. Single Canonical TypeScript UI Source -> Multiple Native & Web Backends

MORSE M3.0 maintains the strict single-source architecture established in M2.7 and elevates it to a production-grade industrial plugin UI with **zero JUCE, zero Electron, zero WebView, and zero manual C++ UI reimplementation**:

```text
experiments/geastack-ui/src/
├── geapanel/                       # Reusable, MORSE-agnostic hardware UI toolkit
│   ├── DesignTokens.ts             # Canonical hardware palette, radii, metrics
│   ├── Geometry.ts                 # Clamping, hit-test primitives (rect, circle)
│   ├── DirtyRegion.ts              # Union partial-invalidation bounding box
│   ├── PointerState.ts             # Cross-platform modifiers (Shift/Alt/Dbl/Right)
│   ├── UiEvents.ts                 # Fixed SoA consumable outgoing event queue (256 slots)
│   ├── RenderCommandBuffer.ts      # Fixed SoA 13-opcode vector command buffer + overflow counter
│   └── HardwareWidgets.ts          # Knobs, buttons, segmented bars, numeric LCDs, meters, envelope plot
├── core/
│   ├── MorseMiniState.ts           # Complete UI state, 4x32 banks, 32-level Undo/Redo, Tap Tempo, EnvelopeCache
│   ├── MorseArticulation.ts        # Canonical Tie/Staccato/Ratchet/Accent normalization rules
│   ├── MorsePatternTools.ts        # Clear/Fill/Invert/Shift/Reverse/Copy/Swap/Random/Euclidean
│   └── MorseEnvelopePreview.ts     # Exact mirror of src/dsp/Envelope.ts::sampleCycleEnvelopeCurve()
├── layout/
│   └── MorseLayout.ts              # Canonical 1080x620 geometry & hit-target IDs
├── interaction/
│   └── MorseMiniController.ts      # Pointer, drag-paint, level-drag, popovers, wheel, tap tempo
├── controls/
│   └── MorseMiniRenderer.ts        # Emits 448..488 vector commands per frame with 0 heap allocs
├── rendering/
│   └── Canvas2DRenderer.ts         # Web Canvas 2D backend (13 opcodes)
└── morse_ui_entry.ts               # GeaStack compilation root (strict, NO --dynamic-fallback)
```

### Backends Consuming the Exact Same `RenderCommandBuffer`
1. **Native VST3 / VSTGUI (`plugin/gui/vstgui/MorseVstguiRenderer.cpp`)**: Translates all 13 opcodes directly into native `VSTGUI::CDrawContext` vector paths (Direct2D/GDI+ on Windows, Cairo/Pango on Linux), with dirty-rect culling and `IPlugViewContentScaleSupport` (`80%–200%`).
2. **Native C++20 Offscreen Rasterizer (`experiments/geastack-ui/native/morse_rasterizer.cpp`)**: Zero-dependency anti-aliased RGBA8888 software rasterizer + PNG writer used for automated headless regression captures (`01..10`) and CI verification.
3. **Web Native Editor Preview (`src/components/NativeEditorPreview.tsx`, `?view=native-editor` / `/native-preview`)**: Renders the **exact same** TypeScript `MorseMiniState`, `MorseMiniController`, `MorseMiniRenderer`, and `RenderCommandBuffer` onto HTML5 Canvas 2D with `80%–200%` scale switching and live Web AudioWorklet DSP or simulated transport, while leaving the existing Web App (`src/App.tsx`) untouched.

---

## 2. Strict Thread Isolation & Real-Time Safety

- **Audio Thread (`MorsePluginEngine::process`)**: Executes purely on the GeaStack-compiled DSP (`libmorse_geastack`), wait-free `TripleBuffer` snapshots, and lock-free `AtomicTelemetryMailbox`. It holds **zero** references to UI state, UI mutexes, VSTGUI views, or `MorseMiniUiInstance`.
- **UI / Message Thread (`MorseMiniUiInstance`)**: Runs exclusively on the host GUI thread. Outgoing user gestures enqueue into the fixed `UiEventQueue` (`256` slots) and are drained by `MorseVstguiView` into VST3 `beginEdit / performEdit / endEdit` calls or non-RT `IMessage` step updates.
- **Host -> GUI Silent Sync**: `setHostParameter`, `syncStep`, and `updateTelemetry` **never** emit outgoing `UiEvents`, guaranteeing zero automation feedback loops and zero spurious edits on hover or preset restore (`U01`, `E14`).
- **Zero-Cost Closed Editor**: The 30 FPS telemetry/repaint timer exists only while `MorseVstguiEditor::attached()` is active (`0.0 µs` CPU when the plugin window is closed).

---

## 3. Buffer Capacities & Overflow Protection

| Buffer | Capacity (M3.0) | Worst-Case Measured Usage | Headroom |
|---|---:|---:|---:|
| `MAX_RENDER_COMMANDS` | `2,048` | `488` (Pattern Tools) | `4.2×` |
| `MAX_TEXT_ARENA_CHARS` | `16,384` | `786` (Preset Dropdown) | `20.8×` |
| `MAX_POLY_POINTS` | `4,096` | `516` (Dual Stereo L+R Curves) | `7.9×` |
| `MAX_UI_EVENTS` | `256` | `<= 128` (32-step Undo/Redo batch) | `2.0×` |
| `overflowCount` | Explicit guard | **`0`** across all states & overlays (`U25`) | Verified |

---

## 4. Web vs Native GeaStack C++20 Equivalence (`U24`)

Automated test `U24` (`src/tests/m3-ui.test.ts`) compares the Web TypeScript `RenderCommandBuffer` against `experiments/geastack-ui/artifacts/m3_native_snapshot.json` emitted by the GeaStack-compiled C++20 binary (`morse_ui_entry.cpp`, `18,794` lines, compiled with `@geastack/compiler@1.0.101` without `--dynamic-fallback`):

- `cmdCount`: **`448 === 448`**
- `textArenaUsed`: **`564 === 564`**
- `polyUsed`: **`258 === 258`**
- `overflowCount`: **`0 === 0`**
- `opcodeHistogram[0..15]`: **100% identical**
- `textArena` byte-for-byte string: **100% identical**
- `envCurveL[0..255]`: **`maxAbsDiff < 1e-6`**
