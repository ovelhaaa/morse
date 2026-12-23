# MORSE M3.0 — Design System (`v0.3.0 experimental`)

## 1. Visual Identity & Aesthetic Direction

MORSE M3.0 replaces the M2.7 prototype layout (`900×420`) with a cohesive **contemporary industrial hardware** faceplate (`1080×620` logical pixels, scalable `80%–200%`) inspired by tactile modular/desktop instruments (anodized aluminum chassis, recessed matte graphite displays, safety orange active accents, crisp hairline borders, zero glow slop, and zero raster background textures).

### Non-Negotiable Visual Constraints (Verified by Automated Test `U23`)
- **Zero neon cyan/purple/magenta glows** and zero dark-mode generic web dashboards.
- **Zero raster equipment/panel backgrounds** — 100% pure vector primitives emitted via `RenderCommandBuffer`.
- **Zero technology labels** (`GeaStack`, `VSTGUI`, `Steinberg`, `SDK`, `PoC`, `Canvas`, `Electron`, `WebView`) on the faceplate, overlays, or Info modal.
- **Original vector brand mark**: `32×32` dark graphite emblem displaying Morse dot-dash rhythm bars (`--`, `. - .`, `. . .`) in safety orange and warm cream.

---

## 2. Canonical Color Palette Tokens (`experiments/geastack-ui/src/geapanel/DesignTokens.ts`)

| Token | Hex | RGBA (`uint32`) | Role |
|---|---|---|---|
| `TOKEN_CHASSIS_BG` | `#E8E5DC` | `0xE8E5DCFF` | Outer warm anodized aluminum chassis |
| `TOKEN_SURFACE_LIGHT` | `#F2F0E9` | `0xF2F0E9FF` | Elevated hardware module card face |
| `TOKEN_SURFACE_SECONDARY` | `#D8D5CC` | `0xD8D5CCFF` | Recessed tracks, segmented wells, inactive controls |
| `TOKEN_GRAPHITE_PANEL` | `#25282A` | `0x25282AFF` | Primary graphite control bodies, rotary knob caps, muted pads |
| `TOKEN_DARK_PANEL` | `#1A1D1F` | `0x1A1D1FFF` | Deep numeric LCDs, Envelope viewport, dropdown/popover wells |
| `TOKEN_DARK_BORDER` | `#363A3D` | `0x363A3DFF` | Subtle hairline framing on dark displays & pads |
| `TOKEN_TEXT_DARK` | `#252729` | `0x252729FF` | Primary dark ink on light aluminum (contrast > 11:1) |
| `TOKEN_TEXT_LIGHT` | `#F1EFE8` | `0xF1EFE8FF` | High-legibility cream text on graphite/dark surfaces |
| `TOKEN_TEXT_SECONDARY` | `#A4A6A5` | `0xA4A6A5FF` | Secondary captions & subtle readouts on dark surfaces |
| `TOKEN_ORANGE` | `#F36A21` | `0xF36A21FF` | Primary musical activity, active step bars, Bank A, L envelope |
| `TOKEN_ORANGE_LIT` | `#FF8A3D` | `0xFF8A3DFF` | Accent crown, active playhead beacon, hovered active elements |
| `TOKEN_ORANGE_PRESSED` | `#CB4F12` | `0xCB4F12FF` | Pressed state & high-contrast Bank B title on light aluminum |
| `TOKEN_AMBER` | `#F2AD42` | `0xF2AD42FF` | Tie bridges, Ratchet badges (`x2/x3/x4`), Bank B, Stereo R curve |
| `TOKEN_GREEN` | `#72A875` | `0x72A875FF` | Host Sync `DAW LOCK`, `RUN` LED, `ACTIVE` status, `Q: BAR` |
| `TOKEN_RED` | `#D65745` | `0xD65745FF` | `BYPASS` engaged, `STAC` staccato strips & warning affordances |

---

## 3. Spatial Architecture & Proportions (`1080 × 620`)

| Region | Bounds (`y`, `h`) | Contents |
|---|---|---|
| **A. Header** | `y = 0..64` (`64 px`) | Morse emblem + `MORSE` / `RHYTHMIC AMPLITUDE SEQUENCER`, Preset `<` / Dropdown (`*` modified) / `>` / `REV`, Bank `A / B` (editing vs playing green dot vs quantized pending ring), `UNDO` / `REDO`, `ACTIVE / BYPASS`, `INFO` |
| **B. Primary Controls** | `y = 74..258` (`184 px`) | 4 hardware sub-cards: **Clock & Sync** (BPM LCD, `DAW LOCK`/`SYNC ON`/`INT CLK`, `TAP TEMPO`, bidirectional `< [1/16] >` Division, live `STEP ms \| CYCLE s`), **Amplitude** (`DEPTH`, `MIX`, `OUTPUT`), **Envelope** (`GATE`, `ATTACK`, `RELEASE`, `LIN/SMTH/EXP/OPT`), **Groove & Stereo** (`SWING`, `STEPS 1..32`, `OFFSET +0..31`, `LINK/OFFS/INV/L/R`) |
| **C. Rhythm Envelope** | `y = 268..364` (`96 px`) | Real canonical DSP cycle amplitude curve (`256` points), shaded polygon fill, step-grid hairlines (reflecting Swing), L (orange) + R (amber) dual curves in stereo modes, neutral gray when bypassed, live playhead vertical marker |
| **D. Step Sequencer** | `y = 374..574` (`200 px`) | Dominant focal anchor: `16` vertical pads (`54×144 px`) grouped in 4-step beats (`+8 px` group gap + beat underlines), `1-16 / 17-32` paging, `L / R` channel selector (Independent mode), `PATTERN TOOLS`, proportional level bars, `ACC` crown, `STAC` narrowed bar + clickable bottom strip, `x2/x3/x4` ratchet badges & pulse cuts, amber Tie bridges (`1-2`, beat gaps, `16->17`, circular wrap) |
| **E. Footer** | `y = 582..614` (`32 px`) | Contextual live hint & parameter readout, 6-segment `CHAIN` (`A / B / AB / AABB / AAAB / ABBA`), `Q: BAR / Q: IMM` toggle, live segmented stereo `L / R` envelope meters + cycle progress hairline |

---

## 4. Scaling & HiDPI Matrix

- **Logical Base Size**: `1080 × 620` (`100%`).
- **Supported Scale Range**: `80%` (`864 × 496`) to `200%` (`2160 × 1240`) with continuous aspect-preserving host resize (`MorseVstguiEditor::checkSizeConstraint`) and `IPlugViewContentScaleSupport` (`setContentScaleFactor`).
- **Verified Offscreen C++20 Captures**: `100%` (`1080×620`), `150%` (`1620×930`), and `200%` (`2160×1240`) visually inspected in `experiments/geastack-ui/artifacts/m3_captures/`.
