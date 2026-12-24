#ifndef MORSE_EXP_UI_BRIDGE_H
#define MORSE_EXP_UI_BRIDGE_H

#include <cstdint>
#include <string>

namespace morse_exp_ui {

static constexpr int32_t kBaseWidth = 1080;
static constexpr int32_t kBaseHeight = 620;
static constexpr int32_t kMaxCommands = 2048;
static constexpr int32_t kMaxTextArena = 16384;
static constexpr int32_t kMaxPolyPoints = 4096;
static constexpr int32_t kMaxUiEvents = 256;

// RenderCommand opcodes (match RenderCommandBuffer.ts)
enum RenderOpcode : int32_t {
  kCmdClear = 1,
  kCmdFillRect = 2,
  kCmdStrokeRect = 3,
  kCmdFillRoundedRect = 4,
  kCmdStrokeRoundedRect = 5,
  kCmdFillCircle = 6,
  kCmdStrokeCircle = 7,
  kCmdDrawArc = 8,
  kCmdDrawLine = 9,
  kCmdDrawText = 10,
  kCmdDrawProgressBar = 11,
  kCmdStrokePolyline = 12,
  kCmdFillPolygon = 13,
};

// Consumable UI Event types (match UiEvents.ts)
enum UiEventType : int32_t {
  kUiEventNone = 0,
  kUiEventBeginParamEdit = 1,
  kUiEventChangeParam = 2,
  kUiEventEndParamEdit = 3,
  kUiEventSetParamInstant = 4,
  kUiEventStepEdit = 5,
  kUiEventSelectBank = 6,
  kUiEventSelectPreset = 7,
  kUiEventMidiConfigChanged = 8,
  kUiEventMidiLearnCmd = 9,
  kUiEventPerfLockChanged = 10,
  kUiEventUiFlagsChanged = 11,
  kUiEventUserPresetAction = 12,
};

struct RenderCommand {
  int32_t opcode = 0;
  double x = 0.0;
  double y = 0.0;
  double w = 0.0;
  double h = 0.0;
  double p0 = 0.0;
  double p1 = 0.0;
  uint32_t color = 0;
  uint32_t color2 = 0;
  int32_t textOffset = 0;
  int32_t textLength = 0;
};

struct CommandSnapshot {
  int32_t count = 0;
  int32_t textArenaUsed = 0;
  int32_t polyUsed = 0;
  int32_t overflowCount = 0;
  RenderCommand commands[kMaxCommands]{};
  char textArena[kMaxTextArena]{};
  double polyX[kMaxPolyPoints]{};
  double polyY[kMaxPolyPoints]{};
};

struct UiEvent {
  int32_t type = kUiEventNone;
  int32_t idA = 0;
  int32_t idB = 0;
  int32_t idC = 0;
  double valA = 0.0;
  double valB = 0.0;
};

struct DirtyRect {
  bool dirty = false;
  bool full = false;
  double x = 0.0;
  double y = 0.0;
  double w = 0.0;
  double h = 0.0;
};

/**
 * Multi-instance C++ wrapper around GeaStack-compiled canonical TS MORSE UI.
 *
 * Threading invariant:
 *   All calls into `MorseMiniUiInstance` run strictly on the host UI/message
 *   thread (serialized internally across slots via a UI-only mutex that is
 *   NEVER touched by the audio thread!). Audio DSP (`MorsePluginEngine`) and
 *   UI (`MorseMiniUiInstance`) share ZERO GeaStack `gea::Ref` objects.
 */
class MorseMiniUiInstance {
public:
  MorseMiniUiInstance();
  ~MorseMiniUiInstance();

  MorseMiniUiInstance(const MorseMiniUiInstance&) = delete;
  MorseMiniUiInstance& operator=(const MorseMiniUiInstance&) = delete;

  bool isValid() const noexcept { return slot_ >= 0; }

  // Deterministic UI wall-clock time in milliseconds (used by Tap Tempo)
  void setTimeMs(double timeMs);

  // User pointer / wheel / keyboard gestures -> mutate local state & enqueue consumable UiEvents
  void pointerDown(double x, double y, int32_t modifiers = 0);
  void pointerMove(double x, double y, int32_t modifiers = 0);
  void pointerUp();
  void cancelInteraction();
  void pointerLeave();
  void pointerEnter(double x, double y);
  void captureLost();
  bool keyDown(int32_t keyCode, int32_t charCode);
  void wheel(double x, double y, double deltaY);

  // Silent Host -> GUI synchronization (NEVER emits outgoing UI events!)
  void setHostParameter(int32_t vst3ParamId, double normalizedValue);
  void setKnob(int32_t knobIdx, double normalizedValue);
  void syncStep(
      int32_t bank,
      int32_t channel,
      int32_t stepIdx,
      uint8_t enabled,
      uint8_t tieToNext,
      uint8_t ratchet,
      double level,
      double gateOverride);
  void setPlayhead(int32_t step);
  void updateTelemetry(
      int32_t stepIndex,
      double stepPhase,
      double cycleProgress,
      int32_t playingBank,
      int32_t pendingBank,
      bool hostSyncActive,
      bool isPlaying,
      double effectiveBpm,
      double envL,
      double envR);

  // Dirty-region queries & rendering
  bool isDirty() const;
  DirtyRect dirtyRect() const;
  int32_t renderFrame(CommandSnapshot& outSnapshot);

  // Drain & clear consumable outgoing UI events (returns number written to `outEvents`)
  int32_t drainEvents(UiEvent* outEvents, int32_t maxEvents);

  // Inspection getters (for tests & bindings)
  double getKnob(int32_t knobIdx) const;
  int32_t getBank() const;
  int32_t getChain() const;
  int32_t getDivision() const;
  int32_t getLength() const;
  int32_t getBypass() const;
  int32_t getPreset() const;
  int32_t getPresetModified() const;
  int32_t getOverlay() const;
  int32_t getUndoDepth() const;
  int32_t getRedoDepth() const;
  int32_t getEnvComputeCount() const;
  double getEnvCurveL(int32_t idx) const;
  int32_t getActiveDragKnob() const;
  int32_t getFollowPlayback() const;
  int32_t getSelStart() const;
  int32_t getSelEnd() const;
  int32_t getStepMode(int32_t stepIdx) const;
  int32_t getStepTie(int32_t stepIdx) const;
  int32_t getStepStaccato(int32_t stepIdx) const;
  int32_t getStepEnabled(int32_t stepIdx) const;
  int32_t getStepRatchet(int32_t stepIdx) const;
  double getStepLevel(int32_t stepIdx) const;
  double getStepGateOverride(int32_t stepIdx) const;

  // Canonical M3 layout coordinate helpers (zero magic numbers in C++ tests)
  double layoutKnobCx(int32_t knobIdx) const;
  double layoutKnobCy(int32_t knobIdx) const;
  double layoutStepX(int32_t visIdx) const;
  double layoutTieGapW(int32_t visIdx) const;

  // M3.2 MIDI, Performance Mode & Performance Lock sync/query helpers
  void syncPerfLockAndFlags(uint32_t lockMask, uint32_t uiFlags);
  void syncMidiHeader(bool enabled, bool pgmEnabled, int32_t channelFilter, int32_t profileId);
  void syncMidiSlot(
      int32_t idx, bool enabled, int32_t ch, int32_t cc, int32_t kind, int32_t targetId,
      int32_t mode, int32_t curve, bool invert, bool pickup, double minNorm, double maxNorm);
  void syncMidiLearn(
      int32_t status, int32_t targetKind, int32_t targetId, int32_t mode,
      int32_t ch, int32_t cc, bool hostLiveSeen);
  void pushMidiMonitor(
      int32_t source, int32_t channel, int32_t cc, int32_t val,
      int32_t targetKind, int32_t targetId, double norm, bool pickupWait);

  int32_t getPerformanceMode() const;
  uint32_t getPerfLockMask() const;
  uint32_t getUiFlags() const;
  bool getMidiEnabled() const;
  bool getMidiPgmEnabled() const;
  int32_t getMidiChannelFilter() const;
  int32_t getMidiProfileId() const;
  int32_t getMidiSlotPacked(int32_t idx) const;
  int32_t getMidiSlotTargetId(int32_t idx) const;
  double getMidiSlotMin(int32_t idx) const;
  double getMidiSlotMax(int32_t idx) const;

  // M3.2.1 Native User Presets host sync & name readback (numeric-only FFI)
  void syncUserPresetsClear();
  void syncUserPresetSlot(
      int32_t idx,
      const std::string& name,
      bool favorite,
      int32_t steps,
      double bpm,
      int32_t divisionIndex,
      int32_t baseFactory);
  int32_t getUserPresetCount() const;
  std::string getUserPresetName(int32_t idx) const;

private:
  int32_t slot_ = -1;
};

} // namespace morse_exp_ui

#endif /* MORSE_EXP_UI_BRIDGE_H */
