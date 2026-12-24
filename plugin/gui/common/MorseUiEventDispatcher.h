#ifndef MORSE_UI_EVENT_DISPATCHER_H
#define MORSE_UI_EVENT_DISPATCHER_H

#include "../../common/MorseParameterDefinitions.h"
#include "../../common/MorsePluginState.h"
#include "../../common/MorseUiMessages.h"
#include "../../common/MorseUserPresetStore.h"
#include "../../common/midi/MorseMidiLearn.h"
#include "../../common/midi/MorseMidiProfile.h"
#include "../../common/midi/MorseMidiTelemetry.h"
#include "morse_ui_bridge.h"

#ifdef MORSE_HAS_VST3_SDK
#include "../../vst3/MorseController.h"
#endif

#include <cmath>
#include <cstdint>
#include <string>

namespace morse_vst3 {

/**
 * SDK-independent host adapter interface so the EXACT native UI event
 * dispatcher logic (`MorseUiEventDispatcherCore`) compiles and runs BOTH
 * inside the real Steinberg VST3 plugin AND inside headless local C++20
 * integration tests without requiring Steinberg VST3 SDK headers.
 */
class IMorseUiHostAdapter {
public:
  virtual ~IMorseUiHostAdapter() = default;

  virtual double getParamNormalized(uint32_t paramId) const = 0;
  virtual void beginEdit(uint32_t paramId) = 0;
  virtual void setParamNormalized(uint32_t paramId, double normValue) = 0;
  virtual void performEdit(uint32_t paramId, double normValue) = 0;
  virtual void endEdit(uint32_t paramId) = 0;

  virtual void sendStepBatchEditToProcessor(const MorseStepBatchEditMsg& batch) = 0;
  virtual void sendMidiProfileToProcessor(const morse_plugin::MorseMidiProfileData& profile) = 0;
  virtual void sendPerfLockToProcessor(uint32_t lockMask, uint32_t uiFlags) = 0;
  virtual void armMidiLearn(
      morse_plugin::MidiTargetKind kind,
      uint32_t targetId,
      morse_plugin::MidiSlotMode mode) = 0;
  virtual void cancelMidiLearn() = 0;
  virtual bool handleUserPresetAction(int32_t actionType, int32_t slotIdx, const char* uiName) = 0;
  virtual const morse_plugin::MorseUserPresetStore* userPresetStore() const = 0;
};

/**
 * Shared canonical binding layer between GeaStack UI (`MorseMiniUiInstance`)
 * and host controller (`IMorseUiHostAdapter`).
 *
 * Guarantees:
 *  - Host -> GUI sync is strictly silent (0 outgoing UI events).
 *  - Continuous drags map 1:1 to `beginEdit` -> `performEdit` -> `endEdit`.
 *  - Bank A/B click maps strictly to `kParamPattern` (preserving `kParamChain`).
 *  - Step/Tie/Staccato edits dispatch non-RT `kMsgIdStepBatchEdit` to Processor.
 *  - `readMidiProfileFromUi()` recomputes `slotCount` via `recomputeMidiProfileSlotCount()`
 *    so editing or loading a MIDI profile NEVER wipes all 24 slots.
 *  - `kUiEventUserPresetAction` routes Save/Load/Dup/Ren/Fav/Delete to the native
 *    `MorseUserPresetStore` and immediately re-syncs disk slots back to UI.
 *  - MIDI CC89 (`TogglePerformanceMode`) advances `perfModeToggleSeq` and toggles
 *    `kUiFlagPerformanceMode` cleanly in open editors.
 */
class MorseUiEventDispatcherCore {
public:
  static void syncFullStateToUi(
      morse_exp_ui::MorseMiniUiInstance& ui,
      const morse_plugin::MorsePluginStateData& state,
      const IMorseUiHostAdapter* host = nullptr) {
    for (int32_t i = 0; i < morse_plugin::kNumPluginParameters; ++i) {
      const uint32_t id = morse_plugin::paramIndexToId(i);
      const double norm = host
                              ? host->getParamNormalized(id)
                              : morse_plugin::plainToNormalized(id, state.plainParams[i]);
      ui.setHostParameter(static_cast<int32_t>(id), norm);
    }
    for (int32_t s = 0; s < morse_plugin::kMorseMaxSteps; ++s) {
      const auto& al = state.bankAL[s];
      const auto& ar = state.bankAR[s];
      const auto& bl = state.bankBL[s];
      const auto& br = state.bankBR[s];
      ui.syncStep(0, 0, s, al.enabled, al.tieToNext, al.ratchet, al.level, al.gateOverride);
      ui.syncStep(0, 1, s, ar.enabled, ar.tieToNext, ar.ratchet, ar.level, ar.gateOverride);
      ui.syncStep(1, 0, s, bl.enabled, bl.tieToNext, bl.ratchet, bl.level, bl.gateOverride);
      ui.syncStep(1, 1, s, br.enabled, br.tieToNext, br.ratchet, br.level, br.gateOverride);
    }
    ui.syncPerfLockAndFlags(state.performanceLockMask, state.uiFlags);
    syncMidiProfileToUi(ui, state.midiProfile);
    if (host && host->userPresetStore()) {
      syncUserPresetsToUi(ui, *host->userPresetStore());
    }
  }

  static void syncUserPresetsToUi(
      morse_exp_ui::MorseMiniUiInstance& ui,
      const morse_plugin::MorseUserPresetStore& store) {
    ui.syncUserPresetsClear();
    const int32_t count = store.count() < morse_plugin::kMaxUserPresetSlots
                              ? store.count()
                              : morse_plugin::kMaxUserPresetSlots;
    for (int32_t i = 0; i < count; ++i) {
      const auto* doc = store.at(i);
      if (!doc) continue;
      const auto& p = doc->state.plainParams;
      const int32_t steps = static_cast<int32_t>(
          std::lround(p[morse_plugin::paramIdToIndex(morse_plugin::kParamSteps)]));
      const double bpm = p[morse_plugin::paramIdToIndex(morse_plugin::kParamBpm)];
      const int32_t divIdx = static_cast<int32_t>(
          std::lround(p[morse_plugin::paramIdToIndex(morse_plugin::kParamDivision)]));
      const int32_t baseFactory = static_cast<int32_t>(
          std::lround(p[morse_plugin::paramIdToIndex(morse_plugin::kParamFactoryPreset)]));
      ui.syncUserPresetSlot(
          i,
          doc->meta.name,
          doc->meta.favorite,
          steps,
          bpm,
          divIdx,
          baseFactory);
    }
  }

  static void syncMidiProfileToUi(
      morse_exp_ui::MorseMiniUiInstance& ui,
      const morse_plugin::MorseMidiProfileData& p) {
    ui.syncMidiHeader(
        p.midiEnabled != 0,
        p.programChangeEnabled != 0,
        static_cast<int32_t>(p.channelFilter),
        static_cast<int32_t>(p.profileId));
    for (int32_t i = 0; i < morse_plugin::kMaxMidiSlots; ++i) {
      const auto& sl = p.slots[i];
      ui.syncMidiSlot(
          i,
          sl.enabled != 0,
          static_cast<int32_t>(sl.channel),
          static_cast<int32_t>(sl.cc),
          static_cast<int32_t>(sl.targetKind),
          static_cast<int32_t>(sl.targetId),
          static_cast<int32_t>(sl.mode),
          static_cast<int32_t>(sl.curve),
          sl.invert != 0,
          sl.pickup != 0,
          static_cast<double>(sl.minNorm),
          static_cast<double>(sl.maxNorm));
    }
  }

  static void syncMidiLearnToUi(
      morse_exp_ui::MorseMiniUiInstance& ui,
      const morse_plugin::MorseMidiLearnState& ls) {
    ui.syncMidiLearn(
        static_cast<int32_t>(ls.status),
        static_cast<int32_t>(ls.targetKind),
        static_cast<int32_t>(ls.targetId),
        static_cast<int32_t>(ls.mode),
        static_cast<int32_t>(ls.learnedChannel),
        static_cast<int32_t>(ls.learnedCc),
        ls.hostLiveLearnSeen != 0);
  }

  static void syncMidiTelemetryToUi(
      morse_exp_ui::MorseMiniUiInstance& ui,
      const morse_plugin::MorseMidiTelemetrySnapshot& snap,
      uint32_t& lastPerfModeToggleSeq,
      IMorseUiHostAdapter* host = nullptr) {
    if (snap.perfModeToggleSeq != lastPerfModeToggleSeq) {
      const uint32_t delta = snap.perfModeToggleSeq - lastPerfModeToggleSeq;
      lastPerfModeToggleSeq = snap.perfModeToggleSeq;
      if ((delta & 1u) != 0u) {
        const uint32_t lockMask = ui.getPerfLockMask();
        const uint32_t nextFlags = ui.getUiFlags() ^ morse_plugin::kUiFlagPerformanceMode;
        ui.syncPerfLockAndFlags(lockMask, nextFlags);
        if (host) {
          host->sendPerfLockToProcessor(lockMask, nextFlags);
        }
      }
    }
    if (snap.historyCount == 0 && snap.totalEvents == 0) return;
    const auto& last = snap.lastEvent;
    ui.pushMidiMonitor(
        static_cast<int32_t>(last.source),
        static_cast<int32_t>(last.channel),
        static_cast<int32_t>(last.cc),
        static_cast<int32_t>(last.rawValue),
        static_cast<int32_t>(last.targetKind),
        static_cast<int32_t>(last.targetId),
        static_cast<double>(last.normalizedOut),
        last.pickupWaiting != 0);
  }

  static morse_plugin::MorseMidiProfileData readMidiProfileFromUi(
      const morse_exp_ui::MorseMiniUiInstance& ui) {
    morse_plugin::MorseMidiProfileData out;
    morse_plugin::resetMidiProfile(out);
    out.midiEnabled = ui.getMidiEnabled() ? 1 : 0;
    out.programChangeEnabled = ui.getMidiPgmEnabled() ? 1 : 0;
    out.channelFilter = static_cast<uint8_t>(ui.getMidiChannelFilter());
    out.profileId = static_cast<uint8_t>(ui.getMidiProfileId());
    for (int32_t i = 0; i < morse_plugin::kMaxMidiSlots; ++i) {
      const int32_t pk = ui.getMidiSlotPacked(i);
      auto& sl = out.slots[i];
      sl.enabled = static_cast<uint8_t>(pk & 1);
      sl.channel = static_cast<uint8_t>((pk >> 1) & 31);
      sl.cc = static_cast<uint8_t>((pk >> 6) & 127);
      sl.targetKind = static_cast<uint8_t>((pk >> 13) & 3);
      sl.mode = static_cast<uint8_t>((pk >> 15) & 7);
      sl.curve = static_cast<uint8_t>((pk >> 18) & 3);
      sl.invert = static_cast<uint8_t>((pk >> 20) & 1);
      sl.pickup = static_cast<uint8_t>((pk >> 21) & 1);
      sl.targetId = static_cast<uint32_t>(ui.getMidiSlotTargetId(i));
      sl.minNorm = static_cast<float>(ui.getMidiSlotMin(i));
      sl.maxNorm = static_cast<float>(ui.getMidiSlotMax(i));
    }
    // M3.2.1 CRITICAL FIX (B-02): Recompute slotCount BEFORE sanitizeMidiProfile()!
    morse_plugin::recomputeMidiProfileSlotCount(out);
    morse_plugin::sanitizeMidiProfile(out);
    return out;
  }

  static void syncTelemetryToUi(
      morse_exp_ui::MorseMiniUiInstance& ui,
      const MorseTelemetryMsg& tel) {
    ui.updateTelemetry(
        tel.stepIndex,
        tel.stepPhase,
        tel.cycleProgress,
        tel.playingBank,
        tel.pendingBank,
        tel.hostSyncActive != 0,
        tel.hostPlaying != 0,
        tel.effectiveBpm,
        tel.envL,
        tel.envR);
  }

  static void dispatchPendingEvents(
      morse_exp_ui::MorseMiniUiInstance& ui,
      IMorseUiHostAdapter* host) {
    if (!host) return;
    morse_exp_ui::UiEvent events[morse_exp_ui::kMaxUiEvents]{};
    const int32_t count = ui.drainEvents(events, morse_exp_ui::kMaxUiEvents);

    MorseStepBatchEditMsg pendingBatch{};
    auto flushPendingBatch = [&]() {
      if (pendingBatch.count > 0) {
        host->sendStepBatchEditToProcessor(pendingBatch);
        pendingBatch.count = 0;
      }
    };

    for (int32_t i = 0; i < count; ++i) {
      const auto& ev = events[i];
      if (ev.type != morse_exp_ui::kUiEventStepEdit) {
        flushPendingBatch();
      }
      switch (ev.type) {
        case morse_exp_ui::kUiEventBeginParamEdit:
          host->beginEdit(static_cast<uint32_t>(ev.idA));
          break;
        case morse_exp_ui::kUiEventChangeParam:
          host->setParamNormalized(static_cast<uint32_t>(ev.idA), ev.valA);
          host->performEdit(static_cast<uint32_t>(ev.idA), ev.valA);
          break;
        case morse_exp_ui::kUiEventEndParamEdit:
          host->endEdit(static_cast<uint32_t>(ev.idA));
          break;
        case morse_exp_ui::kUiEventSetParamInstant: {
          const auto pid = static_cast<uint32_t>(ev.idA);
          host->beginEdit(pid);
          host->setParamNormalized(pid, ev.valA);
          host->performEdit(pid, ev.valA);
          host->endEdit(pid);
          break;
        }
        case morse_exp_ui::kUiEventSelectBank: {
          // Strictly maps to kParamPattern (NEVER mutates kParamChain!)
          const uint32_t pid = morse_plugin::kParamPattern;
          const double norm = ev.idA != 0 ? 1.0 : 0.0;
          host->beginEdit(pid);
          host->setParamNormalized(pid, norm);
          host->performEdit(pid, norm);
          host->endEdit(pid);
          break;
        }
        case morse_exp_ui::kUiEventSelectPreset: {
          const uint32_t pid = morse_plugin::kParamFactoryPreset;
          host->beginEdit(pid);
          host->setParamNormalized(pid, ev.valA);
          host->performEdit(pid, ev.valA);
          host->endEdit(pid);
          break;
        }
        case morse_exp_ui::kUiEventStepEdit: {
          if (pendingBatch.count >= kMaxBatchStepEdits) {
            flushPendingBatch();
          }
          MorseStepEditMsg& msg = pendingBatch.items[pendingBatch.count++];
          msg.bankIndex = ev.idA;
          msg.channelIndex = ev.idB;
          msg.stepIndex = ev.idC & 63;
          msg.enabled = static_cast<uint8_t>((ev.idC >> 6) & 1);
          msg.tieToNext = static_cast<uint8_t>((ev.idC >> 7) & 1);
          msg.ratchet = static_cast<uint8_t>((ev.idC >> 8) & 7);
          if (msg.ratchet < 1) msg.ratchet = 1;
          msg.level = static_cast<float>(ev.valA);
          msg.gateOverride = static_cast<float>(ev.valB);
          break;
        }
        case morse_exp_ui::kUiEventMidiConfigChanged: {
          const auto profile = readMidiProfileFromUi(ui);
          host->sendMidiProfileToProcessor(profile);
          break;
        }
        case morse_exp_ui::kUiEventMidiLearnCmd: {
          const bool arm = ((ev.idA >> 16) & 1) != 0;
          if (arm) {
            const auto kind = static_cast<morse_plugin::MidiTargetKind>(ev.idA & 0xff);
            const auto mode = static_cast<morse_plugin::MidiSlotMode>((ev.idA >> 8) & 0xff);
            host->armMidiLearn(kind, static_cast<uint32_t>(ev.idB), mode);
          } else {
            host->cancelMidiLearn();
          }
          break;
        }
        case morse_exp_ui::kUiEventPerfLockChanged:
          host->sendPerfLockToProcessor(
              static_cast<uint32_t>(ev.idA),
              static_cast<uint32_t>(ev.idB));
          break;
        case morse_exp_ui::kUiEventUiFlagsChanged:
          host->sendPerfLockToProcessor(
              ui.getPerfLockMask(),
              static_cast<uint32_t>(ev.idA));
          break;
        case morse_exp_ui::kUiEventUserPresetAction: {
          const int32_t actionType = ev.idA;
          const int32_t slotIdx = ev.idB;
          std::string uiName;
          if (actionType == morse_plugin::MorseUserPresetStore::kActionSaveCurrent ||
              actionType == morse_plugin::MorseUserPresetStore::kActionRename) {
            uiName = ui.getUserPresetName(slotIdx);
          }
          host->handleUserPresetAction(actionType, slotIdx, uiName.empty() ? nullptr : uiName.c_str());
          if (host->userPresetStore()) {
            syncUserPresetsToUi(ui, *host->userPresetStore());
          }
          break;
        }
        default:
          break;
      }
    }
    flushPendingBatch();
  }
};

#ifdef MORSE_HAS_VST3_SDK

/**
 * Thin Steinberg VST3 adapter connecting `MorseController*` to
 * `MorseUiEventDispatcherCore`.
 */
class MorseControllerHostAdapter final : public IMorseUiHostAdapter {
public:
  explicit MorseControllerHostAdapter(MorseController* controller)
      : controller_(controller) {}

  double getParamNormalized(uint32_t paramId) const override {
    return controller_ ? controller_->getParamNormalized(static_cast<Steinberg::Vst::ParamID>(paramId)) : 0.0;
  }
  void beginEdit(uint32_t paramId) override {
    if (controller_) controller_->beginEdit(static_cast<Steinberg::Vst::ParamID>(paramId));
  }
  void setParamNormalized(uint32_t paramId, double normValue) override {
    if (controller_) controller_->setParamNormalized(static_cast<Steinberg::Vst::ParamID>(paramId), normValue);
  }
  void performEdit(uint32_t paramId, double normValue) override {
    if (controller_) controller_->performEdit(static_cast<Steinberg::Vst::ParamID>(paramId), normValue);
  }
  void endEdit(uint32_t paramId) override {
    if (controller_) controller_->endEdit(static_cast<Steinberg::Vst::ParamID>(paramId));
  }
  void sendStepBatchEditToProcessor(const MorseStepBatchEditMsg& batch) override {
    if (controller_) controller_->sendStepBatchEditToProcessor(batch);
  }
  void sendMidiProfileToProcessor(const morse_plugin::MorseMidiProfileData& profile) override {
    if (controller_) controller_->sendMidiProfileToProcessor(profile);
  }
  void sendPerfLockToProcessor(uint32_t lockMask, uint32_t uiFlags) override {
    if (controller_) controller_->sendPerfLockToProcessor(lockMask, uiFlags);
  }
  void armMidiLearn(
      morse_plugin::MidiTargetKind kind,
      uint32_t targetId,
      morse_plugin::MidiSlotMode mode) override {
    if (controller_) controller_->armMidiLearn(kind, targetId, mode);
  }
  void cancelMidiLearn() override {
    if (controller_) controller_->cancelMidiLearn();
  }
  bool handleUserPresetAction(int32_t actionType, int32_t slotIdx, const char* uiName) override {
    return controller_ ? controller_->handleUserPresetAction(actionType, slotIdx, uiName) : false;
  }
  const morse_plugin::MorseUserPresetStore* userPresetStore() const override {
    return controller_ ? &controller_->userPresetStore() : nullptr;
  }

private:
  MorseController* controller_ = nullptr;
};

class MorseUiEventDispatcher {
public:
  static void syncFullStateToUi(
      morse_exp_ui::MorseMiniUiInstance& ui,
      const morse_plugin::MorsePluginStateData& state,
      MorseController* controller) {
    MorseControllerHostAdapter adapter(controller);
    MorseUiEventDispatcherCore::syncFullStateToUi(ui, state, controller ? &adapter : nullptr);
  }

  static void syncUserPresetsToUi(
      morse_exp_ui::MorseMiniUiInstance& ui,
      const morse_plugin::MorseUserPresetStore& store) {
    MorseUiEventDispatcherCore::syncUserPresetsToUi(ui, store);
  }

  static void syncMidiProfileToUi(
      morse_exp_ui::MorseMiniUiInstance& ui,
      const morse_plugin::MorseMidiProfileData& p) {
    MorseUiEventDispatcherCore::syncMidiProfileToUi(ui, p);
  }

  static void syncMidiLearnToUi(
      morse_exp_ui::MorseMiniUiInstance& ui,
      const morse_plugin::MorseMidiLearnState& ls) {
    MorseUiEventDispatcherCore::syncMidiLearnToUi(ui, ls);
  }

  static void syncMidiTelemetryToUi(
      morse_exp_ui::MorseMiniUiInstance& ui,
      const morse_plugin::MorseMidiTelemetrySnapshot& snap,
      uint32_t& lastPerfModeToggleSeq,
      MorseController* controller = nullptr) {
    MorseControllerHostAdapter adapter(controller);
    MorseUiEventDispatcherCore::syncMidiTelemetryToUi(
        ui, snap, lastPerfModeToggleSeq, controller ? &adapter : nullptr);
  }

  static morse_plugin::MorseMidiProfileData readMidiProfileFromUi(
      const morse_exp_ui::MorseMiniUiInstance& ui) {
    return MorseUiEventDispatcherCore::readMidiProfileFromUi(ui);
  }

  static void syncTelemetryToUi(
      morse_exp_ui::MorseMiniUiInstance& ui,
      const MorseTelemetryMsg& tel) {
    MorseUiEventDispatcherCore::syncTelemetryToUi(ui, tel);
  }

  static void dispatchPendingEvents(
      morse_exp_ui::MorseMiniUiInstance& ui,
      MorseController* controller) {
    if (!controller) return;
    MorseControllerHostAdapter adapter(controller);
    MorseUiEventDispatcherCore::dispatchPendingEvents(ui, &adapter);
  }
};

#endif /* MORSE_HAS_VST3_SDK */

} // namespace morse_vst3

#endif /* MORSE_UI_EVENT_DISPATCHER_H */
