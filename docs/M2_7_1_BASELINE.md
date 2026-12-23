# MORSE M2.7.1 — Baseline & Audit Inventory

## 1. Starting Baseline

- **Target Milestone**: `M2.7.1 — First Playable Windows Build` (`v0.2.7.1 experimental`)
- **Prior Audited Milestone**: `M2.7 — Native Plugin Consolidation & VSTGUI Integration` (`v0.2.7 experimental`)
- **Canonical Toolchain Observed Locally**:
  - Node.js `v22.24.0`
  - `@geastack/compiler@1.0.101` (`geatsc`, zero `--dynamic-fallback`)
  - GCC/G++ `12.2.0` (`x86_64-linux-gnu`)
  - Steinberg VST3 SDK pinned tag: `v3.8.1_build_84` (MIT License) + VSTGUI4 (BSD-3-Clause)
  - Local environment boundaries: headless Linux `x86_64` container without `cmake`, `sudo`, X11/Cairo dev headers, Windows `clang-cl`, or physical REAPER desktop GUI.

## 2. Specific Gaps Identified in Independent Audit of M2.7

1. **Windows CI Blocker (`run 51183500630`)**: `src/tests/presets-generator.test.ts` invoked `spawnSync('npx', ...)` without shell resolution, throwing `Error: spawnSync npx ENOENT` on `windows-latest` before CMake even started; `package.json` scripts also relied on `npx tsx`.
2. **Windows C++ / Linker Hazards**: `HostSimulation.cpp` unconditionally declared GNU `--wrap=malloc` symbols without a platform guard; `Vst3BundleTest.cpp` included `<windows.h>` without `NOMINMAX`/`WIN32_LEAN_AND_MEAN`; `plugin/CMakeLists.txt` did not pass `MORSE_ALLOC_NO_WRAP=1` on Windows/sanitizer builds.
3. **Musical Articulation Ambiguities**: `Tie` vs `Staccato` (`gateOverride`), `Mute`, `Accent`, and `Ratchet` did not enforce one unified canonical invariant across `src/dsp/PatternEngine.ts`, `src/App.tsx`, `experiments/geastack-ui/`, and `plugin/common/MorsePluginState.h`; multi-step articulation mutations (`Tie` modifying both `idx` and `next`) were sent as separate `IMessage` calls rather than one atomic batch; `IComponentHandler2::setDirty(true)` was not called on user pattern edits.
4. **Concurrency Test Gap**: M2.7's `runMultiThreadStress` discarded GUI events instead of routing them into the **same** `MorsePluginEngine` actively processing continuous audio on RT threads.
5. **Performance & Tail-Latency Visibility**: M2.7 reported mean block times only (no p50/p95/p99/p99.9/max distribution across Scenarios A–G), and `applyPatternsOnAudioThread()` pushed all 128 steps to `morse_set_step()` on every single pattern edit instead of diffing changed steps.
6. **Offline Auditioning & Musician Testing**: No deterministic offline WAV demo set or musician-friendly PT-BR REAPER quickstart existed for immediate listening validation.

## 3. Architectural Invariants Preserved

- Canonical TypeScript DSP (`src/dsp/`) compiled via `@geastack/compiler@1.0.101` (zero manual edits to generated C++).
- Canonical TypeScript UI (`experiments/geastack-ui/src/`) compiled via `@geastack/compiler@1.0.101` -> `RenderCommandBuffer` -> VSTGUI vector `CDrawContext`.
- Zero JUCE, zero Electron/WebView, zero Node.js runtime in native plugin.
- Exact preservation of VST3 FUIDs, 19 parameter IDs (`100..118`), and all 16 canonical factory presets in `src/presets/factoryPresets.ts`.
