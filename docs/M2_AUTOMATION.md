# M2 Sample-Accurate Automation (`MorseAutomation.h`)

## 1. Design Goals
- **Sample-Accurate Timing**: Honor VST3 `IParameterChanges` / `IParamValueQueue` sample offsets down to the exact frame within any audio buffer.
- **Hard Real-Time Zero-Allocation**: Fixed-capacity POD array (`kMaxBlockEvents = 256` events per block) stored as a member of `MorseProcessor` — zero `std::vector` resizing, zero `malloc`/`free`.
- **Smoother & Clock Continuity**: Sub-block slicing preserves all DSP smoothers (`GainSmoother`), envelope states, and clock sample cursors seamlessly across split boundaries.

## 2. Processing Algorithm (`MorsePluginEngine::process`)
1. Host/VST3 wrapper clears `SampleAccurateAutomationQueue` and pushes `(sampleOffset, paramId, normalizedValue)` points, clamping offsets safely to `[0, frames - 1]`. Excess events beyond `256` increment `overflowCount` without reallocating.
2. `sortBySampleOffset()` performs an in-place **stable insertion sort** keyed by `(sampleOffset, sequence)` — O(N) on already-ordered DAW queues and deterministic when multiple events land on the same frame or target the same parameter repeatedly.
3. Frame-0 events (`sampleOffset == 0`) are applied **before** `HostSyncTracker::evaluate()` so sync/division/length/swing automation at block start immediately informs Host Sync.
4. The audio loop iterates `cursor` from `0` to `frames`:
   - Applies all events scheduled at `sampleOffset == cursor`.
   - Computes `nextSplit = min(frames, nextEvent.sampleOffset)` and calls `morse_process_block(..., nextSplit - cursor)`.
   - When Host Sync is active and host tempo is authoritative, host BPM remains preserved over conflicting internal BPM writes.

## 3. Empirical Verification
- **`V15` (Mid-block split parity)**: Single 256-frame block with Depth + Gate automation at offset `37` matched a manually pre-split `[0..37) + [37..256)` reference with **`0` bit mismatches** (`BIT_EXACT`).
- **`V16` (Edge & repeated events)**: Simultaneous events on frames `0`, `64`, and `frames - 1` (`127`), including repeated updates on the same parameter in unsorted push order, resolved cleanly with `0` overflows and finite output.
- **`V24` Sub 3 (Layer D Parity)**: Unsorted mid-block Depth + BPM (offset `53`) + Mix (offset `191`) events matched standalone C ABI reference with **`0` bit mismatches**.
- **`V25` (RT Alloc Proof)**: 400 blocks with 3 mid-block automation events per block executed with **`0` allocs, `0` deallocs**.
