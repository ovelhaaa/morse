# GeaPanel Research Notes — Extracting a Reusable GeaStack Native UI Core

## 1. Validation Achieved in MORSE M2.7

M2.7 moved the experimental M2.6 UI into a cleanly separated two-layer TypeScript architecture inside `experiments/geastack-ui/src/`:

1. **Generic `GeaPanel` Primitives (`experiments/geastack-ui/src/geapanel/`)**:
   - `Geometry.ts`: `Rect`, `clamp01`, `clampRange`, `pointInRect`, `pointInCircle`, `DirtyRegionTracker` (union-based partial invalidation).
   - `Color.ts`: packed `0xAARRGGBB` `uint32` color helpers (zero string parsing or hex allocation in hot render loops).
   - `RenderCommandBuffer.ts`: 11-opcode flat typed-array command stream (`Float64Array`/`Int32Array`/`Uint32Array`) + fixed 8 KB UTF-8 text arena (`Uint8Array`) — zero per-frame allocations in both JS and GeaStack C++20.
   - `UiEvents.ts`: consumable `UiEventQueue` (`BeginParamEdit`, `ChangeParam`, `EndParamEdit`, `SetParamInstant`, `StepEdit`, `SelectBank`, `SelectPreset`) preventing hover leakage and host->GUI feedback loops.
   - `Widgets.ts`: reusable vector widgets (`drawPanel`, `drawButton`, `drawRotaryKnob`, `drawProgressBar`).
2. **Product-Specific MORSE Layer (`theme/`, `layout/`, `core/`, `interaction/`, `controls/`)**:
   - Strictly consumes `GeaPanel` primitives and exposes a thin C++ bridge (`morse_ui_bridge.cpp`).

## 2. Proven Feasibility Metrics

- **Compilation**: `@geastack/compiler@1.0.101` compiles the full GeaPanel + MORSE UI cleanly to C++20 (8,891 lines) with **zero `--dynamic-fallback`**.
- **Runtime Speed**: `renderFrame()` generates 208 vector commands in **~102–113 µs** (DPI-independent across 100%–200%) with **0 heap allocations/frame**.
- **Multi-Backend Parity**: The exact same `RenderCommandBuffer` drives:
  - Native **VSTGUI `CDrawContext`** (Cairo/Pango on Linux X11, Direct2D on Windows HWND)
  - Web **HTML5 Canvas 2D**
  - C++20 **Offscreen RGBA8888** regression rasterizer
- **Footprint**: Adding the full GeaStack UI + VSTGUI vector backend increases Linux `MORSE.so` by only **+1.4 MB** (`2.2 MB` -> `3.6 MB`).

## 3. Friction Points & Roadmap for Standalone `GeaPanel` (M3+)

1. **GeaStack Tree-Shaking Anchor**: Unreferenced top-level exported handles are pruned unless anchored via a runtime-guarded keep-alive (`new Uint8Array(0).length > 0`). A future `@geastack/geapanel` CLI wrapper should auto-generate the entry anchor and C++ bridge header from a declarative manifest.
2. **Generated Struct/Global Identifiers**: GeaStack emits content-numbered identifiers (`gea_record_type_391`, `gea_global_decl_f9_2553`). `generate-ui.mjs` already auto-discovers these and emits `morse_ui_generated_binding.hpp`, proving automated binding generation is reliable and zero-maintenance.
3. **Compile-Time RAM Under Sanitizers**: Including the 56,000-line `gea_runtime.h` in sanitizer builds (`-fsanitize=address,undefined`) exceeds 4 GB RAM on small containers. Splitting `gea_runtime.h` into a slim DSP/UI runtime profile (excluding unused `std::regex` / `eval` headers) would dramatically cut compile time, RAM usage, and binary size for both desktop plugins and future embedded displays.
4. **Candidate Next Widgets**: Clipping stack (`PushClip`/`PopClip`) for scrollable preset browsers, vector polyline/waveform opcode (`DrawPolyline`) for real-time audio/envelope scopes, and keyboard focus/text entry events for direct BPM typing.
5. **Embedded Display Viability**: Because `RenderCommandBuffer` is 80 KB static POD with 11 simple geometric opcodes and zero OS dependencies, targeting an SPI/LTDC microcontroller display (e.g., STM32/ESP32/Daisy Seed OLED/TFT) requires only writing a ~200-line backend decoder over the exact same GeaPanel command stream.
