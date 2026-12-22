# M2.7 GUI & Dirty-Region Performance Benchmarks

All measurements below were collected from `morse_m27_gui_concurrency_tests` (`Release -O3`, Linux x86_64, GCC 12.2.0) and archived in `experiments/geastack-ui/artifacts/m27_gui_benchmarks.json`.

## 1. Command Generation & Offscreen Rasterizer Scaling (100%–200% DPI)

| DPI Scale | Viewport | Commands / Frame | GeaStack `renderFrame()` CmdGen | Offscreen SW Rasterizer (test-only) | Heap Allocs / Frame |
|---|---|---|---|---|---|
| 100% | 900×420 | 208 | **102.48 µs** (~0.10 ms) | 5,407.62 µs | **0** |
| 125% | 1125×525 | 208 | **112.63 µs** (~0.11 ms) | 8,789.79 µs | **0** |
| 150% | 1350×630 | 208 | **108.95 µs** (~0.11 ms) | 11,015.32 µs | **0** |
| 200% | 1800×840 | 208 | **109.50 µs** (~0.11 ms) | 18,337.79 µs | **0** |

> **Important distinction**: In the real VST3 plugin (`MORSE_GUI_BACKEND=VSTGUI`), the offscreen software rasterizer is **NOT** used. `MorseVstguiRenderer` submits the 208 vector commands directly to native `VSTGUI::CDrawContext` (Cairo/Pango on Linux, Direct2D on Windows), eliminating full-frame CPU pixel rasterization and software bitmap blitting.

## 2. Partial Dirty-Region Invalidation (`DirtyRegionTracker`)

Instead of repainting the full `900×420` (378,000 px²) canvas on every telemetry tick or knob drag, `MorseMiniState` tracks minimal dirty sub-regions and `MorseVstguiView::invalidateFromDirtyRegion()` calls `CView::invalidRect()` on the scaled sub-rect only:

| Interaction / Update | Dirty Sub-Region | Area Repainted (% of 900×420) | Reduction vs Full Repaint |
|---|---|---|---|
| Steady-state playhead tick | Sequencer band only | **27.95%** | **-72.05%** |
| Single rotary knob change | Knob panel only | **22.15%** | **-77.85%** |
| Step pad toggle | Sequencer panel | **42.32%** | **-57.68%** |
| Editor closed | None (timer stopped) | **0.00%** (`0.0 µs` CPU) | **-100.00%** |

## 3. Lifecycle, Memory Footprint & Audio-Thread Impact

| Metric | Measured Value |
|---|---|
| UI Open + First Frame + Close average | **94.70 µs** |
| `CommandSnapshot` static buffer size | **81,928 bytes** (~80 KB, stack/member reusable, 0 heap allocs/frame) |
| Steady-state UI heap allocations per frame | **0 bytes** |
| Closed-editor UI timer CPU cost | **0.0 µs** (timer strictly created in `open()` and destroyed in `close()`) |
| 128-frame audio block (editor closed, idle host) | **8.16 µs** (7.33 µs on initial run; budget @ 48 kHz = 2,667 µs -> **0.31% CPU**) |
| 128-frame audio block (editor actively rendering 30 FPS on concurrent thread) | **15.03 µs** (7.29 µs on initial run; **0.56% CPU** — zero RT stalls, zero RT allocs, BIT_EXACT `diff=0`) |
| Linux `MORSE.so` binary size (Generic vs VSTGUI) | **2.2 MB** (Generic) vs **3.6 MB** (VSTGUI, +1.4 MB delta) |

## 4. Frame Budget Analysis at 30 FPS (33.33 ms / frame)

At 30 FPS (33,333 µs frame budget), GeaStack UI command generation consumes **~102–113 µs (~0.34% of frame budget)** independently of DPI scale (100% through 200%), with **0 allocations per frame**. Combined with partial `invalidRect` culling and cached `CFontDesc` instances in `MorseVstguiRenderer`, native vector rendering remains well within real-time DAW UI budgets on both 100% and 200% displays.
