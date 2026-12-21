# M2 Host Sync — Musical Timeline Alignment (`MorseHostSync.h`)

## 1. Sync Modes
Controlled by stable parameter `kParamSync` (ID `101`):
- **`Internal` (`0`)**: Ignores host stop/PPQ and runs continuously on MORSE's sample-accurate internal clock at `kParamBpm` (ID `102`).
- **`Host Sync` (`1`, default)**: Locks tempo, transport running state, and musical position to the DAW's `ProcessContext` (`tempo`, `projectTimeMusic`, `kPlaying`, `cycleStartMusic`, `cycleEndMusic`). If the host omits `ProcessContext`, falls back gracefully to internal free-running mode.

## 2. Exact Mathematical Mapping (PPQ -> Step, Sample Cursor, Cycle & Chain)
Given host `ppq` (quarter notes), `bpm` (clamped `30..300`), `divisionIndex` (`0..13`), `length` (`1..32`), `swing` (`0.50..0.75`), `chainMode` (`0..5`), and `sampleRate`:

1. **Cycle Duration**: `nominalStepPpq = kDivisionMultipliers[divisionIndex]`; `cyclePpq = nominalStepPpq * length`.
2. **Pre-Roll (`ppq < 0`)**: Wraps safely modulo `cyclePpq` (`cycleCount = 0`) so count-in aligns seamlessly into step `0` at `ppq = 0.0` with zero negative indices or NaNs.
3. **Alternating Swing & Odd Lengths**:
   - Even step `2k`: `durPpq = 2 * nominalStepPpq * swing`
   - Odd step `2k+1`: `durPpq = 2 * nominalStepPpq * (1 - swing)`
   - Final unpaired step when `length` is odd (`length % 2 == 1` and `i == length - 1`): `durPpq = nominalStepPpq`.
   - Total cycle duration is identically `length * nominalStepPpq = cyclePpq`.
4. **Exact Sample Cursor**: `stepSampleCursor = offsetInStepPpq * (60.0 / bpm) * sampleRate`, clamped to `[0, stepDurationSamples - 1e-9]`.
5. **Chain Mode Alignment**: `chainPosition = cycleCount % chainLength`, mapping `AB`, `AABB`, `AAAB`, and `ABBA` deterministically to Bank A (`0`) or Bank B (`1`).

## 3. Continuity Guard & Stop Passthrough
- **Continuity Check (`kContinuityTolerancePpq = 1e-4` beats)**: On every block, `HostSyncTracker` predicts `expectedNextPpq = prevPpq + (frames / sr) * (bpm / 60)`. When the host advances continuously within tolerance (and no loop wrap or timing parameter change occurred), MORSE does **NOT** issue a hard resync — allowing the internal GeaStack sample clock to run uninterrupted for **bit-exact** continuous playback (`V08`: 100 contiguous blocks -> `resyncCount = 1`; `V24` Layer D Sub 4: `0` bit mismatches vs standalone!).
- **Discontinuities**: Transport start, forward/backward seek (`V09`), DAW loop wraparound (`V10`), and negative PPQ pre-roll (`V11`) immediately invoke the zero-alloc `morse_set_musical_position()` hook.
- **Host Sync + Stopped (`V12`)**: Invokes `morse_stop()`, smoothly ramping via MORSE's internal `GainSmoother` to unity dry passthrough (`finalPassthroughErrL = 1.75e-5`, `maxSampleJump = 0.00195` after 85 ms — click-free).
