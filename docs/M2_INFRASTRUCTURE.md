# M2 Infrastructure — Lockfile, Run-Scoped Reports, Alloc Regression Gate & Bank Separation (M2.0)

## 1. Reproducible Dependency Lockfile (`M2.0.1`)
- Removed stale `/bun.lock` and regenerated `/package-lock.json` cleanly via npm (`154` total entries including cross-platform optional packages for Tailwind oxide, esbuild, rolldown, and lightningcss).
- Pinned `@geastack/compiler` at `1.0.101`.
- Verified isolated clean install (`npm ci` in `/tmp/morse-ci-test`): exited `0`, added `68` packages in `11s`, zero `--force` or `--legacy-peer-deps` flags.
- CI workflow `.github/workflows/web.yml` enforces `npm ci` on both **Node 22** and **Node 24**.

## 2. Run-Scoped Report Architecture (`M2.0.2`)
- Implemented `/tools/geastack/run-context.mjs` and `/tools/geastack/run-m2-report.mjs`.
- Every run stores provenance in `tools/parity/reports/runs/<runId>/manifest.json`:
  - `runId`, `timestamp`, `commitSha`, `dspSourceHash` (SHA-256 of `src/dsp/*.ts`, `morse_native_entry.ts`, `morse_c_api.h`, `morse_c_api.cpp`), `geatscVersion`, `cxxCompiler`, `flags`, `os`, `arch`, `nodeVersion`, `buildConfig`.
- `writeRunArtifact()` refuses to mix different `dspSourceHash`, `buildConfig`, or `geatscVersion` into the same `runId`.
- `run-m2-report.mjs` refuses missing `--run-id`, missing required artifacts, or stale hashes. Historical M1/M1.5 artifacts are only loaded under an explicitly labeled `historicalComparisonBaseline` field.

## 3. Hard RT Allocation Regression Gate & Negative Fixture (`M2.0.3`)
- Updated `/native/allocation/morse_native_alloc_trace.cpp` and `/tools/geastack/run-alloc-trace.mjs` with mandatory failure gates:
  - `--fail-on-rt-allocation` (exit `2`)
  - `--fail-on-rt-deallocation` (exit `3`)
  - `--fail-on-trace-overflow` (exit `4`)
- Separated lifecycle phases (`INIT`, `CONFIG`, `DESTROY`) from **11 hard RT phases** (steady-state processing, live param modulation, bypass toggle, step edits, bank switching, chain wraps, stereo modes, ratchets, telemetry fill).
- Added `/native/allocation/morse_alloc_negative_fixture.cpp` proving that our `--wrap=malloc/calloc/realloc/free` interceptor reliably catches deliberate RT allocations (exit `2`), RT deallocations (exit `3`), and ring overflow (exit `4`) — **3/3 PASS**.
- Verified on real GeaStack DSP (`release` and `release-compact`): **0 RT allocs, 0 RT deallocs, 0 RT bytes, 0 overflows** across all 11 RT phases.

## 4. UI Bank Editing vs Playback Separation (`M2.0.4`)
- Created `/src/state/bankControl.ts` (`isActiveChainMode`, `getChainSequence`, `resolveBankButtonClick`, `resolveExplicitPlaybackBankAction`, `resolvePresetLoadBankState`).
- Extended `TelemetrySnapshot` (`src/dsp/DspTypes.ts`), `MutableTelemetryBuffer` (`src/dsp/MorseProcessor.ts`), and `AudioEngine.ts` with `chainPosition` (and fixed `cachedBank` initialization so startup never dispatches a spurious `selectBank`).
- Updated `src/App.tsx` and `src/components/Transport.tsx`: clicking Bank A/B while chained (`AB`/`AABB`/`AAAB`/`ABBA`) changes `editingBank` only without disrupting playback; shows chain slot (`AB:1/2`) and explicit `CUE`/`PLAY` trigger for playback switching.
- Added 6 Vitest tests in `src/tests/dsp.test.ts` — **26/26 tests PASS**.
