#include "MorseController.h"
#include "MorseStreamUtils.h"

#if defined(MORSE_GUI_BACKEND_VSTGUI)
#include "../gui/vstgui/MorseVstguiEditor.h"
#elif defined(MORSE_GUI_BACKEND_OFFSCREEN) || defined(MORSE_ENABLE_EXPERIMENTAL_GUI)
#include "../gui/vst3/MorseExperimentalPlugView.h"
#endif

#ifdef MORSE_HAS_VST3_SDK

#include "pluginterfaces/base/ibstream.h"
#include "pluginterfaces/base/ustring.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <vector>

namespace morse_vst3 {

using namespace Steinberg;
using namespace Steinberg::Vst;

static constexpr ProgramListID kFactoryProgramListId =
    static_cast<ProgramListID>(morse_plugin::kParamFactoryPreset);

tresult PLUGIN_API MorseController::initialize(FUnknown* context) {
  const tresult result = EditControllerEx1::initialize(context);
  if (result != kResultOk) return result;

  addUnit(new Unit(STR16("Root"), kRootUnitId, kNoParentUnitId, kFactoryProgramListId));

  auto* programList =
      new ProgramList(STR16("Factory Presets"), kFactoryProgramListId, kRootUnitId);
  for (int32_t i = 0; i < morse_plugin::kMorseFactoryPresetCount; ++i) {
    String128 presetTitle{};
    UString(presetTitle, 128).fromAscii(morse_plugin::kMorseFactoryPresets[i].name);
    programList->addProgram(presetTitle);
  }
  addProgramList(programList);

  for (int32_t i = 0; i < morse_plugin::kNumPluginParameters; ++i) {
    const auto& spec = morse_plugin::kParameterSpecs[i];
    if (spec.id == morse_plugin::kParamFactoryPreset) {
      Parameter* prgParam = programList->getParameter();
      if (prgParam) {
        ParameterInfo& info = prgParam->getInfo();
        info.id = spec.id;
        UString(info.title, 128).fromAscii(spec.name);
        UString(info.shortTitle, 128).fromAscii(spec.shortName);
        UString(info.units, 128).fromAscii(spec.units);
        info.stepCount = spec.stepCount;
        info.defaultNormalizedValue =
            morse_plugin::plainToNormalized(spec.id, spec.defaultPlain);
        info.unitId = kRootUnitId;
        info.flags = ParameterInfo::kCanAutomate | ParameterInfo::kIsProgramChange |
                     ParameterInfo::kIsList;
        prgParam->setNormalized(info.defaultNormalizedValue);
        parameters.addParameter(prgParam);
        continue;
      }
    }

    ParameterInfo info{};
    info.id = spec.id;
    UString(info.title, 128).fromAscii(spec.name);
    UString(info.shortTitle, 128).fromAscii(spec.shortName);
    UString(info.units, 128).fromAscii(spec.units);
    info.stepCount = spec.stepCount;
    info.defaultNormalizedValue =
        morse_plugin::plainToNormalized(spec.id, spec.defaultPlain);
    info.unitId = kRootUnitId;
    info.flags = ParameterInfo::kCanAutomate;
    if (spec.isBypass) {
      info.flags = ParameterInfo::kCanAutomate | ParameterInfo::kIsBypass;
    } else if (spec.isProgramChange) {
      info.flags |= ParameterInfo::kIsProgramChange | ParameterInfo::kIsList;
    } else if (spec.scale == morse_plugin::ParamScale::Stepped && spec.stepCount > 1) {
      info.flags |= ParameterInfo::kIsList;
    }
    parameters.addParameter(new Parameter(info));
  }

  morse_plugin::initDefaultPluginState(cachedState_);
  cachedTelemetry_.effectiveBpm =
      cachedState_.plainParams[morse_plugin::paramIdToIndex(morse_plugin::kParamBpm)];

  syncingFromComponentState_ = true;
  for (int32_t i = 0; i < morse_plugin::kNumPluginParameters; ++i) {
    const uint32_t id = morse_plugin::paramIndexToId(i);
    EditControllerEx1::setParamNormalized(
        id, morse_plugin::plainToNormalized(id, cachedState_.plainParams[i]));
  }
  lastExpandedPreset_ = static_cast<int32_t>(
      std::lround(cachedState_.plainParams[morse_plugin::paramIdToIndex(morse_plugin::kParamFactoryPreset)]));
  lastChainMode_ = static_cast<int32_t>(
      std::lround(cachedState_.plainParams[morse_plugin::paramIdToIndex(morse_plugin::kParamChain)]));
  syncingFromComponentState_ = false;

  return kResultOk;
}

tresult PLUGIN_API MorseController::setParamNormalized(ParamID tag, ParamValue value) {
  const tresult res = EditControllerEx1::setParamNormalized(tag, value);
  if (res != kResultOk) {
    return res;
  }

  const uint32_t paramId = static_cast<uint32_t>(tag);
  const int32_t idx = morse_plugin::paramIdToIndex(paramId);
  if (idx >= 0) {
    cachedState_.plainParams[idx] = morse_plugin::normalizedToPlain(paramId, value);
  }

  if (syncingFromComponentState_ || updatingDependentParams_) {
    return res;
  }

  notifyObserversParam(tag, value);

  if (paramId == morse_plugin::kParamFactoryPreset) {
    const int32_t presetIdx = static_cast<int32_t>(
        std::lround(morse_plugin::normalizedToPlain(paramId, value)));
    if (presetIdx != lastExpandedPreset_ &&
        presetIdx >= 0 && presetIdx < morse_plugin::kMorseFactoryPresetCount) {
      updatingDependentParams_ = true;
      lastExpandedPreset_ = presetIdx;

      const int32_t bypassIdx = morse_plugin::paramIdToIndex(morse_plugin::kParamBypass);
      const int32_t syncIdx = morse_plugin::paramIdToIndex(morse_plugin::kParamSync);
      const double prevBypass = cachedState_.plainParams[bypassIdx];
      const double prevSync = cachedState_.plainParams[syncIdx];

      morse_plugin::loadFactoryPresetIntoState(presetIdx, cachedState_);
      cachedState_.plainParams[bypassIdx] = prevBypass;
      cachedState_.plainParams[syncIdx] = prevSync;

      for (int32_t i = 0; i < morse_plugin::kNumPluginParameters; ++i) {
        const uint32_t depId = morse_plugin::paramIndexToId(i);
        if (depId == morse_plugin::kParamBypass ||
            depId == morse_plugin::kParamSync ||
            depId == morse_plugin::kParamFactoryPreset) {
          continue;
        }
        const double depNorm = morse_plugin::plainToNormalized(depId, cachedState_.plainParams[i]);
        EditControllerEx1::setParamNormalized(depId, depNorm);
      }

      lastChainMode_ = static_cast<int32_t>(std::lround(
          cachedState_.plainParams[morse_plugin::paramIdToIndex(morse_plugin::kParamChain)]));
      updatingDependentParams_ = false;

      notifyObserversFullState();
      if (componentHandler) {
        componentHandler->restartComponent(kParamValuesChanged);
      }
    }
  } else if (paramId == morse_plugin::kParamChain) {
    const int32_t nextChain = static_cast<int32_t>(
        std::lround(morse_plugin::normalizedToPlain(paramId, value)));
    if (nextChain != lastChainMode_) {
      lastChainMode_ = nextChain;
      if (nextChain == 0 || nextChain == 1) {
        updatingDependentParams_ = true;
        const double bankNorm =
            morse_plugin::plainToNormalized(morse_plugin::kParamPattern, static_cast<double>(nextChain));
        cachedState_.plainParams[morse_plugin::paramIdToIndex(morse_plugin::kParamPattern)] =
            static_cast<double>(nextChain);
        EditControllerEx1::setParamNormalized(morse_plugin::kParamPattern, bankNorm);
        updatingDependentParams_ = false;
        notifyObserversParam(morse_plugin::kParamPattern, bankNorm);
        if (componentHandler) {
          componentHandler->restartComponent(kParamValuesChanged);
        }
      }
    }
  }

  return res;
}

tresult PLUGIN_API MorseController::setComponentState(IBStream* state) {
  if (!state) return kInvalidArgument;
  std::vector<uint8_t> bytes;
  if (!readAllFromIBStream(state, bytes)) {
    return kResultFalse;
  }
  morse_plugin::MorsePluginStateData loaded{};
  if (morse_plugin::deserializePluginStateBinary(bytes.data(), bytes.size(), loaded) !=
      morse_plugin::StateLoadStatus::Ok) {
    return kResultFalse;
  }

  cachedState_ = loaded;
  syncingFromComponentState_ = true;
  for (int32_t i = 0; i < morse_plugin::kNumPluginParameters; ++i) {
    const uint32_t id = morse_plugin::paramIndexToId(i);
    EditControllerEx1::setParamNormalized(
        id, morse_plugin::plainToNormalized(id, loaded.plainParams[i]));
  }
  lastExpandedPreset_ = static_cast<int32_t>(
      std::lround(loaded.plainParams[morse_plugin::paramIdToIndex(morse_plugin::kParamFactoryPreset)]));
  lastChainMode_ = static_cast<int32_t>(
      std::lround(loaded.plainParams[morse_plugin::paramIdToIndex(morse_plugin::kParamChain)]));
  syncingFromComponentState_ = false;

  notifyObserversFullState();
  return kResultOk;
}

tresult PLUGIN_API MorseController::getParamStringByValue(
    ParamID id,
    ParamValue valueNormalized,
    String128 string) {
  if (morse_plugin::paramIdToIndex(static_cast<uint32_t>(id)) < 0) {
    return kInvalidArgument;
  }
  const double plain = morse_plugin::normalizedToPlain(static_cast<uint32_t>(id), valueNormalized);
  char buf[128];
  morse_plugin::formatPlainValue(static_cast<uint32_t>(id), plain, buf, sizeof(buf));
  UString(string, 128).fromAscii(buf);
  return kResultOk;
}

tresult PLUGIN_API MorseController::getParamValueByString(
    ParamID id,
    TChar* string,
    ParamValue& valueNormalized) {
  if (!string || morse_plugin::paramIdToIndex(static_cast<uint32_t>(id)) < 0) {
    return kInvalidArgument;
  }
  char ascii[128];
  UString(string, 128).toAscii(ascii, static_cast<int32>(sizeof(ascii)));
  double plain = 0.0;
  if (!morse_plugin::parsePlainValue(static_cast<uint32_t>(id), ascii, plain)) {
    return kResultFalse;
  }
  valueNormalized = morse_plugin::plainToNormalized(static_cast<uint32_t>(id), plain);
  return kResultOk;
}

ParamValue PLUGIN_API MorseController::normalizedParamToPlain(
    ParamID id,
    ParamValue valueNormalized) {
  return morse_plugin::normalizedToPlain(static_cast<uint32_t>(id), valueNormalized);
}

ParamValue PLUGIN_API MorseController::plainParamToNormalized(
    ParamID id,
    ParamValue plainValue) {
  return morse_plugin::plainToNormalized(static_cast<uint32_t>(id), plainValue);
}

tresult PLUGIN_API MorseController::notify(IMessage* message) {
  if (!message) return kInvalidArgument;
  const char* id = message->getMessageID();
  if (!id) return EditControllerEx1::notify(message);

  if (std::strcmp(id, kMsgIdFullPatternSync) == 0) {
    if (IAttributeList* attrs = message->getAttributes()) {
      const void* data = nullptr;
      uint32 size = 0;
      if (attrs->getBinary(kAttrPayload, data, size) == kResultOk &&
          data && size == sizeof(MorseFullPatternSyncMsg)) {
        MorseFullPatternSyncMsg sync{};
        std::memcpy(&sync, data, sizeof(sync));
        std::memcpy(cachedState_.bankAL, sync.bankAL, sizeof(cachedState_.bankAL));
        std::memcpy(cachedState_.bankAR, sync.bankAR, sizeof(cachedState_.bankAR));
        std::memcpy(cachedState_.bankBL, sync.bankBL, sizeof(cachedState_.bankBL));
        std::memcpy(cachedState_.bankBR, sync.bankBR, sizeof(cachedState_.bankBR));
        notifyObserversFullState();
        return kResultOk;
      }
    }
    return kResultFalse;
  }

  if (std::strcmp(id, kMsgIdTelemetrySnapshot) == 0) {
    if (IAttributeList* attrs = message->getAttributes()) {
      const void* data = nullptr;
      uint32 size = 0;
      if (attrs->getBinary(kAttrPayload, data, size) == kResultOk &&
          data && size == sizeof(MorseTelemetryMsg)) {
        std::memcpy(&cachedTelemetry_, data, sizeof(cachedTelemetry_));
        notifyObserversTelemetry();
        return kResultOk;
      }
    }
    return kResultFalse;
  }

  return EditControllerEx1::notify(message);
}

void MorseController::addEditorObserver(IMorseEditorObserver* obs) {
  if (!obs) return;
  if (std::find(observers_.begin(), observers_.end(), obs) == observers_.end()) {
    observers_.push_back(obs);
  }
}

void MorseController::removeEditorObserver(IMorseEditorObserver* obs) {
  observers_.erase(std::remove(observers_.begin(), observers_.end(), obs), observers_.end());
}

void MorseController::notifyObserversParam(ParamID id, ParamValue normValue) {
  for (auto* obs : observers_) {
    if (obs) obs->onControllerParamChanged(id, normValue);
  }
}

void MorseController::notifyObserversFullState() {
  for (auto* obs : observers_) {
    if (obs) obs->onControllerFullStateSynced(cachedState_);
  }
}

void MorseController::notifyObserversTelemetry() {
  for (auto* obs : observers_) {
    if (obs) obs->onControllerTelemetryReceived(cachedTelemetry_);
  }
}

void MorseController::markComponentDirty() {
  if (!componentHandler) return;
  FUnknownPtr<IComponentHandler2> handler2(componentHandler);
  if (handler2) {
    handler2->setDirty(true);
  }
}

void MorseController::sendStepEditToProcessor(const MorseStepEditMsg& edit) {
  MorseStepBatchEditMsg batch{};
  batch.count = 1;
  batch.items[0] = edit;
  sendStepBatchEditToProcessor(batch);
}

void MorseController::sendStepBatchEditToProcessor(const MorseStepBatchEditMsg& batch) {
  const int32_t safeCount = std::min<int32_t>(std::max<int32_t>(0, batch.count), kMaxBatchStepEdits);
  if (safeCount <= 0) return;

  // Update local cached state immediately so newly opened views stay consistent
  for (int32_t i = 0; i < safeCount; ++i) {
    const auto& edit = batch.items[i];
    if (edit.stepIndex < 0 || edit.stepIndex >= morse_plugin::kMorseMaxSteps) continue;
    morse_plugin::MorseStepData step{};
    step.enabled = edit.enabled;
    step.tieToNext = edit.tieToNext;
    step.ratchet = edit.ratchet;
    step.level = edit.level;
    step.gateOverride = edit.gateOverride;
    morse_plugin::sanitizeStep(step);
    if (edit.bankIndex == 0) {
      if (edit.channelIndex == 0 || edit.channelIndex == 2) cachedState_.bankAL[edit.stepIndex] = step;
      if (edit.channelIndex == 1 || edit.channelIndex == 2) cachedState_.bankAR[edit.stepIndex] = step;
    } else if (edit.bankIndex == 1) {
      if (edit.channelIndex == 0 || edit.channelIndex == 2) cachedState_.bankBL[edit.stepIndex] = step;
      if (edit.channelIndex == 1 || edit.channelIndex == 2) cachedState_.bankBR[edit.stepIndex] = step;
    }
  }

  if (auto* msg = allocateMessage()) {
    FReleaser releaser(msg);
    if (safeCount == 1) {
      msg->setMessageID(kMsgIdStepEdit);
      if (IAttributeList* attrs = msg->getAttributes()) {
        attrs->setBinary(kAttrPayload, &batch.items[0], sizeof(MorseStepEditMsg));
        sendMessage(msg);
      }
    } else {
      msg->setMessageID(kMsgIdStepBatchEdit);
      if (IAttributeList* attrs = msg->getAttributes()) {
        attrs->setBinary(kAttrPayload, &batch, sizeof(MorseStepBatchEditMsg));
        sendMessage(msg);
      }
    }
  }

  // Notify host that non-parameter pattern state was modified by the user
  markComponentDirty();
}

void MorseController::requestFullSyncFromProcessor() {
  if (auto* msg = allocateMessage()) {
    FReleaser releaser(msg);
    msg->setMessageID(kMsgIdRequestFullSync);
    sendMessage(msg);
  }
}

void MorseController::requestTelemetryFromProcessor() {
  if (auto* msg = allocateMessage()) {
    FReleaser releaser(msg);
    msg->setMessageID(kMsgIdRequestTelemetry);
    sendMessage(msg);
  }
}

#if defined(MORSE_GUI_BACKEND_VSTGUI)
IPlugView* PLUGIN_API MorseController::createView(FIDString name) {
  if (name && std::strcmp(name, ViewType::kEditor) == 0) {
    return new MorseVstguiEditor(this);
  }
  return nullptr;
}
#elif defined(MORSE_GUI_BACKEND_OFFSCREEN) || defined(MORSE_ENABLE_EXPERIMENTAL_GUI)
IPlugView* PLUGIN_API MorseController::createView(FIDString name) {
  if (name && std::strcmp(name, ViewType::kEditor) == 0) {
    return new MorseExperimentalPlugView(this);
  }
  return nullptr;
}
#endif

} // namespace morse_vst3

#endif /* MORSE_HAS_VST3_SDK */
