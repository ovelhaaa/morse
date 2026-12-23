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
