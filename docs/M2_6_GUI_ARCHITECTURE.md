# MORSE M2.6 — Native GUI Architecture Evaluation & Shared PoC Design

## 1. Candidate Architectures Investigated

### Architecture A — Full GeaStack GUI (`@geastack/engine` + `@geastack/windows` / `@geastack/linux`)
- **Classification**: **`NO-GO`** for VST3 plugin.
- **Hard Technical Blockers (Empirically Verified via Source Inspection)**:
  1. **Process-wide singletons**: `@geastack/engine/ui/document.h:47` (`static Document& instance()`), `win32_main.cpp:96` (`HWND g_window`), `win32_display.cpp:50` (`g_framebuffer`), `rpios_display.cpp:69-74` (`SDL_Window* g_window`, `g_framebuffer`). Multiple simultaneous MORSE instances in one DAW process collide immediately.
  2. **Standalone executable & blocking event loop**: Owns `wWinMain` / `rpios_main` and its own OS message loop (`CreateWaitableTimerExW` + `DispatchMessageW` / SDL2 loop); cannot embed inside a host-owned VST3 parent `HWND` / `X11 Window` / `NSView`.
  3. **Heavy/non-portable Linux deps**: `@geastack/linux` targets Raspberry Pi OS / Sailfish OS via SDL2 (`libsdl2-dev`, `libcurl4-openssl-dev`, `libfreetype-dev`), not desktop DAW X11/Wayland child windows.
  4. **Process-global DPI calls**: `win32_main.cpp:871` calls `SetProcessDpiAwarenessContext()`, which is unsafe inside a DAW-hosted DLL.

### Architecture B — GeaStack UI Logic + Native Renderer (Implemented & Proven in M2.6)
- **Classification**: **`GO (Recommended for M3)`** (paired with a thin OS-native presenter / GPU or VSTGUI `CDrawContext` surface).
- **Architecture**:
  ```
  Canonical TypeScript UI Core (experiments/geastack-ui/src/)
    ├── theme/MorseTheme.ts            (colors, packed 0xRRGGBBAA tokens)
    ├── layout/MorseLayout.ts          (900x420 logical geometry + hit rects)
    ├── core/MorseMiniState.ts         (multi-instance flat typed-array state)
    ├── rendering/RenderCommandBuffer.ts (fixed 1024-cmd flat typed arrays + 4KB ASCII arena)
    ├── controls/MorseMiniRenderer.ts  (pure TS command generator: header, knobs, 16-step grid)
    └── interaction/MorseMiniController.ts (hit testing, knob drag, step/tie/bank/bypass edits)
          │
          ├──► Web Backend: experiments/geastack-ui/web/canvas2dRenderer.ts (HTML Canvas 2D)
          ├──► Native C++20 Backend (compiled via @geastack/compiler@1.0.101, 0 refusals, 0 boxed):
          │       ├── experiments/geastack-ui/native/morse_ui_bridge.{h,cpp}
          │       ├── experiments/geastack-ui/native/morse_rasterizer.{h,cpp} (RGBA8888 AA + PNG)
          │       └── plugin/gui/vst3/MorseExperimentalPlugView.{h,cpp} (IPlugView + DPI scale)
          └──► Future Embedded Backend: thin SPI/DMA driver consuming the exact same CommandBuffer
  ```
- **Proven Strengths**:
  - **100% Native GeaStack Compilation**: `5,516 / 5,516` carriers native, **`0` boxed**, **`0` refusals**, **`certified: true`**, **no `--dynamic-fallback`**, `4,440` lines of C++20.
  - **Strict Multi-Instance Safety**: Every editor owns an independent `MorseUiSlot` + `CommandSnapshot` + `Framebuffer`; `4` concurrent VST3 `IPlugView`s and `8` concurrent native instances verified with zero cross-talk.
  - **Zero Per-Frame Heap Allocations**: Verified via `--wrap=malloc/calloc/realloc/free` (`0` allocs/frame for both GeaStack command gen and RGBA8888 rasterization).
  - **Ultra-Fast Logic Execution**: **`44–53 µs/frame`** (`0.05 ms` — `0.3%` of a 60 FPS frame budget), completely DPI-independent.
  - **Zero GPL Licensing Contamination**: Uses only `@geastack/compiler@1.0.101` (**Apache-2.0**), avoiding GPL-3.0 `@geastack/targets`.
  - **Zero Audio Impact**: Verified `BIT_EXACT` (`maxDiff = 0.0`) and `0` RT allocations while experimental UI opens, resizes, scales, and closes mid-playback.
- **Known Limitations to Solve in M3**:
  - Built-in 5x7 monospace glyph renderer is clean for a PoC, but M3 production typography needs OS font rendering (DirectWrite / CoreText / FreeType) or VSTGUI `CFontDesc` / baked SDF font atlas.
  - Full desktop presentation (`HWND` `StretchDIBits`/Direct2D, X11 `XPutImage`/Cairo, macOS `NSView`/`CGImage`) must replace the PoC's offscreen-only `presentToParent()` hook, along with OS mouse/keyboard message forwarding into `dispatchPointerDown/Move/Up`.
  - For 8+ simultaneously open HiDPI windows, adding dirty-rect partial redraw or a Direct2D/CoreGraphics/VSTGUI `CDrawContext` command executor drops rasterization from `4–15 ms` to `< 1 ms`.

### Architecture C — VSTGUI Native (Pure C++ via Steinberg VST3 SDK `vstgui4`)
- **Classification**: **`CONDITIONAL GO`** (viable fallback, lower code reuse).
- **Trade-offs**:
  - Mature VST3 `IPlugView`, OS window embedding (`HWND`/`X11`/`NSView`), native Direct2D/CoreGraphics/Cairo rendering, HiDPI, native text/menus, keyboard/mouse handling, BSD-3-Clause license.
  - **Costs**: Zero code sharing with Web or future embedded targets (forces maintaining 2–3 separate UI codebases for layout, step-tie-staccato geometry, and interaction logic); adds heavy Linux build/runtime dependencies (`libx11`, `libxcb`, `libcairo`, `libfontconfig`, `libxkbcommon`, `gtkmm`/`sqlite3` depending on VSTGUI build flags).

### Architecture D — Hybrid: GeaStack UI Logic (Architecture B) + VSTGUI `CView`/`CDrawContext` Presenter
- **Classification**: **`CONDITIONAL GO (Strongest Pragmatic M3 Path for Cross-Platform Desktop Windowing!)`**
- **Why this hybrid is compelling for M3**:
  - Keeps **100% of MORSE's layout, theme, interaction state, knob physics, and 16-step musical grid rendering commands** in **canonical TypeScript compiled by GeaStack** (shared across Web, Desktop VST3, and future embedded screens!).
  - Delegates OS windowing (`HWND`/`X11`/`NSView`), HiDPI, mouse/wheel/keyboard event delivery, hardware-accelerated `CDrawContext` 2D drawing, and crisp OS typography to Steinberg's battle-tested **VSTGUI** (just ~400 lines of C++ glue translating `CommandSnapshot` opcodes into `CDrawContext` calls!).
  - Eliminates the need to hand-write and debug Win32 + X11 + Cocoa child-window boilerplate from scratch in M3 while preserving single-source-of-truth TypeScript UI logic!

### Architecture E — Pure Native C++ Custom Renderer (No GeaStack GUI, No VSTGUI)
- **Classification**: **`CONDITIONAL GO`** (maximum control, highest engineering maintenance cost).
- **Trade-offs**: Full control over binary size and zero external dependencies, but duplicates 100% of UI layout/interaction logic away from Web/TypeScript AND requires hand-maintaining Win32/Direct2D, X11/Cairo, and Cocoa/Metal windowing layers.

---

## 2. Critical Technical Discovery: Coexistence of Two `geatsc` Programs in One Binary
During M2.6 native integration, linking the GeaStack-compiled DSP (`libmorse_geastack.a`) and the GeaStack-compiled UI (`morse_ui_bridge.cpp`) into the same binary (`MORSE.so` and `morse_ui_poc_cli`) revealed a real linker collision:
- Every `geatsc`-compiled entry point emits two non-weak global symbols:
  1. `void __gea_top_level()`
  2. `gea::framework::app::generated::drainMicrotasks()`
- **Verified Solution (Zero Edits to Generated Code)**:
  - Compile the UI module with `--translation-units single` (which places all generated classes, records, and helpers inside an anonymous `namespace {}`).
  - In `experiments/geastack-ui/native/morse_ui_generated_binding.hpp`, `#include "gea_runtime.h"` first (unmodified), then wrap `#include "morse_ui_entry.cpp"` with `#define __gea_top_level morse_ui_gea_top_level` and `#define drainMicrotasks morse_ui_gea_drainMicrotasks` (followed by `#undef`).
- **Verification**: Linked cleanly into `MORSE.so` (`MORSE_ENABLE_EXPERIMENTAL_GUI=ON`), passed Steinberg official `validator` **`47/47`**, Layer E, `morse_experimental_gui_view_test` (25 open/close cycles, 4 concurrent views), and proved **`BIT_EXACT` (`maxDiff = 0.0`)** DSP audio with **`0` RT allocations**.

---

## 3. Strict Isolation from Stable Release (`MORSE_ENABLE_EXPERIMENTAL_GUI=OFF`)
- In `plugin/CMakeLists.txt`, `option(MORSE_ENABLE_EXPERIMENTAL_GUI ... OFF)` defaults to **`OFF`**.
- When `OFF`:
  - `MorseController::createView()` returns `nullptr` (DAW generic parameter editor).
  - Zero files from `experiments/geastack-ui/` or `plugin/gui/vst3/` are compiled or linked.
  - `MORSE.so` retains its minimal 4-library ELF dependency set (`libstdc++`, `libm`, `libgcc_s`, `libc`).
