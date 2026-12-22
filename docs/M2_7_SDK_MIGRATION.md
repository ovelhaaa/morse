# M2.7 Steinberg VST3 SDK Migration (`v3.7.12_build_20` -> `v3.8.1_build_84` MIT)

## 1. License & Version Upgrade

MORSE v0.2.7 migrates from Steinberg VST3 SDK `v3.7.12_build_20` (Steinberg Proprietary / GPLv3 dual license) to **`v3.8.1_build_84` (MIT License)**, resolved at commit `3cdf9ca5d1f5b1b21e0a86832aa4abe55607bd96`.

- **VST3 SDK License**: MIT License (no Steinberg proprietary license agreement or GPLv3 copyleft requirement for distribution).
- **VSTGUI4 License**: BSD-3-Clause (`vstgui4` submodule bundled with `v3.8.1_build_84`).
- **Third-Party Attribution**: Consolidated in `/THIRD_PARTY_NOTICES.md` and packaged into every release ZIP alongside `notices/VST3_SDK_LICENSE.txt`.

## 2. API & Build Changes Discovered During Migration

1. **Linux VSTGUI RunLoop Helper (`vstgui_linux_runloop_support.h`)**:
   - SDK `v3.8.1_build_84` introduces `Steinberg::Linux::setupVSTGUIRunloop(FUnknown* hostContext)`, replacing legacy manual `Steinberg::Linux::RunLoop::get()` patterns.
   - `MorseVstguiEditor::open()` invokes `Steinberg::Linux::setupVSTGUIRunloop(plugFrame)` on first editor open, passes `linuxFactory->getRunLoop()` into `X11::FrameConfig`, and clears the factory RunLoop reference when the last editor closes.
2. **HiDPI Scale Interface (`IPlugViewContentScaleSupport`)**:
   - `Steinberg::Vst::VSTGUIEditor` does not inherit `Steinberg::IPlugViewContentScaleSupport` directly in `v3.8.1_build_84`.
   - `MorseVstguiEditor` explicitly inherits `Steinberg::IPlugViewContentScaleSupport`, exposes it via `DEFINE_INTERFACES / DEF_INTERFACE(...)`, and rescales its `ViewRect` + calls `plugFrame->resizeView()` on `setContentScaleFactor(1.0..2.0)`.
3. **Linux CMake Configure Dependency (`SMTG_VstGuiSupport.cmake`)**:
   - In `v3.8.1_build_84`, `cmake/modules/SMTG_VstGuiSupport.cmake` forces `VSTGUI_STANDALONE ON`, which causes CMake configure-time checks for `gtkmm-3.0`, `atkmm-1.6`, `sqlite3`, and `wayland-protocols` when `SMTG_ENABLE_VSTGUI_SUPPORT=ON`.
   - **Verified Runtime Hygiene**: `MORSE.so` links only `vstgui_support` (not `vstgui_standalone`). `ldd` confirms **zero** runtime linkage to `libgtkmm`, `libatkmm`, or `libsqlite3`.
   - In `.github/workflows/plugin.yml`, `linux-x64-gui` installs `libgtkmm-3.0-dev libsqlite3-dev wayland-protocols` strictly for SDK configure satisfaction, and asserts `! ldd "$SO" | grep -iE 'gtkmm|sqlite3'`.
4. **Symbol Visibility Hardening (`plugin/vst3/morse_vst3_linux.map`)**:
   - Added a Linux linker version script restricting dynamic exports to strictly the 3 canonical VST3 entrypoints (`GetPluginFactory`, `ModuleEntry`, `ModuleExit`), dropping exported dynamic symbols from 3,145 down to **3** and reducing VSTGUI `MORSE.so` from 4.1 MB to **3.6 MB** (Generic `MORSE.so` = **2.2 MB**).

## 3. Official Steinberg Validator Results (`v3.8.1_build_84`)

Both Linux x64 variants compiled against SDK `v3.8.1_build_84` and passed the official Steinberg `validator`:

| Variant | `MORSE_GUI_BACKEND` | Binary Size (`MORSE.so`) | Exported Symbols | Steinberg `validator` | Layer E Bundle Test |
|---|---|---|---|---|---|
| Generic | `NONE` | 2.2 MB | 3 (`GetPluginFactory`, `ModuleEntry`, `ModuleExit`) | **47 passed, 0 failed** | **PASS** (BIT_EXACT `maxDiff=0`) |
| Native VSTGUI | `VSTGUI` | 3.6 MB | 3 (`GetPluginFactory`, `ModuleEntry`, `ModuleExit`) | **47 passed, 0 failed** | **PASS** (BIT_EXACT `maxDiff=0`) |
