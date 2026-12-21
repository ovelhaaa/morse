# MORSE M2.6 — Windows x64 Build & CI Hardening Report

## 1. Windows Failure Modes Identified in M2.5 Audit
1. **Direct execution of `node_modules/.bin/geatsc` via `execFileSync`**:
   - On Windows (`win32`), npm generates `.cmd` / `.ps1` shims alongside a POSIX shell shim at `node_modules/.bin/geatsc`. Passing the bare `node_modules/.bin/geatsc` path to `child_process.execFileSync()` without a shell fails on Windows with `ENOEXEC` / `EINVAL` / `ENOENT`.
2. **Backslash path pollution in `geatsc-sources.txt`**:
   - On Windows, `STAGE_DIR` contains backslashes (`\`). Replacing raw `STAGE_DIR` without normalizing `\` -> `/` risks malformed CMake `file(STRINGS ...)` paths or mismatched string replacements.
3. **POSIX-only `which` lookup in `tools/geastack/configure.mjs`**:
   - `which` is unavailable in default Windows PowerShell/CMD environments (`where` is the native Windows locator).
4. **Artifact Naming & Explicit Experimental GUI Guard**:
   - Standardized release artifact names to `MORSE-v0.2.6-Windows-x64.zip` (+ `.sha256`) and `MORSE-v0.2.6-Linux-x64.zip` (+ `.sha256`), and explicitly passed `-DMORSE_ENABLE_EXPERIMENTAL_GUI=OFF` in release CI jobs so the stable generic-editor release cannot accidentally pull experimental GUI code.

## 2. Hardening Fixes Implemented
- **`tools/geastack/generate.mjs`**:
  - Resolves `@geastack/compiler`'s actual JS CLI entry point dynamically from `node_modules/@geastack/compiler/package.json` (`bin.geatsc` -> `dist/cli.js`).
  - Invokes `execFileSync(process.execPath, [GEATSC_CLI, ...args], ...)` for **both** `compile` and `coverage` — bypassing `.cmd`/`.ps1` shims entirely and working reliably across Linux, macOS, Windows, and paths containing spaces.
  - Normalizes `geatsc-sources.txt` and `morse_generation_report.json` paths to POSIX forward slashes (`/`).
- **`tools/microbench/run-microbench.mjs`**:
  - Applies the identical `process.execPath` + `package.json` `bin.geatsc` resolution.
- **`tools/geastack/configure.mjs`**:
  - Uses `process.platform === 'win32' ? 'where' : 'which'` and parses the first matched executable line.
- **`plugin/CMakeLists.txt`**:
  - Bumped project version to `0.2.6`.
  - Preserved strict `clang-cl` guard on Windows (`-T ClangCL` or `-DCMAKE_CXX_COMPILER=clang-cl`), rejecting raw `cl.exe` cleanly with actionable instructions (GeaStack's `gea_runtime.h` requires GCC/Clang builtins; verified identically in `@geastack/windows`'s own `build-windows.mjs`).
  - Added `PluginM26StabilizationTests.cpp` (`B01–B12`) to `morse_plugin_host_tests`, added optional `morse_automation_benchmark` target, and added `option(MORSE_ENABLE_EXPERIMENTAL_GUI ... OFF)`.
- **`.github/workflows/plugin.yml`**:
  - Updated `MORSE_PLUGIN_VERSION: '0.2.6'` with `workflow_dispatch`, `pull_request`, and `push` triggers.
  - Quotes Windows paths cleanly (`"$sdkDir"` via `Join-Path`).
  - Runs `npm ci`, `npm run m2:presets:check`, `npm run native:generate`, CMake configure (`-G "Visual Studio 17 2022" -A x64 -T ClangCL -DMORSE_ENABLE_EXPERIMENTAL_GUI=OFF`), build (`MORSE`, `validator`, `morse_plugin_host_tests`, `morse_vst3_layer_e_test`), `dumpbin /dependents`, `85`-scenario host tests, Steinberg official `validator`, Layer E real loaded DLL test, and packages `MORSE-v0.2.6-Windows-x64.zip` + `.sha256` and `MORSE-v0.2.6-Linux-x64.zip` + `.sha256`.

## 3. Verification Status (Strict Honesty)
| Check | Status | Evidence |
|---|---|---|
| Hardened `generate.mjs` (`process.execPath` + `bin.geatsc` + POSIX normalization) on Linux | **VERIFIED** | Executed `npm run native:generate`: `10` units, `9036` lines, clean POSIX `geatsc-sources.txt`. |
| Linux x64 real `MORSE.vst3` v0.2.6 build + Steinberg `validator` + Layer E + ZIP/SHA-256 | **VERIFIED** | `47/47` validator PASS, Layer E PASS, `MORSE-v0.2.6-Linux-x64.zip` (`931 KiB`, SHA-256 recorded). |
| Actual execution on GitHub Actions `windows-latest` (`Visual Studio 17 2022` + `ClangCL`) | **UNVERIFIED (local Linux container)** | Cannot run `windows-latest` MSVC/ClangCL locally; workflow is ready for immediate `workflow_dispatch` / push verification on GitHub Actions. |
| Real DAW auditory & UI verification in Windows REAPER / Ableton / Bitwig | **UNVERIFIED (no desktop DAW in headless container)** | Requires downloading `MORSE-v0.2.6-Windows-x64.zip` from GitHub Actions and running the REAPER test checklist. |

### Note for M3 Windows `clang-cl` Floating-Point Determinism
Inspection of `@geastack/windows/targets/win32/build-windows.mjs` (line 721) revealed that GeaStack's own Windows `clang-cl` build passes `/clang:-ffp-contract=off` and `/clang:-mllvm /clang:-force-ordered-reductions=true` in addition to `/fp:precise`. Adding `/clang:-ffp-contract=off` for `morse_geastack` on Windows is recommended if cross-OS FMA bit-parity tests are expanded in M3.
