# M2 Dependencies & Licenses Audit

## 1. Runtime & Build Dependencies
| Component | Version / Pin | License | Scope | Shipped in VST3 Binary? |
|---|---|---|---|---|
| **MORSE DSP & Plugin Code** (`src/dsp/`, `native/adapter/`, `plugin/`) | `0.2.0` | Project License | Core DSP & plugin | Yes |
| **`@geastack/compiler`** (`geatsc` CLI) | `1.0.101` (pinned) | **Apache-2.0** (verified in `node_modules/@geastack/compiler/package.json`) | Build-time TS→C++20 transpiler | **No** (build tool only) |
| **`gea_runtime.h`** (emitted runtime header) | From `@geastack/compiler@1.0.101` | **Apache-2.0** (verified: `// SPDX-License-Identifier: Apache-2.0` line 1) | Compiled into `libmorse_geastack.a` | **Yes** (statically linked; include Apache-2.0 notice in binary distributions) |
| **Steinberg VST3 SDK** (`steinbergmedia/vst3sdk`) | Pinned tag `v3.7.12_build_20` | Dual-licensed: **GPLv3** OR **Steinberg VST3 Commercial License** | Optional (`MORSE_BUILD_VST3=ON`) | **Yes** (when building `MORSE.vst3`) |
| **React / Vite / Tailwind / Lucide / Vitest / TypeScript** | Locked in `package-lock.json` | MIT / Apache-2.0 | Web app & dev tooling only | **No** |
| **C++ Standard Library (`libstdc++` / `libc++` / MSVC CRT)** | Toolchain-provided | GCC Runtime Library Exception / Apache-2.0 with LLVM Exception / MSVC Redist | Standard C++20 runtime | Dynamically/toolchain linked |

## 2. Distribution & Compliance Notes
1. **Zero Scripting Runtime in Plugin**: `MORSE.vst3` and `morse_plugin_core` have **zero** runtime dependency on Node.js, V8, `geatsc`, or JavaScript.
2. **Apache-2.0 (`gea_runtime.h`)**: Compatible with both GPLv3 (Apache-2.0 is GPLv3-compatible per FSF) and proprietary commercial VST3 distribution (provided Apache-2.0 attribution/NOTICE is preserved).
3. **Steinberg VST3 SDK Dual License**:
   - Open-source distribution of `MORSE.vst3` binaries may use the **GPLv3** license option of VST3 SDK (keeping plugin source GPLv3-compatible and including Apache-2.0 notice for `gea_runtime.h`).
   - Closed-source / commercial distribution requires executing Steinberg's **Proprietary VST3 License Agreement** and adhering to Steinberg trademark guidelines for the "VST" mark.
4. **No Clean-Room Violation / No External DSP Libraries**: All DSP algorithms (`Clock`, `Sequencer`, `Envelope`, `PatternEngine`, `GainSmoother`, `MorseProcessor`) originate exclusively from canonical `src/dsp/*.ts`.
