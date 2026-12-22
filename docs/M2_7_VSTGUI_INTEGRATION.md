# M2.7 Native VSTGUI Vector Integration

## 1. Architecture Overview

MORSE v0.2.7 transforms the M2.6 offscreen proof of concept into a real, host-embedded native VST3 editor without JUCE, WebView, Electron, or full-frame software bitmap blitting:

```
Canonical TS UI (experiments/geastack-ui/src/)
  ├─ GeaPanel core: Geometry, Color, RenderCommandBuffer, UiEvents, Widgets
  └─ MORSE UI: MorseTheme, MorseLayout, MorseMiniState, MorseMiniController, MorseMiniRenderer
         │
         ▼  @geastack/compiler@1.0.101 (strict AOT, ZERO --dynamic-fallback)
experiments/geastack-ui/native/generated/morse_ui_entry.cpp (8,891 lines)
         │
         ▼  MorseMiniUiInstance (morse_ui_bridge.cpp, zero per-frame allocs)
CommandSnapshot (11 vector opcodes + 8 KB text arena) + DirtyRect + UiEventQueue
         │
         ├──► VSTGUI Vector Backend (plugin/gui/vstgui/) ──► Host DAW Window
         │      • MorseVstguiEditor (Steinberg::Vst::VSTGUIEditor + IPlugViewContentScaleSupport)
         │      • MorseVstguiView (VSTGUI::CView, modern onMouse*Event, partial invalidRect)
         │      • MorseVstguiRenderer (direct CDrawContext vector drawing + CFontDesc cache)
         │      • Linux: X11 Window + Steinberg IRunLoop + Cairo/Pango
         │      • Windows: Win32 HWND + Direct2D (configured in CI; UNVERIFIED locally)
         │
         ├──► Web Canvas 2D Backend (experiments/geastack-ui/web/)
         └──► Offscreen C++20 RGBA8888 Rasterizer (automated regression testing)
```

## 2. Explicit CMake Backend Selector (`MORSE_GUI_BACKEND`)

`plugin/CMakeLists.txt` exposes a single explicit backend switch:
- `MORSE_GUI_BACKEND=NONE` (default for Generic release): compiles zero UI/VSTGUI/X11 code; `createView()` returns `nullptr`; binary is **2.2 MB** linking only `libc/libm/libstdc++/libgcc_s`.
- `MORSE_GUI_BACKEND=VSTGUI` (default for GUI release): links `vstgui_support` + `MorseVstguiEditor/View/Renderer` + `morse_ui_bridge.cpp`; embeds directly into the host DAW window; binary is **3.6 MB**.
- `MORSE_GUI_BACKEND=OFFSCREEN`: preserves the legacy M2.6 offscreen test view.

## 3. Pure Vector Drawing via `VSTGUI::CDrawContext`

`MorseVstguiRenderer::render()` translates all 11 canonical `RenderCommand` opcodes directly to native `VSTGUI::CDrawContext` calls (Cairo/Pango on Linux, Direct2D on Windows):
- `kCmdClear`, `kCmdFillRect`, `kCmdStrokeRect`, `kCmdFillRoundedRect`, `kCmdStrokeRoundedRect` (via `CGraphicsPath::addRoundRect`)
- `kCmdFillCircle`, `kCmdStrokeCircle`, `kCmdDrawArc` (via `CGraphicsPath::addArc` with scale-aware stroke width)
- `kCmdDrawLine`, `kCmdDrawProgressBar`
- `kCmdDrawText` (using cached `CFontDesc` instances keyed by `(pixelSize, bold)` — zero per-frame font allocations)
- **Viewport Culling**: commands outside `updateRect` are skipped immediately, pairing cleanly with `MorseVstguiView::invalidateFromDirtyRegion()` partial `invalidRect()` invalidation.
- **Zero software bitmap blitting**: `MorseVstguiRenderer` never allocates or uploads a software RGBA framebuffer.

## 4. Lifecycle, Timer Discipline & Upstream VSTGUI4 Linux Cairo-XCB Fix

- **Open-Only Refresh Timer**: `CVSTGUITimer` runs at 33 ms (~30 FPS) strictly between `open()` and `close()`. When the editor is closed, timer CPU usage is **0.0 us** and `plugFrame->timers` is verified empty.
- **Proportional Resize & HiDPI**: `canResize()` returns `kResultTrue`; `checkSizeConstraint()` locks aspect ratio `900:420` across `675x315` (75%) to `1800x840` (200%); `IPlugViewContentScaleSupport::setContentScaleFactor()` handles 100%–200% host scaling.
- **Critical Upstream VSTGUI4 Linux Bug Found & Fixed**:
  - During the 100 real X11 open/close stress test, reopening an editor after closing the last X11 window aborted inside Cairo (`cairo-xcb-screen.c:219: _get_screen_index: Assertion '!"reached"' failed`).
  - **Root cause**: Unlike `waylandplatform.cpp:140`, VSTGUI4's `x11platform.cpp` calls `xcb_disconnect(xcbConnection)` on `useCount == 0` **without** calling `cairo_device_finish()`. When the next `xcb_connect()` reuses the freed `xcb_connection_t*` heap address, Cairo hits a stale entry in `_cairo_xcb_connections` pointing to freed `xcb_screen_t*` structs.
  - **Fix (`MorseVstguiEditor::close()`)**: Ref-count open Linux editors (`g_openLinuxEditors`); when closing the last open editor (`g_openLinuxEditors == 1`), obtain the active `CairoGraphicsDevice` from `linuxFactory->getCairoGraphicsDeviceFactory().getDeviceForScreen(0)` and call `cairo_device_finish(dev->get())` immediately before `frame->close()`.
  - **Result**: **100/100 real X11 open/close cycles** AND **4 concurrent X11 editor windows** pass with 0 crashes, 0 leaked timers, and 0 leaked X11 FDs.

## 5. Real Xvfb X11 Host Window Verification (`VstguiHostWindowTest`)

Executed against the real compiled VSTGUI `MORSE.so` inside a live `Xvfb :99` X11 server (`1920x1080x24`, DejaVu Sans via Fontconfig):

- **Result**: **28 passed, 0 failed**
- **Verified Behaviors**:
  - Real `dlopen("MORSE.so")` -> `GetPluginFactory` -> Processor + Controller + `IConnectionPoint::connect`
  - `IPlugView::isPlatformTypeSupported("X11EmbedWindowID") == kResultTrue`
  - Real X11 `XCreateSimpleWindow` + `IPlugView::attached()` + Steinberg `IRunLoop`
  - Synthetic X11 hover across knobs/header/grid -> **0 host parameter edits**
  - Synthetic X11 click on Bank B with `Chain=AABB` -> `kParamPattern=1`, `kParamChain=AABB` preserved
  - Synthetic X11 vertical drag on Depth knob -> `beginEdit -> performEdit -> endEdit`
  - Synthetic X11 click on Step pad #1 -> `IMessage` (`MorseStepEdit`) persisted in `Processor::getState()`
  - 100 real X11 open/close cycles -> **0 leaked timers, 0 leaked X11 FDs**
  - 4 concurrent X11 editor windows open simultaneously -> rendered & closed cleanly
- **Real `XGetImage` X11 Framebuffer Captures** (all visually inspected, non-blank `0.92..0.93` non-background pixel ratio — NOT offscreen renders and NOT AI-generated):
  - `experiments/geastack-ui/artifacts/vstgui_x11_default.png` (900×420, 100%, Bank A default `03. MORSE CODE`)
  - `experiments/geastack-ui/artifacts/vstgui_x11_bank_b_edited.png` (900×420, 100%, Bank B active, `CHAIN AABB` preserved, Depth dragged to 66%, Step 1 edited)
  - `experiments/geastack-ui/artifacts/vstgui_x11_150pct.png` (1350×630, 150% HiDPI vector scale)
  - `experiments/geastack-ui/artifacts/vstgui_x11_200pct.png` (1800×840, 200% HiDPI vector scale)
