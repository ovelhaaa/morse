# M2 Build Guide — Web, Native C++20, Plugin Core & VST3

## 1. Prerequisites
- **Web & Codegen**: Node.js `>= 22` (`npm ci`), `@geastack/compiler@1.0.101` (pinned in `package-lock.json`).
- **Native / Plugin Core**: C++20 compiler (`g++ >= 12` or `clang++` or MSVC 2022) — **no** Node.js or `geatsc` required at plugin runtime.
- **VST3 Bundle Build**: CMake `>= 3.20`, Ninja/Make/MSBuild, and Steinberg VST3 SDK `v3.7.12_build_20` (supplied via `-DMORSE_VST3_SDK_DIR=<path>` or fetched automatically when `-DMORSE_BUILD_VST3=ON`).

## 2. Quick Commands (npm / Direct g++20 Driver)
```bash
# 1. Clean dependency install & canonical TS checks
npm ci
npm run lint
npm test
npm run m2:presets:check

# 2. Generate C++20 from canonical src/dsp/ (no --dynamic-fallback)
npm run native:generate

# 3. Build recommended compact-allocation release binaries (multithreading preserved!)
npm run m2:build:compact

# 4. Run full M2 validation suites
npm run m2:alloc:check      # Hard RT allocation gate + negative fixture
npm run m2:concurrency      # 18-scenario multi-instance/multi-thread suite (C01-C18)
npm run m2:buffer-safety    # 9-scenario mono/in-place/chunking/denormal suite (BS01-BS09)
npm run m2:plugin:test      # 25-scenario plugin host simulation, Layer C/D parity & 0-alloc RT (V01-V25)
npm run m2:benchmark        # 5-round M2.3 benchmark suite

# 5. Full Layer A/B parity + 10-minute drift (run-scoped)
node --import tsx tools/parity/run-parity.ts --suite full --config release --run-id my-run
node tools/geastack/run-m2-report.mjs --run-id my-run
```

## 3. Build Configurations (`tools/geastack/build.mjs`)
| Flag | Compiler Flags | Notes |
|---|---|---|
| `--config release --compact` (**Recommended Plugin Default**) | `-std=c++20 -O3 -DNDEBUG -DGEA_RUNTIME_COMPACT_ALLOCATION=1 -fno-fast-math` | 122× smaller 1-instance heap, 196× less retained memory, full multithreading preserved |
| `--config release` | `-std=c++20 -O3 -DNDEBUG -fno-fast-math` | Default `gea_runtime.h` pool allocator |
| `--config o2` | `-std=c++20 -O2 -DNDEBUG -fno-fast-math` | Smaller `.text`, strong optimization |
| `--config debug` | `-std=c++20 -O0 -g -fno-fast-math` | Full debug symbols |
| `--config asan` / `tsan` / `lsan` | `-O1 -g1 -fsanitize=... -DMORSE_ALLOC_NO_WRAP=1` | Automatically disables `--wrap=malloc`; run in separate output subdirs |

## 4. CMake Build for `MORSE.vst3` (Linux / Windows / macOS)
```bash
# First generate C++20 DSP & verify presets header
npm ci && npm run m2:presets:check && npm run native:generate

# Core + Host Tests only (no VST3 SDK required)
cmake -S plugin -B build-plugin -DCMAKE_BUILD_TYPE=Release -DMORSE_BUILD_VST3=OFF -DMORSE_BUILD_TESTS=ON -DMORSE_RUNTIME_COMPACT=ON
cmake --build build-plugin --parallel 2
./build-plugin/morse_plugin_host_tests

# Full Steinberg VST3 Bundle + Validator (pinned SDK v3.7.12_build_20)
cmake -S plugin -B build-vst3 -DCMAKE_BUILD_TYPE=Release -DMORSE_BUILD_VST3=ON -DMORSE_BUILD_TESTS=ON -DMORSE_RUNTIME_COMPACT=ON
cmake --build build-vst3 --parallel 2 --target MORSE validator morse_plugin_host_tests
./build-vst3/bin/Release/validator ./build-vst3/VST3/Release/MORSE.vst3
```

## 5. Modular CI Workflows (`.github/workflows/`)
- `web.yml`: Clean `npm ci` (Node 22 & 24), `lint`, `vitest`, `vite build`, `m2:presets:check`.
- `native.yml`: Fast PR gate (codegen, `release-compact` build, alloc negative fixture + RT gate, `C01–C18`, `BS01–BS09`, `V01–V25`, quick parity).
- `native-full.yml`: Scheduled/manual 69-scenario parity + 10-min drift + 64-instance memory profile.
- `sanitizers.yml`: Dedicated 16 GiB runner jobs for Plugin Common ASan/TSan, Full GeaStack ASan+UBSan, LSan, and TSan.
- `plugin.yml`: Linux (GCC + Clang) & Windows (MSVC) `MORSE.vst3` build, Steinberg `validator`, and artifact upload.
- `benchmarks.yml`: Manual 5-round benchmark runner (`default` vs `compact`).
