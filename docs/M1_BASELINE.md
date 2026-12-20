# M1 Baseline Audit — MORSE Canonical DSP & Repository State

## 1. Purpose & Scope
This document records the pre-M1 architectural audit of **MORSE — Rhythmic Tremolo** (`src/dsp/`) prior to introducing the **M1 — GeaStack Native DSP Proof of Concept** pipeline, together with the minimal, surgical canonical DSP fixes and dependency cleanups performed during M1 without altering the web UI, presets, or musical design.

## 2. Environment & Baseline Verification
| Property | Measured Value |
|---|---|
| Workspace Path | `/app/applet` (non-git sandbox snapshot; branch/PR creation is not available in this container) |
| Node.js / npm | Node `v22.24.0` / npm `10.9.9` |
| TypeScript | `typescript@7.0.2` (strict mode, `tsc --noEmit`) |
| Test Runner | `vitest@5.1.2` |
| Native Compiler | `g++ (Debian 12.2.0-14+deb12u1) 12.2.0` (C++20) |
| CMake / Clang | Not installed in local container (`native/CMakeLists.txt` provided for CI/local dev; `tools/geastack/build.mjs` auto-selects direct `g++20` fallback when `cmake` is absent) |
| Host Hardware | Linux x86_64, 2 vCPUs, 4,096 MiB RAM, 0 MiB swap |
| GeaStack Compiler | `@geastack/compiler@1.0.101` (pinned exact version in `devDependencies`) |

## 3. Canonical DSP Architecture (`src/dsp/`)
All real-time audio processing is isolated inside `src/dsp/` with **zero imports from React, DOM, or Web Audio globals**:

| Module | Responsibility | Key Data Structures |
|---|---|---|
| `src/dsp/DspTypes.ts` | Types, `MAX_STEPS = 32`, `DIVISION_LIST` (14 divisions), `PackedPattern` (`Uint8Array` + `Float32Array`), `clamp`, `dbToLinear`, `sanitizeSample` | Fixed-size typed arrays |
| `src/dsp/Clock.ts` | Sample-accurate floating-point phase accumulator, 14 musical divisions, paired-step swing preserving pair duration, `setExternalQuarterNotePosition()` hook | Scalar `double` fields |
| `src/dsp/PatternEngine.ts` | Tie continuity queries (`isStepTiedIn`, `isStepTiedOut`), tie/ratchet normalization, Bjorklund Euclidean generator, pattern shift/reverse/invert | Pure functions over `PackedPattern` |
| `src/dsp/Envelope.ts` | 4 attack/release curves (`linear`, `smooth`, `exponential`, `optical`), standalone/tied/ratchet evaluation, smooth level glide between tied accents, `sampleCycleEnvelopeCurve` | Pure math (`Math.cos`, `Math.exp`, `Math.pow`) |
| `src/dsp/GainSmoother.ts` | Exponential 1-pole click-free parameter smoother (`coeff = exp(-1 / (sr * tau))`) | Scalar `double` state |
| `src/dsp/StereoEngine.ts` | 4 stereo modes (`linked`, `offset`, `inverse`, `independent`) writing normalized L/R envelopes into a 2-float scratch buffer | Fixed `Float32Array(2)` |
| `src/dsp/Sequencer.ts` | Dual pattern banks (`A`/`B`, L/R), 6 A/B chain modes (`A`, `B`, `AB`, `AABB`, `AAAB`, `ABBA`), quantized/immediate bank switching | 4 pre-allocated `PackedPattern` buffers |
| `src/dsp/MorseProcessor.ts` | Top-level stereo processor (`processBlock`), 5 smoothers (`depth`, `mix`, `outputGain`, `activeMix`, `panicMute`), transport (`playing`/`paused`/`stopped`), panic mute, optional metering & oscilloscope ring buffer | Pre-allocated typed arrays & mutable telemetry buffer |

## 4. Baseline Findings & Surgical Fixes Applied in M1
Before evaluating GeaStack codegen, the baseline audit identified four concrete issues in the repository:

1. **Confirmed Bug — A/B Chain Mode Reset on Unrelated Parameter Updates (`src/dsp/Sequencer.ts`)**:
   - **Root cause**: `Sequencer.setChainMode(mode)` unconditionally reset `chainPosition = 0`, `playingBank = seq[0]`, and `pendingBank = -1` even when `mode === this.chainMode`. Because the UI sends full parameter snapshots through `MorseProcessor.applyParameters()`, tweaking any unrelated parameter (e.g., `depth` or `gate`) while `AB` / `AABB` / `AAAB` / `ABBA` was playing on Bank `B` snapped playback back to Bank `A` and discarded pending quantized bank switches.
   - **Fix**: Made `setChainMode(mode)` and `setLength(length)` idempotent (no-op when unchanged), added explicit getters (`getChainMode()`, `getChainPosition()`), aligned manual immediate bank switches with the active chain position, and added `M1-REG-1`, `M1-REG-2`, and `M1-REG-3` regression tests in `src/tests/dsp.test.ts`.

2. **Metering Coupling & Telemetry Object Allocation (`src/dsp/MorseProcessor.ts`, `src/worklets/morse.worklet.ts`)**:
   - **Root cause**: `processBlock()` unconditionally ran peak/RMS/scope tracking even when headless or native hosts do not consume meters, and `consumeTelemetry()` allocated a fresh JS object per telemetry snapshot.
   - **Fix**: Added `setMeteringEnabled(boolean)` / `isMeteringEnabled()` (defaulting to `true` to preserve existing web behavior), introduced zero-allocation `fillTelemetry(out, scopeOutL, scopeOutR)` + `createMutableTelemetryBuffer()`, updated `morse.worklet.ts` to reuse a pre-allocated payload object, and kept `consumeTelemetry()` backward-compatible. Also made `setSampleRate()` and `bypass` updates idempotent.

3. **Insufficient Block-Size Invariance Coverage (`src/tests/dsp.test.ts`)**:
   - **Root cause**: Baseline `TEST 16` only checked the final sample of the 2-second render (`resA.outL[totalSamples - 1]`) and tested only `128` vs `512` frames.
   - **Fix**: Strengthened `TEST 16` to assert exact bit-for-bit equality on **every sample** across `44.1 kHz`, `48 kHz`, and `96 kHz`, added `M1-REG-4` (exact sample-for-sample invariance across block sizes `1`, `16`, `127`, `257`, and variable mixed blocks), and added `M1-REG-5` (long-run precision across 5 non-integer BPMs: `73.7`, `91.3`, `123.4`, `137.9`, `179.5`).

4. **Unused Template Dependencies & `esbuild` Version Conflict (`package.json`)**:
   - **Root cause**: Unused starter-template packages (`@google/genai`, `express`, `dotenv`, `@types/express`, `autoprefixer`, and pinned `esbuild@0.25.0` conflicting with Vite 8's bundled toolchain) remained in `package.json`.
   - **Fix**: Removed unused packages, pinned `@geastack/compiler@1.0.101`, and added standardized `test:dsp` and `native:*` / `parity:*` npm scripts.

## 5. Post-Cleanup Baseline Verification
- `npm run lint` (`tsc --noEmit`): **PASS** (0 errors).
- `npm test` (`vitest run`): **23 / 23 PASS** (`src/tests/dsp.test.ts` — 18 original tests + 5 new M1 regression tests).
- `npm run build` (`vite build`): **PASS** (web app and `AudioWorklet` preserved untouched in behavior).
