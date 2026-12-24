# MORSE M3.2.1 — Real-Time Safety & Concurrency Audit

**Version**: `0.3.2.1 experimental`  
**Audit Scope**: `MorseProcessor::process()`, `MorsePluginEngine::process()`, `MorseMidiRouter`, `SampleAccurateAutomationQueue`, wait-free mailboxes (`TripleBuffer` / `TelemetryMailbox`), and thread boundaries with `MorseController`, `MorseUserPresetStore`, and `MorseVstguiEditor`.

---

## 1. Audio Callback Invariants Audited

| Invariant | Status | Implementation Proof |
|---|---|---|
| Zero heap allocations (`malloc`/`calloc`/`realloc`/`new`) in audio path | **PASS (Verified Locally)** | Linker-wrapped `--wrap=malloc/calloc/realloc` in `M321StabilizationTests` (`G01–G07`), `M32MidiAndPerformanceTests`, `HostSimulation`, and `M27GuiAndConcurrencyTests`: **`0` RT allocations** across all scenarios |
| Zero mutexes / locks / syscalls / sleeps in audio path | **PASS (Audited + Stress)** | All Host <-> Audio communication uses wait-free `TripleBuffer` (`controlMailbox_`, `persistentMirrorMailbox_`, `midiTelemetryMailbox_`, `telemetryMailbox_`) with `std::atomic` acquire/release semantics |
| Zero file I/O / JSON parsing / logging in audio path | **PASS (Architectural)** | `MorseUserPresetStore` lives exclusively on `MorseController` (UI/Controller thread); `MorseMidiLearnController` lives exclusively on `MorseController`; audio thread never touches `std::filesystem`, `<fstream>`, or JSON |
| Zero GeaStack UI runtime calls on audio thread | **PASS (Architectural)** | `MorseMiniUiInstance` runs solely on the GUI/message thread inside `MorseVstguiEditor`; DSP uses `morse_c_api.h` v2 with `-DGEA_RUNTIME_COMPACT_ALLOCATION=1` |
| Zero data races on Performance Lock mask | **PASS (Fixed in M3.2.1)** | Replaced unsafe `engine_.hostState().performanceLockMask` read in `MorseProcessor.cpp` with audio-thread-owned `engine_.audioPerformanceLockMask()` (updated wait-free inside `applySnapshotOnAudioThread`) |
| Bounded worst-case complexity in `process()` | **PASS (Verified)** | `SampleAccurateAutomationQueue` capped at `256` events/block (`O(1)` coalescing); `pendingRestartOffsets_` capped at `16` sorted offsets/block; `MorseMidiRouter` iterates at most `kMaxMidiSlots = 24` slots |
| Finite & bounded stereo output under concurrent stress | **PASS (Verified)** | `G08`: all `512,000` stereo samples across `2,000` concurrent UI/Audio blocks verified finite (`0` NaN, `0` Inf, `0` blowups) |

---

## 2. Specific RT & Concurrency Bugs Fixed in M3.2.1

1. **`MorseProcessor.cpp` Data Race on `performanceLockMask`**:
   - *Before*: `MorseProcessor::process()` read `engine_.hostState().performanceLockMask` directly from the audio thread while UI/Controller mutated `hostState_`.
   - *After*: Exposed `uint32_t audioPerformanceLockMask() const noexcept` on `MorsePluginEngine`, returning the audio-thread-owned `audioPerfLockMask_` synchronized via `controlMailbox_`.
2. **`SampleAccurateAutomationQueue` Uninitialized Intrusive Heads**:
   - *Before*: `paramHead_[]`, `paramTail_[]`, `paramMinSlot_[]`, `paramMaxSlot_[]`, `paramLastSlot_[]` defaulted to `0` until `clear()` was called, corrupting slot 0's doubly-linked list on any freshly constructed queue.
   - *After*: Added `SampleAccurateAutomationQueue() noexcept { clear(); }` so every queue starts in a valid `-1` empty state deterministically.
3. **Host Parameter Echo Prevention (`fromMidi` Tag)**:
   - *Before*: All automation events applied in `process()` could be echoed back to `data.outputParameterChanges`.
   - *After*: Only events explicitly tagged `fromMidi = 1` (originated by `MorseMidiRouter`) are forwarded to `outputParameterChanges`, preventing host automation feedback loops.
4. **Sample-Accurate `RestartPattern` (`CC88`) Sub-Block Queue**:
   - *Before*: Single boolean `midiRestartPatternPending_` collapsed mid-block restarts to sample `0`.
   - *After*: Fixed-capacity inline array `int32_t pendingRestartOffsets_[16]` (`0` heap allocs, deduplicated and insertion-sorted, reset in `prepare()`) drives sub-block splitting at exact `sampleOffset`.
5. **MIDI Learn Thread Isolation**:
   - Confirmed `MorseMidiLearnController` is never touched on the audio thread (`D08`); `MorseVstguiEditor::close()` cancels any armed Learn state cleanly so closed editors never silently capture CCs (`D04`).

---

## 3. Local RT & Sanitizer Execution Evidence

| Suite | Instrumentation | Result |
|---|---|---|
| `morse_m321_tests` (`G01–G08`, 66 tests total) | `-DMORSE_WRAP_ALLOC=1 -Wl,--wrap=malloc/calloc/realloc` | **66/66 PASS · `0` RT allocs** |
| `morse_m321_tests` (66 tests total) | `-fsanitize=address,undefined` (`detect_leaks=1:halt_on_error=1`) | **66/66 PASS · `0` leaks / `0` UB** |
| `morse_m32_tests` (44 tests total) | `--wrap=malloc/calloc/realloc/free` + ASan/UBSan | **44/44 PASS · `0` RT allocs · `0` leaks** |
| `morse_plugin_host_tests` (85 scenarios) | `--wrap=malloc/calloc/realloc/free` | **85/85 PASS · `0` RT allocs** |
| `PluginCommonSanitizerTest` | `-fsanitize=address,undefined` | **PASS · `0` errors** |
| `morse_m27_gui_concurrency_tests` (`C01–C12`, 1/2/4/8 inst) | `--wrap=malloc/calloc/realloc/free` | **52/52 PASS · `0` RT allocs · `0` allocs/frame** |
| `linux-sanitizers` TSan (`-fsanitize=thread`) | CI Workflow (`plugin.yml`) | **UNVERIFIED locally** (queued for GitHub Actions `linux-sanitizers`) |
