# M2.7 Canonical Parameter Bindings & Bidirectional Host/GUI Protocol

## 1. Canonical Parameter Table Alignment (`MorseParameterIds.h` <-> `MorseMiniState.ts`)

Every parameter ID (`100..118`), range, and discrete label in the GeaStack TS UI matches `plugin/common/MorseParameterIds.h` and `plugin/common/MorseParameterDefinitions.h` identically:

| VST3 ID | Constant | Domain (Plain) | UI Control / Behavior |
|---|---|---|---|
| `100` | `kParamBypass` | `0..1` (bool) | Header `ACTIVE` / `BYPASS` toggle |
| `101` | `kParamSync` | `0..1` (bool) | Timing `SYNC ON` / `SYNC OFF` toggle |
| `102` | `kParamBpm` | `30..300 BPM` | Timing BPM vertical drag & mouse wheel (edits `internalBpm`; when Host Sync is locked, readout shows DSP `effectiveBpm` without overwriting `internalBpm`) |
| `103` | `kParamDivision` | `0..13` (14 stepped) | All 14 canonical divisions: `1/1, 1/2, 1/4, 1/8, 1/16, 1/32, 1/64, 1/4T, 1/8T, 1/16T, 1/32T, 1/4D, 1/8D, 1/16D` |
| `104` | `kParamSteps` | `1..32` (stepped) | Timing `-` / `+` length buttons; lengths `17..32` unlock sequencer page `17-32` |
| `105` | `kParamGate` | `0.01..1.00` (linear) | Rotary Knob 2 (`GATE`, `1..100%`) |
| `106` | `kParamAttack` | `0.1..150 ms` (log) | Preserved in state/host automation |
| `107` | `kParamRelease` | `0.1..250 ms` (log) | Preserved in state/host automation |
| `108` | `kParamDepth` | `0..1` (linear) | Rotary Knob 1 (`DEPTH`, `0..100%`) |
| `109` | `kParamShape` | `0..3` (stepped) | Sequencer Shape selector (`LINEAR`, `SMOOTH`, `EXP`, `OPTICAL`) |
| `110` | `kParamSwing` | `0.50..0.75` (linear) | Rotary Knob 4 (`SWING`, exact canonical mapping below) |
| `111` | `kParamMix` | `0..1` (linear) | Rotary Knob 3 (`MIX`, `0..100%`) |
| `112` | `kParamOutput` | `-24..+12 dB` (linear) | Preserved in state/host automation |
| `113` | `kParamStereoMode` | `0..3` (stepped) | Sequencer Stereo selector (`LINKED`, `OFFSET`, `INVERSE`, `INDEP L/R`); `INDEP L/R` enables L/R channel tabs |
| `114` | `kParamStereoOffset` | `0..31` (stepped) | Preserved in state/host automation |
| `115` | `kParamPattern` | `0..1` (`A`/`B`) | Header `BANK A` / `BANK B` buttons — **strictly independent of `kParamChain`** |
| `116` | `kParamChain` | `0..5` (stepped) | Header `CHAIN` selector (`A`, `B`, `AB`, `AABB`, `AAAB`, `ABBA`) |
| `117` | `kParamQuantize` | `0..1` (bool) | Header `Q ON` / `Q OFF` toggle |
| `118` | `kParamFactoryPreset` | `0..15` (program change) | Header `<` / `>` preset stepper + full preset name display |

## 2. Critical Bug Fixes Verified in M2.7

1. **`kParamPattern` vs `kParamChain` Independence (G08 / G09)**:
   - Clicking `BANK A` or `BANK B` emits `kUiEventSelectBank` -> `kParamPattern` (`115`), **never** mutating `kParamChain` (`116`).
   - Verified in both `M27GuiAndConcurrencyTests` (G08a/b/c, G09) and real X11 `VstguiHostWindowTest` (setting `Chain = AABB`, clicking `BANK B` leaves `Chain = AABB` intact while activating Bank B).
2. **Canonical Swing Domain (`0.50..0.75` <-> `0..100%`, G07)**:
   - Exact bidirectional checkpoints verified to `< 1e-5` tolerance:
     - `0%` <-> `norm=0.00` <-> `plain=0.5000`
     - `25%` <-> `norm=0.25` <-> `plain=0.5625`
     - `50%` <-> `norm=0.50` <-> `plain=0.6250`
     - `75%` <-> `norm=0.75` <-> `plain=0.6875`
     - `100%` <-> `norm=1.00` <-> `plain=0.7500`
3. **Consumable `UiEventQueue` & Zero Feedback Loops (G02–G06, G17)**:
   - Pure pointer hover updates only local hover highlight and emits **0** host edits (G03).
   - Host -> GUI sync (`setHostParameter`, `syncStep`, `updateTelemetry`) NEVER pushes events into `UiEventQueue` (G02).
   - Continuous knob/BPM drags emit strict `Begin -> Change* -> End` sequences; `cancelInteraction()` guarantees a matching `End` on focus loss or editor close (G04, G06).
   - Mouse wheel on knobs/BPM emits atomic `Begin -> Change -> End` (G17).
   - Draining events clears the queue so hover never re-emits a previous gesture (G05).
4. **Full 1..32 Step / Tie / Staccato / Independent L-R Sync (G11–G13, G20)**:
   - Step edits (including Page 2 steps `17..32`), tie connectors, staccato sub-buttons, and Independent L/R channel edits emit `kUiEventStepEdit`.
   - `MorseUiEventDispatcher` sends `MorseStepEdit` via non-RT VST3 `IMessage` to `MorseProcessor`, which commits directly to `MorsePluginEngine::setStepFromUi()` (lock-free `TripleBuffer` to audio thread) and persists in `getState()`.

## 3. Non-RT Processor <-> Controller `IMessage` Protocol (`MorseUiMessages.h`)

All 5 messages run strictly on the host UI/message thread (zero `IMessage` calls on the audio thread):

- `MorseStepEdit` (Controller -> Processor, 24-byte POD): single step mutation (`bank`, `channel`, `stepIdx`, `enabled`, `tieToNext`, `ratchet`, `level`, `gateOverride`).
- `MorseRequestFullSync` (Controller -> Processor): sent when editor opens or state restores.
- `MorseFullPatternSync` (Processor -> Controller): serialized binary `MorsePluginStateData` snapshot syncing all 4×32 steps + 19 parameters.
- `MorseRequestTelemetry` (Controller -> Processor): polled at ~30 FPS ONLY while an editor is open.
- `MorseTelemetrySnapshot` (Processor -> Controller, 56-byte POD): read from wait-free `AtomicTelemetryMailbox` containing `stepIndex`, `stepPhase`, `cycleProgress`, `playingBank`, `pendingBank`, `hostPlaying`, `hostSyncActive`, `effectiveBpm`, `envL`, `envR`.
