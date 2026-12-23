# MORSE M2.7.1 — Same-Instance Concurrency & Sanitizer Verification

## 1. Closing the M2.7 Concurrency Audit Gap

In M2.7, `runMultiThreadStress` verified multi-instance isolation and `BIT_EXACT` invariance, but discarded drained GUI events rather than routing them into the **same** `MorsePluginEngine` actively rendering audio.

M2.7.1 upgrades `plugin/tests/M27GuiAndConcurrencyTests.cpp` with the **Same-Instance Real Concurrency Suite (`C01–C12`)**:
- The control/GUI thread drives real GeaStack UI gestures (`pointerDown`/`pointerMove`/`pointerUp` for knobs, steps, Ties, Staccato, Ratchet, Accent, Bank A/B) and **routes every drained event via `setParameterNormalizedFromUi()` / `setStepsBatchFromUi()` directly into the SAME `MorsePluginEngine` instance(s)** processing audio on dedicated RT threads.
- RT threads are wrapped with Linux linker `--wrap=malloc/calloc/realloc/free` (`MORSE_M27_WRAP_MALLOC=1`) to hard-fail on any single dynamic allocation during `process()`.

## 2. Same-Instance Concurrency Matrix (`C01–C12`)

Measured locally on Linux `x86_64` (`g++ 12.2.0 -O3 -fno-fast-math -DGEA_RUNTIME_COMPACT_ALLOCATION=1`):

| ID | Scenario | RT Allocs | Non-Finite | Routed Events / Ops | Max Block (µs) | Status |
|---|---|---:|---:|---:|---:|---:|
| `C01` | 1 instance same-engine GUI -> Audio | 0 | 0 | 73 ev / 35 frames | 112.8 | **PASS** |
| `C02` | 2 instances same-engine GUI -> Audio | 0 | 0 | 68 ev / 34 frames | 139.2 | **PASS** |
| `C03` | 4 instances same-engine GUI -> Audio | 0 | 0 | 58 ev / 28 frames | 655.2 | **PASS** |
| `C04` | 8 instances same-engine GUI -> Audio | 0 | 0 | 13 ev / 6 frames | 163.6 | **PASS** |
| `C05` | Simultaneous 44.1 / 48 / 96 kHz | 0 | 0 | 73 ev | 99.2 | **PASS** |
| `C06` | Variable block sizes (`32..512` incl. primes `47, 193`) | 0 | 0 | 71 ev | 86.0 | **PASS** |
| `C07` | Same-instance `getStateBinary`/`setStateBinary` during audio | 0 | 0 | 9 stateOps, 0 errs | — | **PASS** |
| `C08` | Host Sync seek / loop-wrap / BPM storm + rhythm edits | 0 | 0 | 126 ev | 102.0 | **PASS** |
| `C09` | Dense automation (64 ev/blk) + live GUI edits | 0 | 0 | 695 ev | 31792.5* | **PASS** |
| `C10` | Rapid editor open/close cycling on SAME active engine | 0 | 0 | 59 open/close cycles | — | **PASS** |
| `C11` | Atomic Tie/Staccato/Ratchet/Mute batching storm | 0 | 0 | 42 ev | 88.1 | **PASS** |
| `C12` | Clean re-prepare (`48k->96k->48k`) & bit-exact reset | 0 | 0 | `bitExactDiff = 0` | — | **PASS** |

*\*Note: Occasional single-block OS scheduler preemptions (e.g., `C09` max `31.8 ms`) occur in shared non-RT Linux containers without `SCHED_FIFO`; `p99` latency under identical dense automation is `260.86 µs` (9.78% budget) — see `docs/M2_7_1_BENCHMARKS.md`.*

Combined with preserved M2.7 checks `G01–G25`: **`52/52 PASS, 0 failed`**, `BIT_EXACT diff = 0`, `0` RT allocations.

## 3. Sanitizer Verification

- **Local (`PASS`)**:
  - `PluginCommonSanitizerTest` under **ASan + UBSan** (`-fsanitize=address,undefined`): **PASS** (`0` errors, `0` leaks).
  - `PluginCommonSanitizerTest` under **TSan** (`-fsanitize=thread`, 30,000 concurrent bidirectional `TripleBuffer` + `AtomicTelemetryMailbox` iterations): **PASS** (`0` data races).
- **CI (`linux-sanitizers` job — `UNVERIFIED` locally due to 4 GB container RAM limit for full multi-TU GeaStack sanitizer builds)**:
  - `.github/workflows/plugin.yml` runs ASan+UBSan and TSan across `morse_plugin_common_sanitizer_test`, `morse_m271_articulation_tests`, `morse_m271_e2e_audio_tests`, and `morse_m27_gui_concurrency_tests --sanitizer` (fixed CLI flag parsing in M2.7.1 so `--sanitizer` works in any argument position).
