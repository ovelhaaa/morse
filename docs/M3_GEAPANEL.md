# MORSE M3.0 — GeaPanel Reusable UI Foundation (`v0.3.0 experimental`)

## 1. Purpose & Decoupling Strategy

In M3.0, the generic hardware UI toolkit inside `experiments/geastack-ui/src/geapanel/` was formally separated from MORSE-specific business logic (`core/`, `layout/`, `interaction/`, `controls/`). Every module inside `geapanel/` is:
- **100% MORSE-agnostic** (zero imports from `src/core/`, `src/layout/`, or `src/dsp/`).
- **100% GeaStack-strict** (compiles cleanly with `@geastack/compiler@1.0.101` without `--dynamic-fallback`, using flat typed arrays, numeric tokens, and zero per-frame closures or heap allocations).
- **100% Backend-agnostic** (emits pure numeric `RenderCommandBuffer` commands executed identically by VSTGUI `CDrawContext`, C++20 software rasterizer, and HTML5 Canvas 2D).

---

## 2. Module Inventory (`experiments/geastack-ui/src/geapanel/`)

| Module | Responsibilities | Key Exports |
|---|---|---|
| `DesignTokens.ts` | Hardware visual language tokens, border radii, typography alignment codes | `TOKEN_CHASSIS_BG`, `TOKEN_SURFACE_LIGHT`, `TOKEN_GRAPHITE_PANEL`, `TOKEN_DARK_PANEL`, `TOKEN_ORANGE`, `TOKEN_AMBER`, `TOKEN_GREEN`, `TOKEN_RED`, `RADIUS_CARD`, `RADIUS_CONTROL`, `RADIUS_PAD`, `RADIUS_POPOVER` |
| `Geometry.ts` | Allocation-free clamping and hit-testing primitives | `clamp01`, `clampRange`, `pointInRect`, `pointInCircle` |
| `DirtyRegion.ts` | Partial invalidation bounding-box accumulator | `DirtyRegion` (`markRect`, `markFull`, `clear`, `getWidth`, `getHeight`) |
| `PointerState.ts` | Cross-platform modifier flags & drag precision math | `POINTER_MOD_SHIFT/ALT/DOUBLE_CLICK/RIGHT_OR_CTRL`, `hasModifier`, `computeDragDeltaNorm` |
| `UiEvents.ts` | Fixed-capacity SoA consumable host event queue (`256` slots) | `UiEventQueue`, `UI_EVENT_BEGIN/CHANGE/END_PARAM_EDIT`, `UI_EVENT_SET_PARAM_INSTANT`, `UI_EVENT_STEP_EDIT`, `UI_EVENT_SELECT_BANK/PRESET` |
| `RenderCommandBuffer.ts` | Fixed SoA 13-opcode vector command list (`2048` cmds, `16384` text bytes, `4096` poly points) + `overflowCount` | `CMD_CLEAR`..`CMD_FILL_POLYGON` (`1..13`), `RenderCommandBuffer` (`strokePolyline`, `fillPolygon`, `drawArc`, `drawText`, `drawProgressBar`, etc.) |
| `HardwareWidgets.ts` | Reusable hardware panel widgets built solely on `RenderCommandBuffer` | `drawPanelCard`, `drawHardwareButton`, `drawMutedButton`, `drawSegmentedTrack`, `drawSegmentedItem`, `drawNumericDisplay`, `drawHardwareKnob`, `drawSegmentedMeter`, `drawEnvelopePlot` |

---

## 3. Polyline & Polygon Vector Extension (`opcodes 12 & 13`)

M3.0 extended `RenderCommandBuffer` with two dedicated vector-path opcodes to render continuous DSP modulation curves with zero per-segment command explosion:
- `CMD_STROKE_POLYLINE = 12`: References a contiguous slice `(offset, count)` inside `polyX[4096]` / `polyY[4096]`, stroking with `strokeWidth = p0` and `color`.
- `CMD_FILL_POLYGON = 13`: References a closed polygon slice `(offset, count)` inside `polyX[4096]` / `polyY[4096]` filled with `color` (including alpha blending).

Both opcodes are implemented across all three backends (`MorseVstguiRenderer.cpp`, `morse_rasterizer.cpp`, and `Canvas2DRenderer.ts`), reducing a 256-point shaded envelope plot to just **2 render commands** (`1` polygon fill + `1` polyline stroke) instead of 256 line commands.
