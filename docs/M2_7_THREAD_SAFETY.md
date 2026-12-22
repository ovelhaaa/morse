# M2.7 Thread Safety, ODR & GeaStack DSP+GUI Concurrency Audit

## 1. Strict Threading Model & Real-Time Audio Isolation

MORSE v0.2.7 enforces hard isolation between the real-time audio thread and the non-RT host UI/message thread:

| Component | Thread | Synchronization / Memory Rules |
|---|---|---|
| `MorseProcessor::process()` -> `MorsePluginEngine::processBlock()` -> GeaStack DSP (`morse_c_api`) | Real-Time Audio Thread | **Zero** mutexes, **zero** heap allocations (`--wrap=malloc` verified 0 RT allocs), **zero** `IMessage` calls, **zero** VSTGUI calls. Reads state via lock-free `TripleBuffer`, publishes telemetry via wait-free `AtomicTelemetryMailbox`. |
| `MorseProcessor::notify()` / `getState()` / `setState()` | Host UI / Message Thread | Handles `MorseStepEdit`, `MorseRequestFullSync`, `MorseRequestTelemetry`. Writes parameters/steps into `TripleBuffer`; reads latest telemetry from `AtomicTelemetryMailbox`. |
| `MorseController` / `MorseVstguiEditor` / `MorseVstguiView` / `MorseMiniUiInstance` | Host UI / Message Thread | Runs GeaStack UI (`morse_ui_bridge.cpp`), dispatches `UiEventQueue`, renders vectors via `VSTGUI::CDrawContext`. Shares **zero** `gea::Ref` objects or mutable globals with the DSP runtime. |

## 2. ODR & Symbol Visibility Audit (Dual GeaStack Modules in One Binary)

Because `MORSE.so` (VSTGUI variant) links **both** GeaStack-compiled DSP (`native/generated/`) and GeaStack-compiled UI (`experiments/geastack-ui/native/generated/`):

1. **Byte-Identical `gea_runtime.h` Verification**:
   - `diff -q native/generated/gea_runtime.h experiments/geastack-ui/native/generated/gea_runtime.h` exits **0** (100% byte-identical header emitted by `@geastack/compiler@1.0.101` with identical `-DGEA_RUNTIME_COMPACT_ALLOCATION=1`).
2. **Disjoint Internal Namespace Isolation**:
   - DSP entry lives in `native/adapter/morse_c_api.cpp` (compiled as separate static library `libmorse_geastack.a` + `libmorse_c_api.a`).
   - UI entry (`experiments/geastack-ui/native/morse_ui_bridge.cpp`) wraps generated `morse_ui_entry.cpp` inside an anonymous/internal namespace (`morse_exp_ui`) with its own isolated slot pool and UI-only mutex (never touched by the audio thread).
3. **Strict Linker Export Filtering (`plugin/vst3/morse_vst3_linux.map`)**:
   - `nm -D --defined-only MORSE.so` confirms **strictly 3 exported symbols** for both Generic and VSTGUI variants:
     - `GetPluginFactory`
     - `ModuleEntry`
     - `ModuleExit`
   - Zero GeaStack runtime symbols leak to the host DAW process, eliminating cross-plugin symbol collisions.

## 3. Multi-Instance Multi-Thread Stress Results (`M27GuiAndConcurrencyTests`, G21–G24)

Each scenario ran concurrent threads per instance: **Audio RT thread** (with `--wrap=malloc/calloc/realloc/free` active during `processBlock`), **UI thread** (continuous pointer drags/clicks, `renderFrame`, telemetry sync, and **100 UI open/close cycles**), and **State thread** (continuous binary `serializeState`/`deserializeState` + parameter updates):

| Test | Instances | Audio Bit-Exact vs Isolated Ref | RT Heap Allocs | UI Frames Rendered | State Ops | UI Open/Close Cycles | Result |
|---|---|---|---|---|---|---|---|
| G21 | **1** | `BIT_EXACT diff=0` | **0** | 165 | 200 | 100 | **PASS** |
| G22 | **2** | `BIT_EXACT diff=0` | **0** | 215 | 337 | 100 | **PASS** |
| G23 | **4** | `BIT_EXACT diff=0` | **0** | 100 | 204 | 100 | **PASS** |
| G24 | **8** | `BIT_EXACT diff=0` | **0** | 233 | 356 | 100 | **PASS** |

## 4. Sanitizer Audit (ASan+UBSan & TSan)

### Verified Locally (4 GB Container)
- **ASan + UBSan (`PluginCommonSanitizerTest`)**: **PASS** (0 errors, 0 leaks, 0 UB across parameters, HostSync, dense automation, binary/JSON state, concurrent bidirectional `TripleBuffer` + `AtomicTelemetryMailbox`).
- **TSan (`PluginCommonSanitizerTest`)**: **PASS** (0 data races).
- **ASan + UBSan (`AtomicTelemetryMailbox(effectiveBpm)` + `MorseUiMessages` + `morse_rasterizer`)**: **PASS** (0 errors, 0 UB).
- **TSan (`AtomicTelemetryMailbox(effectiveBpm)`, 50,000 concurrent audio/UI publishes)**: **PASS** (0 data races).

### Local Container Limitation (Explicitly Disclosed)
- Compiling the 56,000-line `gea_runtime.h` template instantiations inside `morse_geastack` with GCC `-fsanitize=address,undefined` or `-fsanitize=thread` exceeded the local container's 4 GB RAM (0 swap) limit.
- Therefore, full GeaStack-linked `morse_m27_gui_concurrency_tests --sanitizer` under ASan+UBSan and TSan is wired into the dedicated `linux-sanitizers` job in `.github/workflows/plugin.yml` (16 GB `ubuntu-latest` runner) and marked **UNVERIFIED locally** until run in CI.
