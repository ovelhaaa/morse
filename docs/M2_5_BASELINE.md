# M2.5 Baseline Audit & P0 Bug Reproduction

## 1. Audited Baseline

- **Reference M2 Commit**: `f4fff99465a16e2321a622261cc0351e87e9e51d`
- **Canonical DSP Engine**: TypeScript (`src/dsp/`) compiled to C++20 via GeaStack (`@geastack/compiler`), exposed through C ABI v2 (`native/adapter/morse_c_api.h`). No manual C++ DSP replacement and no manual edits to `native/generated/`.
- **Host Build Environment**: Linux x86_64 (`4.19.0-gvisor`), `g++ (Debian 12.2.0-14+deb12u1) 12.2.0`, 2 vCPUs, Node.js `v22.24.0`, npm `10.9.9`.
- **Steinberg VST3 SDK**: Pinned `v3.7.12_build_20` (commit `cc2adc90382dded9e347caf74e4532f1458715db`), CMake `3.29.6`.
- **Preset Source Hash**: `sha256:a112c92db52a` (16 canonical factory presets in `src/presets/factoryPresets.ts` <-> `plugin/common/MorseFactoryPresets.h`).

## 2. Empirical Reproduction of P0 Bugs Before Code Changes

All three independent-audit defects were reproduced verbatim against the unmodified M2 baseline before editing any source file:

| Bug ID | Root Cause in M2 Baseline | Empirical Pre-Fix Reproduction Output |
| :--- | :--- | :--- |
| **P0-1: Automation State Persistence** | `applySingleParamOnAudioThread()` mutated only audio-thread `audioParams_[]`, while `getParameterPlain()` and `getStateBinary()` read only `hostState_`. Subsequent UI edits could also publish stale `hostState_` values over automated parameters. | Automating `kParamDepth = 0.123` at frame 0 produced `depthBefore=1 depthAfter=1 stateIdentical=YES` (automated value completely lost on readback and save). |
| **P0-2: Pattern Snapshot Loss** | `publishControlSnapshot(includePatterns=false)` overwrote the unconsumed triple-buffer slot with `hasPatternUpdate = 0`, silently discarding an unconsumed `loadFactoryPreset()` or `setStepFromUi()` update. | `loadFactoryPreset(7)` followed by redundant `setParameterPlainFromUi(kParamDepth, ...)` before `process()` over 102,400 DC frames produced `stateIdentical=YES maxAudioDiff=1.000000`. |
| **P0-3: Host Sync Mid-Block Invariance** | `MorsePluginEngine::process()` evaluated `HostSyncTracker::evaluate()` once at frame 0; mid-block timing changes (e.g., `kParamDivision` at offset 64) triggered proportional cursor rescaling inside `Clock` instead of absolute PPQ evaluation at `segmentPPQ`. | 128-frame block with `Division 1/16 -> 1/32` at offset 64 yielded `step=0 phase=0.0320000000`, whereas two 64-frame blocks yielded the analytical position `step=0 phase=0.0426666667`. |

## 3. Additional Pre-Build Findings Audited in M2.5

1. **Wrong Steinberg CMake Option**: `plugin/CMakeLists.txt` previously used `SMTG_ADD_VSTGUI OFF` instead of SDK `v3.7.12_build_20`'s actual option `SMTG_ENABLE_VSTGUI_SUPPORT OFF`.
2. **Missing VST3 Entrypoint Export**: `add_subdirectory(vst3sdk)` kept `public_sdk_SOURCE_DIR` scoped inside the subdirectory, causing `smtg_target_add_library_main()` to skip `linuxmain.cpp` / `dllmain.cpp` / `macmain.cpp` and fail with `The shared library does not export the required 'ModuleEntry' function`.
3. **RT Violation in Flush Path**: `MorseProcessor::process()` previously called non-RT `engine_.setParameterNormalizedFromUi()` inside zero-frame parameter flush blocks.
4. **Windows Compiler Constraint (`gea_runtime.h`)**: `native/generated/gea_runtime.h` uses unguarded GCC/Clang builtins (`__attribute__((always_inline))`, `__builtin_add_overflow`/`sub`/`mul`, `__builtin_clz`, `vector_size(16)`), which raw MSVC `cl.exe` rejects. Windows x64 builds require **`clang-cl`** (`-T ClangCL` / MSVC ABI).
5. **Single-TU Build Guard**: Both `native/CMakeLists.txt` and `plugin/CMakeLists.txt` needed explicit single-TU detection (`if(EXISTS .../morse_native_entry.hpp)`) to avoid compiling `morse_native_entry.cpp` twice when included via `morse_generated_binding.hpp`.
