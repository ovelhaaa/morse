# Third-Party Notices — MORSE v0.2.7 (Experimental)

MORSE is an experimental rhythmic tremolo synthesizer/effect built with TypeScript,
GeaStack (`@geastack/compiler`), and the Steinberg VST3 SDK + VSTGUI.

This document lists the third-party components used to build and distribute
`MORSE.vst3` (both **Generic** and **GUI** variants) as of Milestone M2.7.

---

## 1. Steinberg VST3 SDK (`v3.8.1_build_84`)

- **Upstream**: https://github.com/steinbergmedia/vst3sdk
- **Pinned Git Tag**: `v3.8.1_build_84`
- **License**: **MIT License** (Steinberg VST 3 SDK v3.8.0+ relicensed to MIT;
  verified in upstream `LICENSE.txt` and `public.sdk/LICENSE.txt`)
- **Usage**:
  - `MORSE-Generic`: Links `pluginterfaces`, `base`, `sdk_common`, `sdk` (`SMTG_ENABLE_VSTGUI_SUPPORT=OFF`).
  - `MORSE-GUI`: Links `pluginterfaces`, `base`, `sdk_common`, `sdk`, plus `vstgui_support`.
- **Trademarks**: VST is a registered trademark of Steinberg Media Technologies GmbH.
  Distribution of VST3 plugins using the VST logo/trademark remains subject to
  Steinberg's VST Trademark Guidelines (separate from the MIT code license).

---

## 2. VSTGUI (`vstgui4` submodule of VST3 SDK `v3.8.1_build_84`)

- **Upstream**: https://github.com/steinbergmedia/vstgui
- **License**: **BSD 3-Clause License** (`vstgui4/LICENSE`)
- **Usage**: Linked ONLY into the `MORSE-GUI` (`MORSE_GUI_BACKEND=VSTGUI`) variant
  for native host-embedded vector rendering (`CDrawContext`), X11/Win32 window
  embedding, and runloop/timer integration. Not linked into `MORSE-Generic`.

---

## 3. GeaStack Compiler & C++20 Runtime (`@geastack/compiler@1.0.101`)

- **Usage**: Compiles canonical TypeScript DSP (`src/dsp/`) and canonical
  TypeScript UI logic (`experiments/geastack-ui/src/`) to standalone C++20
  translation units (`native/generated/` and `experiments/geastack-ui/native/generated/`)
  using `gea_runtime.h`. No Node.js, V8, QuickJS, or Electron runtime is linked
  into `MORSE.vst3`.

---

## 4. Platform Dynamic System Libraries (Not Bundled)

- **Linux x86_64 (`MORSE-Generic`)**: `libstdc++`, `libm`, `libgcc_s`, `libc` only.
- **Linux x86_64 (`MORSE-GUI`)**: Standard system X11/XCB/Cairo/Pango/Fontconfig/Freetype/Expat/GLib/XKB dynamic libraries (no `gtkmm`, no `sqlite3`, no `JUCE`, no `WebView`, no `Electron`).
- **Windows x64 (`MORSE-Generic`)**: Standard MSVC/UCRT/Win32 system DLLs.
- **Windows x64 (`MORSE-GUI`)**: Standard Win32/Direct2D/DirectWrite/GDI+/D3D/COM system DLLs via VSTGUI Win32 backend.
