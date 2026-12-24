/**
 * Native C++20 Bridge to GeaStack-compiled Canonical MORSE UI (M3.0)
 *
 * Isolates GeaStack UI top-level symbols (`morse_ui_gea_top_level`,
 * `morse_ui_gea_drainMicrotasks`) so BOTH GeaStack DSP (`libmorse_geastack.a`)
 * and GeaStack UI (`morse_ui_bridge.cpp`) coexist inside a single `MORSE.so`
 * / `MORSE.vst3` binary with ZERO ODR violations and ZERO symbol collisions.
 *
 * Thread safety:
 *   All calls into the GeaStack UI slot table are serialized by a UI-only
 *   `std::mutex` (NEVER touched by any audio thread). Because `MorseInstance`
 *   (DSP) and `MorseUiSlot` (UI) share ZERO `gea::Ref` objects and
 *   `GEA_RUNTIME_COMPACT_ALLOCATION=1` bypasses any global `CellPool`, audio
 *   DSP threads and UI threads run completely concurrently and data-race free!
 */

#include "morse_ui_bridge.h"

#include <algorithm>
#include <cstring>
#include <mutex>

// Isolate generated top-level entrypoints from DSP translation units
#define __gea_top_level morse_ui_gea_top_level
#define drainMicrotasks morse_ui_gea_drainMicrotasks
#if defined(_WIN32)
// LLVM COFF emits duplicate definitions for these weak GeaStack 1.0.101
// entrypoints when DSP and UI share one module. Keep both implementations.
#define gea_cpp_clear_microtasks morse_ui_gea_cpp_clear_microtasks
#define gea_cycle_collection_defer_begin morse_ui_gea_cycle_collection_defer_begin
#define gea_cycle_collection_defer_end morse_ui_gea_cycle_collection_defer_end
#endif
#include "generated/morse_ui_entry.cpp"
#if defined(_WIN32)
#undef gea_cycle_collection_defer_end
#undef gea_cycle_collection_defer_begin
#undef gea_cpp_clear_microtasks
#endif
#undef drainMicrotasks
#undef __gea_top_level

#include "morse_ui_generated_binding.hpp"

namespace morse_exp_ui {
namespace {

// UI-thread-only mutex (NEVER acquired on audio thread!)
std::mutex g_uiRuntimeMutex;
bool g_uiInitialized = false;

void ensureUiInitializedLocked() {
  if (!g_uiInitialized) {
    morse_ui_gea_top_level();
    g_uiInitialized = true;
  }
}

inline MorseUiExportsStruct* exportsLocked() {
  ensureUiInitializedLocked();
  return morseUiExportsGlobal().get();
}

} // namespace

MorseMiniUiInstance::MorseMiniUiInstance() {
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  if (ex) {
    slot_ = static_cast<int32_t>(ex->morse_ui_create());
  }
}

MorseMiniUiInstance::~MorseMiniUiInstance() {
  if (slot_ >= 0) {
    std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
    auto* ex = exportsLocked();
    if (ex) {
      ex->morse_ui_destroy(static_cast<double>(slot_));
    }
    slot_ = -1;
  }
}

void MorseMiniUiInstance::setTimeMs(double timeMs) {
  if (slot_ < 0) return;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  if (ex) ex->morse_ui_set_time_ms(static_cast<double>(slot_), timeMs);
}

void MorseMiniUiInstance::pointerDown(double x, double y, int32_t modifiers) {
  if (slot_ < 0) return;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  if (ex) ex->morse_ui_pointer_down(static_cast<double>(slot_), x, y, static_cast<double>(modifiers));
}

void MorseMiniUiInstance::pointerMove(double x, double y, int32_t modifiers) {
  if (slot_ < 0) return;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  if (ex) ex->morse_ui_pointer_move(static_cast<double>(slot_), x, y, static_cast<double>(modifiers));
}

void MorseMiniUiInstance::pointerUp() {
  if (slot_ < 0) return;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  if (ex) ex->morse_ui_pointer_up(static_cast<double>(slot_));
}

void MorseMiniUiInstance::cancelInteraction() {
  if (slot_ < 0) return;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  if (ex) ex->morse_ui_pointer_cancel(static_cast<double>(slot_));
}

void MorseMiniUiInstance::pointerLeave() {
  if (slot_ < 0) return;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  if (ex) ex->morse_ui_pointer_leave(static_cast<double>(slot_));
}

void MorseMiniUiInstance::pointerEnter(double x, double y) {
  if (slot_ < 0) return;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  if (ex) ex->morse_ui_pointer_enter(static_cast<double>(slot_), x, y);
}

void MorseMiniUiInstance::captureLost() {
  if (slot_ < 0) return;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  if (ex) ex->morse_ui_capture_lost(static_cast<double>(slot_));
}

bool MorseMiniUiInstance::keyDown(int32_t keyCode, int32_t charCode) {
  if (slot_ < 0) return false;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  if (!ex) return false;
  return ex->morse_ui_key_down(
      static_cast<double>(slot_),
      static_cast<double>(keyCode),
      static_cast<double>(charCode)) != 0.0;
}

void MorseMiniUiInstance::wheel(double x, double y, double deltaY) {
  if (slot_ < 0) return;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  if (ex) ex->morse_ui_wheel(static_cast<double>(slot_), x, y, deltaY);
}

void MorseMiniUiInstance::setHostParameter(int32_t vst3ParamId, double normalizedValue) {
  if (slot_ < 0) return;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  if (ex) ex->morse_ui_set_host_param(static_cast<double>(slot_), static_cast<double>(vst3ParamId), normalizedValue);
}

void MorseMiniUiInstance::setKnob(int32_t knobIdx, double normalizedValue) {
  if (slot_ < 0) return;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  if (ex) ex->morse_ui_set_knob(static_cast<double>(slot_), static_cast<double>(knobIdx), normalizedValue);
}

void MorseMiniUiInstance::syncStep(
    int32_t bank,
    int32_t channel,
    int32_t stepIdx,
    uint8_t enabled,
    uint8_t tieToNext,
    uint8_t ratchet,
    double level,
    double gateOverride) {
  if (slot_ < 0) return;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  if (ex) {
    ex->morse_ui_sync_step(
        static_cast<double>(slot_),
        static_cast<double>(bank),
        static_cast<double>(channel),
        static_cast<double>(stepIdx),
        static_cast<double>(enabled),
        static_cast<double>(tieToNext),
        static_cast<double>(ratchet),
        level,
        gateOverride);
  }
}

void MorseMiniUiInstance::setPlayhead(int32_t step) {
  if (slot_ < 0) return;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  if (ex) ex->morse_ui_set_playhead(static_cast<double>(slot_), static_cast<double>(step));
}

void MorseMiniUiInstance::updateTelemetry(
    int32_t stepIndex,
    double stepPhase,
    double cycleProgress,
    int32_t playingBank,
    int32_t pendingBank,
    bool hostSyncActive,
    bool isPlaying,
    double effectiveBpm,
    double envL,
    double envR) {
  if (slot_ < 0) return;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  if (ex) {
    ex->morse_ui_update_telemetry(
        static_cast<double>(slot_),
        static_cast<double>(stepIndex),
        stepPhase,
        cycleProgress,
        static_cast<double>(playingBank),
        static_cast<double>(pendingBank),
        hostSyncActive ? 1.0 : 0.0,
        isPlaying ? 1.0 : 0.0,
        effectiveBpm,
        envL,
        envR);
  }
}

bool MorseMiniUiInstance::isDirty() const {
  if (slot_ < 0) return false;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex && (ex->morse_ui_is_dirty(static_cast<double>(slot_)) != 0.0);
}

DirtyRect MorseMiniUiInstance::dirtyRect() const {
  DirtyRect dr{};
  if (slot_ < 0) return dr;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  if (!ex) return dr;
  const double s = static_cast<double>(slot_);
  dr.dirty = (ex->morse_ui_is_dirty(s) != 0.0);
  dr.full = (ex->morse_ui_dirty_is_full(s) != 0.0);
  dr.x = ex->morse_ui_dirty_x(s);
  dr.y = ex->morse_ui_dirty_y(s);
  dr.w = ex->morse_ui_dirty_w(s);
  dr.h = ex->morse_ui_dirty_h(s);
  return dr;
}

int32_t MorseMiniUiInstance::renderFrame(CommandSnapshot& outSnapshot) {
  outSnapshot.count = 0;
  outSnapshot.textArenaUsed = 0;
  outSnapshot.polyUsed = 0;
  outSnapshot.overflowCount = 0;
  if (slot_ < 0) return 0;

  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  if (!ex) return 0;

  const double s = static_cast<double>(slot_);
  const int32_t count = std::min(
      static_cast<int32_t>(ex->morse_ui_render(s)),
      kMaxCommands);
  outSnapshot.count = count;
  outSnapshot.overflowCount = static_cast<int32_t>(ex->morse_ui_cmd_overflow(s));

  for (int32_t i = 0; i < count; ++i) {
    const double di = static_cast<double>(i);
    RenderCommand& c = outSnapshot.commands[i];
    c.opcode = static_cast<int32_t>(ex->morse_ui_cmd_opcode(s, di));
    c.x = ex->morse_ui_cmd_x(s, di);
    c.y = ex->morse_ui_cmd_y(s, di);
    c.w = ex->morse_ui_cmd_w(s, di);
    c.h = ex->morse_ui_cmd_h(s, di);
    c.p0 = ex->morse_ui_cmd_p0(s, di);
    c.p1 = ex->morse_ui_cmd_p1(s, di);
    c.color = static_cast<uint32_t>(ex->morse_ui_cmd_color(s, di));
    c.color2 = static_cast<uint32_t>(ex->morse_ui_cmd_color2(s, di));
    c.textOffset = static_cast<int32_t>(ex->morse_ui_cmd_text_offset(s, di));
    c.textLength = static_cast<int32_t>(ex->morse_ui_cmd_text_length(s, di));
  }

  const int32_t used = std::min(
      static_cast<int32_t>(ex->morse_ui_text_arena_used(s)),
      kMaxTextArena - 1);
  outSnapshot.textArenaUsed = used;
  for (int32_t i = 0; i < used; ++i) {
    outSnapshot.textArena[i] =
        static_cast<char>(static_cast<uint8_t>(ex->morse_ui_text_arena_char(s, static_cast<double>(i))));
  }
  outSnapshot.textArena[used] = '\0';

  const int32_t polyUsed = std::min(
      static_cast<int32_t>(ex->morse_ui_poly_used(s)),
      kMaxPolyPoints);
  outSnapshot.polyUsed = polyUsed;
  for (int32_t i = 0; i < polyUsed; ++i) {
    const double di = static_cast<double>(i);
    outSnapshot.polyX[i] = ex->morse_ui_poly_x(s, di);
    outSnapshot.polyY[i] = ex->morse_ui_poly_y(s, di);
  }

  return count;
}

int32_t MorseMiniUiInstance::drainEvents(UiEvent* outEvents, int32_t maxEvents) {
  if (slot_ < 0 || !outEvents || maxEvents <= 0) return 0;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  if (!ex) return 0;

  const double s = static_cast<double>(slot_);
  const int32_t total = static_cast<int32_t>(ex->morse_ui_event_count(s));
  const int32_t n = std::min(total, maxEvents);
  for (int32_t i = 0; i < n; ++i) {
    const double di = static_cast<double>(i);
    outEvents[i].type = static_cast<int32_t>(ex->morse_ui_event_type(s, di));
    outEvents[i].idA = static_cast<int32_t>(ex->morse_ui_event_id_a(s, di));
    outEvents[i].idB = static_cast<int32_t>(ex->morse_ui_event_id_b(s, di));
    outEvents[i].idC = static_cast<int32_t>(ex->morse_ui_event_id_c(s, di));
    outEvents[i].valA = ex->morse_ui_event_val_a(s, di);
    outEvents[i].valB = ex->morse_ui_event_val_b(s, di);
  }
  ex->morse_ui_events_clear(s);
  return n;
}

double MorseMiniUiInstance::getKnob(int32_t knobIdx) const {
  if (slot_ < 0) return 0.0;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? ex->morse_ui_get_knob(static_cast<double>(slot_), static_cast<double>(knobIdx)) : 0.0;
}

int32_t MorseMiniUiInstance::getBank() const {
  if (slot_ < 0) return 0;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? static_cast<int32_t>(ex->morse_ui_get_bank(static_cast<double>(slot_))) : 0;
}

int32_t MorseMiniUiInstance::getChain() const {
  if (slot_ < 0) return 0;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? static_cast<int32_t>(ex->morse_ui_get_chain(static_cast<double>(slot_))) : 0;
}

int32_t MorseMiniUiInstance::getDivision() const {
  if (slot_ < 0) return 10;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? static_cast<int32_t>(ex->morse_ui_get_division(static_cast<double>(slot_))) : 10;
}

int32_t MorseMiniUiInstance::getLength() const {
  if (slot_ < 0) return 16;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? static_cast<int32_t>(ex->morse_ui_get_length(static_cast<double>(slot_))) : 16;
}

int32_t MorseMiniUiInstance::getBypass() const {
  if (slot_ < 0) return 0;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? static_cast<int32_t>(ex->morse_ui_get_bypass(static_cast<double>(slot_))) : 0;
}

int32_t MorseMiniUiInstance::getPreset() const {
  if (slot_ < 0) return 2;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? static_cast<int32_t>(ex->morse_ui_get_preset(static_cast<double>(slot_))) : 2;
}

int32_t MorseMiniUiInstance::getPresetModified() const {
  if (slot_ < 0) return 0;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? static_cast<int32_t>(ex->morse_ui_get_preset_modified(static_cast<double>(slot_))) : 0;
}

int32_t MorseMiniUiInstance::getOverlay() const {
  if (slot_ < 0) return 0;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? static_cast<int32_t>(ex->morse_ui_get_overlay(static_cast<double>(slot_))) : 0;
}

int32_t MorseMiniUiInstance::getUndoDepth() const {
  if (slot_ < 0) return 0;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? static_cast<int32_t>(ex->morse_ui_get_undo_depth(static_cast<double>(slot_))) : 0;
}

int32_t MorseMiniUiInstance::getRedoDepth() const {
  if (slot_ < 0) return 0;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? static_cast<int32_t>(ex->morse_ui_get_redo_depth(static_cast<double>(slot_))) : 0;
}

int32_t MorseMiniUiInstance::getEnvComputeCount() const {
  if (slot_ < 0) return 0;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? static_cast<int32_t>(ex->morse_ui_get_env_compute_count(static_cast<double>(slot_))) : 0;
}

double MorseMiniUiInstance::getEnvCurveL(int32_t idx) const {
  if (slot_ < 0) return 0.0;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? ex->morse_ui_get_env_curve_l(static_cast<double>(slot_), static_cast<double>(idx)) : 0.0;
}

int32_t MorseMiniUiInstance::getActiveDragKnob() const {
  if (slot_ < 0) return -1;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? static_cast<int32_t>(ex->morse_ui_get_active_drag_knob(static_cast<double>(slot_))) : -1;
}

int32_t MorseMiniUiInstance::getFollowPlayback() const {
  if (slot_ < 0) return 0;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? static_cast<int32_t>(ex->morse_ui_get_follow_playback(static_cast<double>(slot_))) : 0;
}

int32_t MorseMiniUiInstance::getSelStart() const {
  if (slot_ < 0) return -1;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? static_cast<int32_t>(ex->morse_ui_get_sel_start(static_cast<double>(slot_))) : -1;
}

int32_t MorseMiniUiInstance::getSelEnd() const {
  if (slot_ < 0) return -1;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? static_cast<int32_t>(ex->morse_ui_get_sel_end(static_cast<double>(slot_))) : -1;
}

int32_t MorseMiniUiInstance::getStepMode(int32_t stepIdx) const {
  if (slot_ < 0) return 0;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? static_cast<int32_t>(ex->morse_ui_get_step_mode(static_cast<double>(slot_), static_cast<double>(stepIdx))) : 0;
}

int32_t MorseMiniUiInstance::getStepTie(int32_t stepIdx) const {
  if (slot_ < 0) return 0;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? static_cast<int32_t>(ex->morse_ui_get_step_tie(static_cast<double>(slot_), static_cast<double>(stepIdx))) : 0;
}

int32_t MorseMiniUiInstance::getStepStaccato(int32_t stepIdx) const {
  if (slot_ < 0) return 0;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? static_cast<int32_t>(ex->morse_ui_get_step_staccato(static_cast<double>(slot_), static_cast<double>(stepIdx))) : 0;
}

int32_t MorseMiniUiInstance::getStepEnabled(int32_t stepIdx) const {
  if (slot_ < 0) return 0;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? static_cast<int32_t>(ex->morse_ui_get_step_enabled(static_cast<double>(slot_), static_cast<double>(stepIdx))) : 0;
}

int32_t MorseMiniUiInstance::getStepRatchet(int32_t stepIdx) const {
  if (slot_ < 0) return 1;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? static_cast<int32_t>(ex->morse_ui_get_step_ratchet(static_cast<double>(slot_), static_cast<double>(stepIdx))) : 1;
}

double MorseMiniUiInstance::getStepLevel(int32_t stepIdx) const {
  if (slot_ < 0) return 1.0;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? ex->morse_ui_get_step_level(static_cast<double>(slot_), static_cast<double>(stepIdx)) : 1.0;
}

double MorseMiniUiInstance::getStepGateOverride(int32_t stepIdx) const {
  if (slot_ < 0) return -1.0;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? ex->morse_ui_get_step_gate_override(static_cast<double>(slot_), static_cast<double>(stepIdx)) : -1.0;
}

double MorseMiniUiInstance::layoutKnobCx(int32_t knobIdx) const {
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? ex->morse_ui_layout_knob_cx(static_cast<double>(knobIdx)) : 0.0;
}

double MorseMiniUiInstance::layoutKnobCy(int32_t knobIdx) const {
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? ex->morse_ui_layout_knob_cy(static_cast<double>(knobIdx)) : 0.0;
}

double MorseMiniUiInstance::layoutStepX(int32_t visIdx) const {
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? ex->morse_ui_layout_step_x(static_cast<double>(visIdx)) : 0.0;
}

double MorseMiniUiInstance::layoutTieGapW(int32_t visIdx) const {
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? ex->morse_ui_layout_tie_gap_w(static_cast<double>(visIdx)) : 0.0;
}

void MorseMiniUiInstance::syncPerfLockAndFlags(uint32_t lockMask, uint32_t uiFlags) {
  if (slot_ < 0) return;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  if (ex) {
    ex->morse_ui_sync_perf_lock(
        static_cast<double>(slot_),
        static_cast<double>(lockMask),
        static_cast<double>(uiFlags));
  }
}

void MorseMiniUiInstance::syncMidiHeader(bool enabled, bool pgmEnabled, int32_t channelFilter, int32_t profileId) {
  if (slot_ < 0) return;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  if (ex) {
    ex->morse_ui_sync_midi_header(
        static_cast<double>(slot_),
        enabled ? 1.0 : 0.0,
        pgmEnabled ? 1.0 : 0.0,
        static_cast<double>(channelFilter),
        static_cast<double>(profileId));
  }
}

void MorseMiniUiInstance::syncMidiSlot(
    int32_t idx, bool enabled, int32_t ch, int32_t cc, int32_t kind, int32_t targetId,
    int32_t mode, int32_t curve, bool invert, bool pickup, double minNorm, double maxNorm) {
  if (slot_ < 0) return;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  if (ex) {
    ex->morse_ui_sync_midi_slot(
        static_cast<double>(slot_),
        static_cast<double>(idx),
        enabled ? 1.0 : 0.0,
        static_cast<double>(ch),
        static_cast<double>(cc),
        static_cast<double>(kind),
        static_cast<double>(targetId),
        static_cast<double>(mode),
        static_cast<double>(curve),
        invert ? 1.0 : 0.0,
        pickup ? 1.0 : 0.0,
        minNorm,
        maxNorm);
  }
}

void MorseMiniUiInstance::syncMidiLearn(
    int32_t status, int32_t targetKind, int32_t targetId, int32_t mode,
    int32_t ch, int32_t cc, bool hostLiveSeen) {
  if (slot_ < 0) return;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  if (ex) {
    ex->morse_ui_sync_midi_learn(
        static_cast<double>(slot_),
        static_cast<double>(status),
        static_cast<double>(targetKind),
        static_cast<double>(targetId),
        static_cast<double>(mode),
        static_cast<double>(ch),
        static_cast<double>(cc),
        hostLiveSeen ? 1.0 : 0.0);
  }
}

void MorseMiniUiInstance::pushMidiMonitor(
    int32_t source, int32_t channel, int32_t cc, int32_t val,
    int32_t targetKind, int32_t targetId, double norm, bool pickupWait) {
  if (slot_ < 0) return;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  if (ex) {
    ex->morse_ui_push_midi_monitor(
        static_cast<double>(slot_),
        static_cast<double>(source),
        static_cast<double>(channel),
        static_cast<double>(cc),
        static_cast<double>(val),
        static_cast<double>(targetKind),
        static_cast<double>(targetId),
        norm,
        pickupWait ? 1.0 : 0.0);
  }
}

int32_t MorseMiniUiInstance::getPerformanceMode() const {
  if (slot_ < 0) return 0;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? static_cast<int32_t>(ex->morse_ui_get_perf_mode(static_cast<double>(slot_))) : 0;
}

uint32_t MorseMiniUiInstance::getPerfLockMask() const {
  if (slot_ < 0) return 0;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? static_cast<uint32_t>(ex->morse_ui_get_perf_lock_mask(static_cast<double>(slot_))) : 0u;
}

uint32_t MorseMiniUiInstance::getUiFlags() const {
  if (slot_ < 0) return 0;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? static_cast<uint32_t>(ex->morse_ui_get_ui_flags(static_cast<double>(slot_))) : 0u;
}

bool MorseMiniUiInstance::getMidiEnabled() const {
  if (slot_ < 0) return true;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? (ex->morse_ui_get_midi_enabled(static_cast<double>(slot_)) != 0.0) : true;
}

bool MorseMiniUiInstance::getMidiPgmEnabled() const {
  if (slot_ < 0) return true;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? (ex->morse_ui_get_midi_pgm_enabled(static_cast<double>(slot_)) != 0.0) : true;
}

int32_t MorseMiniUiInstance::getMidiChannelFilter() const {
  if (slot_ < 0) return 0;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? static_cast<int32_t>(ex->morse_ui_get_midi_ch_filter(static_cast<double>(slot_))) : 0;
}

int32_t MorseMiniUiInstance::getMidiProfileId() const {
  if (slot_ < 0) return 1;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? static_cast<int32_t>(ex->morse_ui_get_midi_profile_id(static_cast<double>(slot_))) : 1;
}

int32_t MorseMiniUiInstance::getMidiSlotPacked(int32_t idx) const {
  if (slot_ < 0) return 0;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? static_cast<int32_t>(ex->morse_ui_get_midi_slot_packed(static_cast<double>(slot_), static_cast<double>(idx))) : 0;
}

int32_t MorseMiniUiInstance::getMidiSlotTargetId(int32_t idx) const {
  if (slot_ < 0) return 0;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? static_cast<int32_t>(ex->morse_ui_get_midi_slot_target_id(static_cast<double>(slot_), static_cast<double>(idx))) : 0;
}

double MorseMiniUiInstance::getMidiSlotMin(int32_t idx) const {
  if (slot_ < 0) return 0.0;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? ex->morse_ui_get_midi_slot_min(static_cast<double>(slot_), static_cast<double>(idx)) : 0.0;
}

double MorseMiniUiInstance::getMidiSlotMax(int32_t idx) const {
  if (slot_ < 0) return 1.0;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? ex->morse_ui_get_midi_slot_max(static_cast<double>(slot_), static_cast<double>(idx)) : 1.0;
}

void MorseMiniUiInstance::syncUserPresetsClear() {
  if (slot_ < 0) return;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  if (ex) {
    ex->morse_ui_clear_user_presets(static_cast<double>(slot_));
  }
}

void MorseMiniUiInstance::syncUserPresetSlot(
    int32_t idx,
    const std::string& name,
    bool favorite,
    int32_t steps,
    double bpm,
    int32_t divisionIndex,
    int32_t baseFactory) {
  if (slot_ < 0) return;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  if (!ex) return;
  const double s = static_cast<double>(slot_);
  ex->morse_ui_begin_user_preset_name(s);
  const size_t maxLen = std::min<size_t>(name.size(), 40);
  for (size_t i = 0; i < maxLen; ++i) {
    const unsigned char ch = static_cast<unsigned char>(name[i]);
    if (ch >= 32 && ch <= 126) {
      ex->morse_ui_push_user_preset_name_char(s, static_cast<double>(ch));
    }
  }
  ex->morse_ui_commit_user_preset_slot(
      s,
      static_cast<double>(idx),
      favorite ? 1.0 : 0.0,
      static_cast<double>(steps),
      bpm,
      static_cast<double>(divisionIndex),
      static_cast<double>(baseFactory));
}

int32_t MorseMiniUiInstance::getUserPresetCount() const {
  if (slot_ < 0) return 0;
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  return ex ? static_cast<int32_t>(ex->morse_ui_get_user_preset_count(static_cast<double>(slot_))) : 0;
}

std::string MorseMiniUiInstance::getUserPresetName(int32_t idx) const {
  if (slot_ < 0) return {};
  std::lock_guard<std::mutex> lock(g_uiRuntimeMutex);
  auto* ex = exportsLocked();
  if (!ex) return {};
  const double s = static_cast<double>(slot_);
  const double di = static_cast<double>(idx);
  const int32_t len = std::min<int32_t>(
      40,
      std::max<int32_t>(0, static_cast<int32_t>(ex->morse_ui_get_user_preset_name_len(s, di))));
  std::string out;
  out.reserve(static_cast<size_t>(len));
  for (int32_t p = 0; p < len; ++p) {
    const int32_t code = static_cast<int32_t>(ex->morse_ui_get_user_preset_name_char(s, di, static_cast<double>(p)));
    if (code >= 32 && code <= 126) {
      out.push_back(static_cast<char>(code));
    }
  }
  return out;
}

} // namespace morse_exp_ui
