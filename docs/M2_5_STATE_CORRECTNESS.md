# M2.5 State Correctness & Pattern Snapshot Architecture (P0-1 & P0-2)

## 1. Strict Separation of State Domains

M2.5 establishes five non-overlapping state domains inside `MorsePluginEngine`:

1. **Persistent Host/UI State (`hostState_`)**: The 19 persistent parameters, `monoToStereo`, and all 4 pattern banks (`AL`, `AR`, `BL`, `BR`). Serialized by `getStateBinary()` and `exportWebJson()`.
2. **Audio-Thread Persistent Mirror (`audioParams_[]`, `audioBank*`, `audioMonoToStereo_`)**: Authoritative audio-thread values for persistent parameters and patterns, updated from both UI snapshots and host automation.
3. **Audio-Thread Temporary Overrides (Non-Persistent)**: Host Sync tempo (`ctx.tempoBpm`) is sent exclusively to `morse_set_parameter(dsp_, MORSE_PARAM_BPM, effectiveBpm)` and **never** mutates `audioParams_[kParamBpm]`.
4. **Transient Playback State (`MorsePluginTelemetry`)**: Playhead (`stepIndex`, `stepPhase`, `cycleProgress`, `playingBank`, `pendingBank`, `chainPosition`, `cycleCount`), peak meters, and envelope meters. Never serialized.
5. **DSP Internal Smoothers**: Instantaneous one-pole smoother trajectories inside GeaStack `MorseProcessor`.

## 2. Wait-Free Bidirectional Synchronization (Zero Locks, Zero Allocs)

### Host -> Audio (`TripleBuffer<MorseControlSnapshot>`)
- **Complete Snapshots Always (P0-2 Fix)**: Every call to `publishControlSnapshot()` writes all 19 parameters, `monoToStereo`, AND all 4 complete 32-step banks (`AL`, `AR`, `BL`, `BR`, ~2.5 KB total) into the triple buffer.
- **Monotonic Revision Vectors**:
  - `paramRevisions[19]`: incremented **only** for parameters actually edited by the host/UI thread (or all on full state restore / preset load).
  - `patternRevision`: incremented whenever `loadFactoryPreset()`, `setStepFromUi()`, `setStateBinary()`, or `importWebJson()` modifies patterns.
  - `monoToStereoRevision`, `snapSmoothersSeq`, `resetClockSeq`, `fullStateRestoreSeq`, `bankSelectForceSeq`: monotonic sequence counters so queued requests (e.g., `snapSmoothers` or pattern edits) can never be cleared by a subsequent parameter publish before `process()` runs.
- **Selective Audio Application**: On the audio thread, `applySnapshotOnAudioThread()` applies parameter `i` only if `fullRestore || snap.paramRevisions[i] > appliedParamRevisions_[i]`. Editing Parameter B from the UI can never overwrite Parameter A previously mutated by host automation.

### Audio -> Host (`TripleBuffer<MorsePersistentAudioMirror>`)
- **Dirty-Only Publication (P0-1 Fix)**: When host automation (or a host-automated `kParamFactoryPreset` switch) mutates persistent state inside `process()` or `processParameterFlush()`, the audio thread bumps `audioParamSeq_[i]` (and `audioPatternSeq_` on factory preset switch) and publishes a `MorsePersistentAudioMirror` carrying both `paramAudioSeq[]` and `ackUiParamRev[]`.
- **Conflict-Free Host Merge**: Before every non-RT read or write (`getParameterPlain`, `getParameterNormalized`, `getStateBinary`, `exportWebJson`, `setParameter*FromUi`, `setStepFromUi`, `loadFactoryPreset`), `syncHostStateFromAudioMirror()` consumes the latest mirror wait-free and merges field `i` only when `m.paramAudioSeq[i] > lastMergedAudioParamSeq_[i]` **and** `m.ackUiParamRev[i] == hostParamRevisions_[i]`, guaranteeing a stale audio mirror can never revert a newer UI edit.
- **Zero-Frame Flush (`S12`)**: `MorsePluginEngine::processParameterFlush()` applies all queued automation events on the audio thread and publishes the reverse mirror with zero heap allocations and without invoking `morse_process_block()`.

## 3. Regression Verification (`S01–S12` & `P01–P10`)

All 22 state and pattern persistence regression tests passed in `morse_plugin_host_tests` (`release-compact`):

| Suite | Scenarios | Result | Key Metrics |
| :--- | :--- | :--- | :--- |
| **P0-1 State Persistence** | `S01`–`S12` (single/multi continuous, discrete, bypass, host preset, UI+auto isolation, save/restore parity, Host Sync BPM preservation, pre-`prepare()` & mid-playback restore, last-frame event, 0-frame flush) | **12/12 PASS** | `bitMismatches = 0`, `internalBpm = 117.5` preserved under `hostTempo = 163.25`, `0-frame flush allocs = 0` |
| **P0-2 Pattern Snapshot** | `P01`–`P10` (`loadFactoryPreset(7)` + redundant `Depth` over 102,400 DC frames, Gate edit, 100 rapid edits, 2 consecutive presets, `setStepFromUi`, dual-bank A+B edits, live edits, restore+auto, 200 concurrent multi-thread bursts, all 16 presets) | **10/10 PASS** | `P01 maxAbsDiff = 0.000000`, `16/16 presets bitMismatches = 0` |
| **TSan Concurrency** | `PluginCommonSanitizerTest` (30,000 concurrent bidirectional `TripleBuffer` iterations) | **PASS** | `0` data races under ThreadSanitizer |
