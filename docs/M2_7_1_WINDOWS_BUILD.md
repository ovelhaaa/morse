# MORSE M2.7.1 — Windows x64 Build Fix & Packaging Engineering

## 1. Root Cause of Windows CI Failure (`run 51183500630`)

On `windows-latest`, `npm test` failed inside `src/tests/presets-generator.test.ts` with:

```
Error: spawnSync npx ENOENT
```

On Windows, `npx` is a batch shim (`npx.cmd`), not a native `.exe`, so Node's `spawnSync('npx', ...)` without `shell: true` fails with `ENOENT`. Additionally, `package.json` scripts and `tools/geastack/run-e09-matrix.mjs` invoked `npx tsx` or bare `node`.

## 2. Cross-Platform Fix Applied (Zero `npx` Anywhere)

1. **Created `tools/geastack/run-tsx.mjs`**:
   - Resolves `tsx` via `createRequire(import.meta.url).resolve('tsx')` converted with `pathToFileURL(...)`.
   - Executes scripts directly with `process.execPath` (`['--import', tsxLoaderUrl, scriptPath, ...args]`) — works identically on Windows, Linux, and macOS, from any `cwd`, and with spaces in directory paths.
2. **Updated `package.json`**:
   - Replaced all `npx tsx ...` invocations with `node --import tsx ...`.
   - Added `"demo:render": "node --import tsx tools/demos/render-wav-demos.ts"`.
3. **Hardened `tools/geastack/generate-presets-header.ts` & `src/tests/presets-generator.test.ts`**:
   - Added `--out <path>` and `--check-file <path>` flags so tests run in isolated temporary directories without touching repo files.
   - Added 8 Vitest tests covering `run-tsx.mjs`, paths with spaces, custom `cwd`, CRLF/LF normalization, and deterministic output — zero `npx` calls remain in any executable script or test.

## 3. Windows C++20 (`clang-cl` / MSVC ABI) Hardening

- **`plugin/CMakeLists.txt`**:
  - Bumped version to `0.2.7.1`.
  - Added `NOMINMAX`, `WIN32_LEAN_AND_MEAN`, `_CRT_SECURE_NO_WARNINGS`, `_USE_MATH_DEFINES` on `MSVC` (`clang-cl`) targets.
  - Defined `MORSE_ALLOC_NO_WRAP=1` on non-Linux and sanitizer builds of `morse_plugin_host_tests`; restricted `-Wl,--wrap=malloc` and `MORSE_M27_WRAP_MALLOC=1` strictly to `UNIX AND NOT APPLE AND NOT MORSE_ENABLE_SANITIZERS AND NOT MORSE_ENABLE_TSAN`.
  - Kept the explicit guard rejecting raw `cl.exe` in favor of `-T ClangCL` (`clang-cl`) because GeaStack's generated `gea_runtime.h` uses Clang/GCC builtins.
- **`plugin/tests/HostSimulation.cpp`**:
  - Guarded GNU `--wrap=malloc` declarations with `#if !defined(MORSE_ALLOC_NO_WRAP) && defined(__linux__)`.
  - Updated V01 version assertion to `0.2.7.1` (`morse_vst3::kPluginVersion`).
- **`plugin/tests/Vst3BundleTest.cpp`**:
  - Added `#ifndef NOMINMAX` and `#ifndef WIN32_LEAN_AND_MEAN` prior to `#include <windows.h>`.
  - Matched plugin version dynamically against `morse_vst3::kPluginVersion`.
- **`plugin/vst3/MorseVersion.h`**:
  - Bumped `kPluginVersion` to `"0.2.7.1"`.

## 4. Clean Release Packaging (`.github/workflows/plugin.yml`)

Six independent, non-cancelling jobs with zero `continue-on-error`:
- `windows-x64-generic` -> `MORSE-v0.2.7.1-Windows-x64-Generic.zip` + `.sha256`
- `windows-x64-gui` -> `MORSE-v0.2.7.1-Windows-x64-GUI.zip` + `.sha256`
- `linux-x64-generic` -> `MORSE-v0.2.7.1-Linux-x64-Generic.zip` + `.sha256`
- `linux-x64-gui` -> `MORSE-v0.2.7.1-Linux-x64-GUI.zip` + `.sha256`
- `linux-sanitizers` -> ASan+UBSan & TSan across `PluginCommon`, `M01-M25`, `E01-E15`, and `G01-G25+C01-C12`
- `parity-and-demos` -> `npm run parity:full` + `MORSE-v0.2.7.1-Audio-Demos.zip` + `.sha256`

Every plugin ZIP contains strictly `MORSE.vst3/`, `INSTALL.txt`, `VERSION.txt`, `SHA256SUMS.txt`, `THIRD_PARTY_NOTICES.md`, and `notices/VST3_SDK_LICENSE.txt`. Packaging explicitly fails if any `.pdb`, `.exe`, `.obj`, or test binary leaks into the archive or if the ZIP is empty.

## 5. Honest Verification Status

- **Local Linux verification (`PASS`)**: Zero `npx` across scripts/tests/tools, `presets-generator.test.ts` 8/8 PASS (including spaces in path & external `cwd`), `morse_plugin_host_tests` 85/85 PASS, `MORSE_ALLOC_NO_WRAP=1` compile hygiene verified.
- **GitHub Actions `windows-latest` execution (`UNVERIFIED` locally)**: Requires pushing/triggering `.github/workflows/plugin.yml` on GitHub's `windows-latest` runner with `clang-cl` + VST3 SDK `v3.8.1_build_84`.
