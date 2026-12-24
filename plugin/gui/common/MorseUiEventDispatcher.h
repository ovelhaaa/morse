#ifndef MORSE_UI_EVENT_DISPATCHER_H
#define MORSE_UI_EVENT_DISPATCHER_H

#include "../../common/MorseParameterDefinitions.h"
#include "../../common/MorsePluginState.h"
#include "../../common/MorseUiMessages.h"
#include "../../vst3/MorseController.h"
#include "morse_ui_bridge.h"

#ifdef MORSE_HAS_VST3_SDK

namespace morse_vst3 {

/**
 * Shared canonical binding layer between GeaStack UI (`MorseMiniUiInstance`)
 * and Steinberg `MorseController` (used identically by BOTH `VSTGUI` and
 * `OFFSCREEN` backends).
 *
 * Guarantees:
 *  - Host -> GUI sync is strictly silent (0 outgoing UI events).
 *  - Continuous drags map 1:1 to `beginEdit` -> `performEdit` -> `endEdit`.
 *  - Bank A/B click maps strictly to `kParamPattern` (preserving `kParamChain`).
 *  - Step/Tie/Staccato edits dispatch non-RT `kMsgIdStepEdit` to Processor.
 */
class MorseUiEventDispatcher {
public:
  static void syncFullStateToUi(
      morse_exp_ui::MorseMiniUiInstance& ui,
      const morse_plugin::MorsePluginStateData& state,
      MorseController* controller) {
    for (int32_t i = 0; i < morse_plugin::kNumPluginParameters; ++i) {
      const uint32_t id = morse_plugin::paramIndexToId(i);
      const double norm = controller
                              ? controller->getParamNormalized(id)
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
        static_cast<int32_t>(ls.capturedChannel),
        static_cast<int32_t>(ls.capturedCc),
        ls.hostLiveInputSeen != 0);
  }

  static void syncMidiTelemetryToUi(
      morse_exp_ui::MorseMiniUiInstance& ui,
      const morse_plugin::MorseMidiTelemetrySnapshot& snap) {
    if (snap.historyCount == 0) return;
    const auto& last = snap.lastEvent;
    ui.pushMidiMonitor(
        static_cast<int32_t>(last.source),
        static_cast<int32_t>(last.channel),
        static_cast<int32_t>(last.controllerOrProgram),
        static_cast<int32_t>(last.value),
        static_cast<int32_t>(last.targetKind),
        static_cast<int32_t>(last.targetId),
        static_cast<double>(last.mappedNormalized),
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
      MorseController* controller) {
    if (!controller) return;
    morse_exp_ui::UiEvent events[morse_exp_ui::kMaxUiEvents]{};
    const int32_t count = ui.drainEvents(events, morse_exp_ui::kMaxUiEvents);

    MorseStepBatchEditMsg pendingBatch{};
    auto flushPendingBatch = [&]() {
      if (pendingBatch.count > 0) {
        controller->sendStepBatchEditToProcessor(pendingBatch);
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
          controller->beginEdit(static_cast<Steinberg::Vst::ParamID>(ev.idA));
          break;
        case morse_exp_ui::kUiEventChangeParam:
          controller->setParamNormalized(static_cast<Steinberg::Vst::ParamID>(ev.idA), ev.valA);
          controller->performEdit(static_cast<Steinberg::Vst::ParamID>(ev.idA), ev.valA);
          break;
        case morse_exp_ui::kUiEventEndParamEdit:
          controller->endEdit(static_cast<Steinberg::Vst::ParamID>(ev.idA));
          break;
        case morse_exp_ui::kUiEventSetParamInstant: {
          const auto pid = static_cast<Steinberg::Vst::ParamID>(ev.idA);
          controller->beginEdit(pid);
          controller->setParamNormalized(pid, ev.valA);
          controller->performEdit(pid, ev.valA);
          controller->endEdit(pid);
          break;
        }
        case morse_exp_ui::kUiEventSelectBank: {
          // Strictly maps to kParamPattern (NEVER mutates kParamChain!)
          const auto pid = static_cast<Steinberg::Vst::ParamID>(morse_plugin::kParamPattern);
          const double norm = ev.idA != 0 ? 1.0 : 0.0;
          controller->beginEdit(pid);
          controller->setParamNormalized(pid, norm);
          controller->performEdit(pid, norm);
          controller->endEdit(pid);
          break;
        }
        case morse_exp_ui::kUiEventSelectPreset: {
          const auto pid = static_cast<Steinberg::Vst::ParamID>(morse_plugin::kParamFactoryPreset);
          controller->beginEdit(pid);
          controller->setParamNormalized(pid, ev.valA);
          controller->performEdit(pid, ev.valA);
          controller->endEdit(pid);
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
          controller->sendMidiProfileToProcessor(profile);
          break;
        }
        case morse_exp_ui::kUiEventMidiLearnCmd: {
          const bool arm = ((ev.idA >> 16) & 1) != 0;
          if (arm) {
            const auto kind = static_cast<morse_plugin::MidiTargetKind>(ev.idA & 0xff);
            const auto mode = static_cast<morse_plugin::MidiSlotMode>((ev.idA >> 8) & 0xff);
            controller->armMidiLearn(kind, static_cast<uint32_t>(ev.idB), mode);
          } else {
            controller->cancelMidiLearn();
          }
          break;
        }
        case morse_exp_ui::kUiEventPerfLockChanged:
          controller->sendPerfLockToProcessor(
              static_cast<uint32_t>(ev.idA),
              static_cast<uint32_t>(ev.idB));
          break;
        case morse_exp_ui::kUiEventUiFlagsChanged:
          controller->sendPerfLockToProcessor(
              ui.getPerfLockMask(),
              static_cast<uint32_t>(ev.idA));
          break;
        default:
          break;
      }
    }
    flushPendingBatch();
  }
};

} // namespace morse_vst3

#endif /* MORSE_HAS_VST3_SDK */
#endif /* MORSE_UI_EVENT_DISPATCHER_H */
