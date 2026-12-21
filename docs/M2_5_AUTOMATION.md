# M2.5 Sample-Accurate Dense Automation & Overflow Policy

## 1. Zero-Allocation Fixed-Capacity Queue Design

`SampleAccurateAutomationQueue` (`plugin/common/MorseAutomation.h`) retains a strict fixed capacity (`kMaxBlockEvents = 256`) with inline stack/member arrays and **zero dynamic heap allocations** on the real-time audio thread.

In M2, pushing more than 256 events in a single block silently dropped all subsequent events, risking lost final ramp values or missed discrete switches (such as `Bypass`, `Division`, or `FactoryPreset`).

## 2. M2.5 Deterministic Coalescing, Priority & Final-Value Latch

M2.5 introduces four deterministic guarantees while preserving O(1) memory and bounded O(kMaxBlockEvents) time:

1. **Same-`(sampleOffset, paramId)` Coalescing**: Multiple writes targeting the same parameter on the same sample offset overwrite in-place without consuming an extra queue slot (`coalescedCount()` diagnostic counter).
2. **Per-Parameter Final-Value Latch (`latestByParam_[19]`)**: Every accepted push updates the highest-`(sampleOffset, sequence)` event for that parameter. Even under extreme overflow (e.g., 4,096 events in one block across all 19 parameters), every parameter is guaranteed to reach its exact final value before block end and persist into `MorsePersistentAudioMirror`.
3. **Critical Discrete Event Priority**: Structural/discrete parameters (`Bypass`, `Sync`, `Division`, `Steps`, `Swing`, `Pattern`, `Chain`, `Quantize`, `FactoryPreset`) preempt intermediate non-endpoint continuous ramp points when the queue is full.
4. **Ramp Endpoint Thinning**: When a continuous parameter overflows the queue, intermediate ramp points are thinned while preserving the ramp's starting point and latest endpoint, or borrowing an intermediate slot from the chattiest continuous parameter so quieter parameters remain represented.

## 3. Dense Automation Stress Verification (`A01–A10`)

All 10 dense automation scenarios passed under `--wrap=malloc/calloc/realloc/free` real-time allocation auditing with **`0` allocations and `0` deallocations**:

| ID | Scenario | Pushed | Coalesced | Overflow | Final State Exact | RT Allocs |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: |
| `A01` | 255 events/block (below capacity) | 255 | 0 | 0 | Yes (`0.950000`) | `0` |
| `A02` | 256 events/block (exact capacity) | 256 | 0 | 0 | Yes (`0.950000`) | `0` |
| `A03` | 257 events/block (1 above capacity) | 257 | 0 | 1 | Yes (`0.950000`) | `0` |
| `A04` | 512 events/block | 512 | 0 | 256 | Yes (`0.950000`) | `0` |
| `A05` | 1,024 events/block | 1,024 | 0 | 768 | Yes (`0.950000`) | `0` |
| `A06` | 4,096 events/block (2,048 frames) | 4,096 | 2,048 | 1,792 | Yes (`0.950000`) | `0` |
| `A07` | 4,096 events across all 18 non-preset params | 4,096 | 0 | 3,840 | **18/18 exact** | `0` |
| `A08` | 1,000 events on frame 42 for Depth | 1,000 | 999 | 0 | Yes (`0.999`, 1 slot) | `0` |
| `A09` | Critical `Division` + `Bypass` amidst 2,000 continuous events | 2,002 | 0 | 1,746 | `div=10`, `bypass=1`, ramps exact | `0` |
| `A10` | Zero-frame block with 512 dense events | 512 | 511 | 0 | Yes (`0.816500`) | `0` |
