# M2.7 Baseline Audit — Native Plugin Consolidation & VSTGUI Integration

## 1. Starting Point & Audited State

Milestone M2.7 (`v0.2.7 experimental`) builds directly on the verified M2.6 (`v0.2.6`) architecture:

- **Canonical DSP**: TypeScript (`src/dsp/`), compiled without `--dynamic-fallback` to C++20 via `@geastack/compiler@1.0.101` (`npm run native:generate` -> 10 translation units, 9,036 lines in `native/generated/`).
- **Canonical UI Core**: TypeScript (`experiments/geastack-ui/src/`), compiled without `--dynamic-fallback` to C++20 via `@geastack/compiler@1.0.101` (`npm run ui:generate` -> 8,891 lines in `experiments/geastack-ui/native/generated/morse_ui_entry.cpp`).
- **Host-Independent Plugin Core**: `plugin/common/` (19 immutable VST3 parameters `100..118`, 16 canonical factory presets in `MorseFactoryPresets.h`, lock-free `TripleBuffer`, `AtomicTelemetryMailbox`, `AutomationQueue`).
- **VST3 Integration**: `plugin/vst3/` (official Steinberg VST3 SDK, zero JUCE, zero WebView/Electron).
- **Previous SDK Pin**: `v3.7.12_build_20` (Steinberg Proprietary/GPLv3 dual license), migrated in M2.7 to **`v3.8.1_build_84` (MIT License)**.

## 2. Concrete M2.6 Gaps Addressed by M2.7

| Area | Pre-M2.7 State (M2.6) | M2.7 Target |
|---|---|---|
| Windows CI preset drift | `generate-presets-header.ts --check` compared raw file bytes / hashes without normalizing `\r\n` or UTF-8 BOM, failing on `core.autocrlf=true`. | `.gitattributes` + `tools/geastack/text-normalize.mjs` normalize LF/BOM before hashing and comparison; 6 Vitest tests verify CRLF tolerance & real-drift rejection. |
| Steinberg VST3 SDK License | `v3.7.12_build_20` (Proprietary/GPLv3) | `v3.8.1_build_84` (MIT) + `THIRD_PARTY_NOTICES.md`. |
| Editor Hosting | M2.6 `MorseExperimentalPlugView` only rendered offscreen into an RGBA buffer; `attached()` returned `kNotImplemented` for real windows. | Real embedded `Steinberg::Vst::VSTGUIEditor` (`MORSE_GUI_BACKEND=VSTGUI`) drawing vectors directly via `VSTGUI::CDrawContext` into Linux X11 (`IRunLoop`) & Windows `HWND`. |
| Parameter Bindings & Feedback | M2.6 PoC mapped Bank A/B to Chain, lacked full 14 divisions / 1..32 step page 2 / tie / staccato sync, used 0..100% swing ambiguity, and had no consumable `UiEventQueue`. | Full canonical bindings (`kParamPattern` independent of `kParamChain`, Swing `0.50..0.75` <-> `0..100%`, all 14 divisions, 1..32 steps, consumable `UiEventQueue`, 0 hover edits, 0 feedback loops). |
| Processor <-> Controller Sync | No non-RT `IMessage` channel for step edits or live DSP telemetry. | Complete non-RT `IMessage` protocol (`MorseStepEdit`, `MorseRequestFullSync`, `MorseFullPatternSync`, `MorseRequestTelemetry`, `MorseTelemetrySnapshot` with `effectiveBpm`). |
| Distribution | Single generic-only CI build (`v0.2.6`). | 4 independent CI builds: `MORSE-v0.2.7-{Linux,Windows}-x64-{Generic,GUI}.zip` + `.sha256`. |

## 3. Environment & Toolchain Observed Locally

- **OS**: Linux x86_64 (Debian 12 container, 4096 MB RAM, 0 swap)
- **Compiler**: GCC 12.2.0 (`g++ -std=c++20`)
- **Node.js / Vitest**: Node.js v22, Vitest v5.1.2
- **GeaStack**: `@geastack/compiler@1.0.101` (strict AOT, zero `--dynamic-fallback`)
- **Steinberg VST3 SDK**: `v3.8.1_build_84` (commit `3cdf9ca5d1f5b1b21e0a86832aa4abe55607bd96`) + `vstgui4`
- **Linux GUI Stack**: Xvfb, X11, XCB, Cairo 1.16.0, PangoCairo 1.50.12, Fontconfig 2.14.1, FreeType 2.12.1, DejaVu Sans fonts
- **Unverified Locally (Explicitly Tracked)**: Windows x64 `clang-cl` CI builds and physical desktop REAPER DAW sessions are configured in `.github/workflows/plugin.yml` and documented in `docs/REAPER_QUICKSTART.md`, but cannot execute inside a headless Linux container and remain explicitly marked `UNVERIFIED`.
