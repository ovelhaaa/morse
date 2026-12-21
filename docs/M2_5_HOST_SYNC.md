# M2.5 Host Sync & Mid-Block Automation Invariance (P0-3)

## 1. Root Cause Analysis

In M2, `MorsePluginEngine::process()` evaluated `HostSyncTracker::evaluate()` once at sample offset `0` before splitting the block for sample-accurate automation. When a timing geometry parameter (`Division`, `Steps`, `Swing`, `Chain`, `Sync`, or a preset with different timing) changed at sample offset `k > 0` inside a block of `N` frames:

- The DSP's `clockSetDivisionIndex()` rescaled the existing `stepSampleCursor` proportionally (`64 / 6000 * 3000 = 32`, advancing `+64` to `96 / 3000 = 0.0320000000`) rather than aligning to the host timeline's absolute musical position at offset `k`.
- Splitting the same 128 frames into two 64-frame blocks evaluated Host Sync at the start of block 2 (`PPQ = 64 / 24000`), setting `stepSampleCursor = 64` and advancing `+64` to `128 / 3000 = 0.0426666667`.

This violated block-size invariance: the plugin's rhythmic phase depended on the DAW's audio buffer size.

## 2. Per-Segment Host Sync Architecture

Inside `MorsePluginEngine::process()`, each automation sub-segment `[cursor, nextSplit)` of length `segFrames = nextSplit - cursor` now executes in strict order:

1. **Apply events at `cursor`**: All automation events scheduled at `sampleOffset == cursor` are applied via `applyAutomationEventOnAudioThread()`.
2. **Compute exact segment PPQ**:
   $$\text{segPpq} = \text{blockStartPpq} + \frac{\text{cursor}}{\text{sampleRate}} \cdot \frac{\text{hostTimelineBpm}}{60}$$
   Using cumulative `cursor` from block start avoids floating-point drift across dense sub-block splits. `hostTimelineBpm` uses the host's authoritative tempo (`ctx.tempoBpm`) even during segments where `kParamSync` starts OFF and toggles ON mid-block (`H08`). Active host loop bounds wrap `segPpq` cleanly modulo `(loopEndPpq - loopStartPpq)`.
3. **Evaluate `HostSyncTracker::evaluate(..., segCtx, ..., segFrames)`**:
   - **Timing geometry changed** (`Division`, `Steps`, `Swing`, `Chain`, `Sync` `0 -> 1`, transport start, seek, or loop wrap): `timingConfigChanged` triggers `needsHardResync = true`, computing the exact `(stepIndex, stepSampleCursor, cycleCount, playingBank, chainPosition)` via `computeMusicalPositionFromPpq(segPpq, ...)` and calling `morse_set_musical_position()`.
   - **Non-timing parameter changed** (`Depth`, `Gate`, `Mix`, `Attack`, `Release`, `Shape`, `Output`, `StereoMode`, `StereoOffset`, `Bypass`, `Pattern`): `timingConfigChanged` is `false` and `|segPpq - expectedNextPpq_| <= 1e-4` -> `needsHardResync = false`, **zero spurious resyncs**, preserving unbroken clock continuity and quantized bank switches (`pendingBank`).
4. **Process audio**: `morse_process_block()` runs for `segFrames` frames through the canonical GeaStack C++20 DSP.

## 3. Regression Verification (`H01–H16`)

All 16 block-size invariance tests passed with **`maxAudioDiff = 0.0` and `bitMismatches = 0`** across audio L/R, `stepIndex`, `stepPhase`, `cycleProgress`, `playingBank`, `chainPosition`, `pendingBank`, and `transportState`:

| ID | Scenario | Audio `bitMismatches` | Telemetry Match |
| :--- | :--- | :---: | :--- |
| `H01` | 128 vs 64+64, `Division 1/16 -> 1/32` at frame 64 | `0` | `step=0`, `phase=0.0426666667` (matches exact analytical `128/3000`) |
| `H02` | 512 vs 8x64, `Division` at frame 192 | `0` | `step=0`, `phase=0.170667` |
| `H03` | Irregular blocks `[37, 91, 13, 115]` vs `[256]` | `0` | `step=2`, `phase=0.5224` |
| `H04` | Multiple mid-block divisions (straight -> `1/8T` -> `1/16D`) | `0` | `step=6`, `phase=0.697007` |
| `H05` | Mid-block `Steps` change (`16 -> 7` odd length) | `0` | `step=5`, `phase=0.521333` |
| `H06` | Mid-block `Swing` change (`0.50 -> 0.68`) | `0` | `step=1`, `phase=0.0958333` |
| `H07` | Mid-block `Chain Mode` (`A -> ABBA`) at cycle > 0 | `0` | `bank=1/1`, `chainPos=2/2` |
| `H08` | Mid-block `Sync` toggle (`Internal -> Host Sync`, mismatched BPMs) | `0` | `step=6`, `phase=0.0248889` |
| `H09` | Simultaneous `Division + Gate`; separate non-timing `Gate/Depth/Mix` | `0` | `nonTimingResyncs = 0` |
| `H10` | Host seek followed by mid-block `Division` | `0` | `step=14`, `phase=0.0426667` |
| `H11` | Host loop wrap after mid-block `Division` | `0` | `step=0`, `phase=0.0693333` |
| `H12` | Mid-block timing change inside tied step | `0` | `step=1`, `phase=0.0426667` |
| `H13` | Mid-block timing change inside ratcheted step (`08. TAPE STUTTER`) | `0` | `step=1`, `phase=0.0106667` |
| `H14` | Mid-block automation on exact step boundary (`PPQ = 0.25`) | `0` | `step=2`, `phase=0.0213333` |
| `H15` | 5 simultaneous events at same offset (`Div+Steps+Swing+Chain+Depth`) | `0` | `step=3`, `phase=0.100702` |
| `H16` | Circular all-tied pattern with mid-block `Division` | `0` | `step=4`, `phase=0.0426667` |
