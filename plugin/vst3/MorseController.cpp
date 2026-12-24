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
#include "pluginterfaces/vst/ivstcomponent.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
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

  // Register 24 hidden VST3 auxiliary MIDI slot parameters (1000..1023).
  // Strictly hidden from host automation lanes; used exclusively by IMidiMapping
  // so MIDI CC curves, min/max, invert, Pickup, footswitches, and actions execute
  // sample-accurately on the audio thread even when the editor is closed.
  for (int32_t s = 0; s < morse_plugin::kMaxMidiSlots; ++s) {
    ParameterInfo minfo{};
    minfo.id = static_cast<ParamID>(morse_plugin::midiSlotIndexToParamId(s));
    char titleBuf[32];
    std::snprintf(titleBuf, sizeof(titleBuf), "MIDI Slot %02d", s + 1);
    UString(minfo.title, 128).fromAscii(titleBuf);
    UString(minfo.shortTitle, 128).fromAscii(titleBuf);
    UString(minfo.units, 128).fromAscii("");
    minfo.stepCount = 0;
    minfo.defaultNormalizedValue = 0.0;
    minfo.unitId = kRootUnitId;
    minfo.flags = ParameterInfo::kIsHidden;
    parameters.addParameter(new Parameter(minfo));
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

  userPresetStore_.refreshFromDisk();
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

      double prevParams[morse_plugin::kNumPluginParameters]{};
      std::memcpy(prevParams, cachedState_.plainParams, sizeof(prevParams));
      const uint32_t lockMask = cachedState_.performanceLockMask;

      const int32_t bypassIdx = morse_plugin::paramIdToIndex(morse_plugin::kParamBypass);
      const int32_t syncIdx = morse_plugin::paramIdToIndex(morse_plugin::kParamSync);

      morse_plugin::loadFactoryPresetIntoState(presetIdx, cachedState_);
      cachedState_.plainParams[bypassIdx] = prevParams[bypassIdx];
      cachedState_.plainParams[syncIdx] = prevParams[syncIdx];

      for (int32_t i = 0; i < morse_plugin::kNumPluginParameters; ++i) {
        const uint32_t depId = morse_plugin::paramIndexToId(i);
        if (depId == morse_plugin::kParamBypass ||
            depId == morse_plugin::kParamSync ||
            depId == morse_plugin::kParamFactoryPreset) {
          continue;
        }
        if (morse_plugin::isParamLockedByPerfMask(depId, lockMask)) {
          cachedState_.plainParams[i] = prevParams[i];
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
        componentHandler->restartComponent(Steinberg::Vst::RestartFlags::kParamValuesChanged);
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
          componentHandler->restartComponent(Steinberg::Vst::RestartFlags::kParamValuesChanged);
        }
      }
    }
  }

  return res;
}

// The host caches the first matching slot for each channel/CC, not the
// slot's DSP target, curve or range. Use the same lookup for restore and IMidiMapping.
static int32_t assignedSlot(const morse_plugin::MorseMidiProfileData& profile,
                            uint8_t channel1Based, uint8_t cc) {
  if (!profile.midiEnabled) return -1;
  for (int32_t i = 0; i < profile.slotCount && i < morse_plugin::kMaxMidiSlots; ++i) {
    if (morse_plugin::midiSlotMatchesChannelAndCc(
            profile.slots[i], channel1Based, cc, profile.channelFilter)) {
      return i;
    }
  }
  return -1;
}

static bool midiAssignmentsChanged(const morse_plugin::MorseMidiProfileData& before,
                                   const morse_plugin::MorseMidiProfileData& after) {
  for (uint8_t channel = 1; channel <= 16; ++channel) {
    for (uint8_t cc = 0; cc < 128; ++cc) {
      if (!morse_plugin::isAssignableMidiCc(cc)) continue;
      if (assignedSlot(before, channel, cc) != assignedSlot(after, channel, cc)) return true;
    }
  }
  return false;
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

  const bool refreshMidi = midiAssignmentsChanged(cachedState_.midiProfile, loaded.midiProfile);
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
  if (refreshMidi && componentHandler) {
    componentHandler->restartComponent(Steinberg::Vst::RestartFlags::kMidiCCAssignmentChanged);
  }
  return kResultOk;
}

tresult PLUGIN_API MorseController::getParamStringByValue(
    ParamID id,
    ParamValue valueNormalized,
    String128 string) {
  const uint32_t pid = static_cast<uint32_t>(id);
  if (morse_plugin::isMidiSlotParamId(pid)) {
    char buf[32];
    const int ccVal = std::max(0, std::min(127, static_cast<int>(std::lround(valueNormalized * 127.0))));
    std::snprintf(buf, sizeof(buf), "%d", ccVal);
    UString(string, 128).fromAscii(buf);
    return kResultOk;
  }
  if (morse_plugin::paramIdToIndex(pid) < 0) {
    return kInvalidArgument;
  }
  const double plain = morse_plugin::normalizedToPlain(pid, valueNormalized);
  char buf[128];
  morse_plugin::formatPlainValue(pid, plain, buf, sizeof(buf));
  UString(string, 128).fromAscii(buf);
  return kResultOk;
}

tresult PLUGIN_API MorseController::getParamValueByString(
    ParamID id,
    TChar* string,
    ParamValue& valueNormalized) {
  const uint32_t pid = static_cast<uint32_t>(id);
  if (!string) return kInvalidArgument;
  if (morse_plugin::isMidiSlotParamId(pid)) {
    char ascii[64];
    UString(string, 128).toAscii(ascii, static_cast<int32>(sizeof(ascii)));
    const double v = std::atof(ascii);
    valueNormalized = morse_plugin::clampDouble(v / 127.0, 0.0, 1.0);
    return kResultOk;
  }
  if (morse_plugin::paramIdToIndex(pid) < 0) {
    return kInvalidArgument;
  }
  char ascii[128];
  UString(string, 128).toAscii(ascii, static_cast<int32>(sizeof(ascii)));
  double plain = 0.0;
  if (!morse_plugin::parsePlainValue(pid, ascii, plain)) {
    return kResultFalse;
  }
  valueNormalized = morse_plugin::plainToNormalized(pid, plain);
  return kResultOk;
}

ParamValue PLUGIN_API MorseController::normalizedParamToPlain(
    ParamID id,
    ParamValue valueNormalized) {
  const uint32_t pid = static_cast<uint32_t>(id);
  if (morse_plugin::isMidiSlotParamId(pid)) {
    return morse_plugin::clampDouble(valueNormalized, 0.0, 1.0) * 127.0;
  }
  return morse_plugin::normalizedToPlain(pid, valueNormalized);
}

ParamValue PLUGIN_API MorseController::plainParamToNormalized(
    ParamID id,
    ParamValue plainValue) {
  const uint32_t pid = static_cast<uint32_t>(id);
  if (morse_plugin::isMidiSlotParamId(pid)) {
    return morse_plugin::clampDouble(plainValue / 127.0, 0.0, 1.0);
  }
  return morse_plugin::plainToNormalized(pid, plainValue);
}

tresult PLUGIN_API MorseController::getUnitByBus(
    MediaType type,
    BusDirection dir,
    int32 busIndex,
    int32 channel,
    UnitID& unitId) {
  if (type == Steinberg::Vst::MediaTypes::kEvent &&
      dir == Steinberg::Vst::BusDirections::kInput &&
      busIndex == 0 && channel >= 0 && channel < 16) {
    unitId = kRootUnitId;
    return kResultTrue;
  }
  return EditControllerEx1::getUnitByBus(type, dir, busIndex, channel, unitId);
}

tresult PLUGIN_API MorseController::getMidiControllerAssignment(
    int32 busIndex,
    int16 channel,
    CtrlNumber midiControllerNumber,
    ParamID& id) {
  if (busIndex != 0 || channel < 0 || channel >= 16) {
    return kResultFalse;
  }
  if (!morse_plugin::isAssignableMidiCc(static_cast<int32_t>(midiControllerNumber))) {
    return kResultFalse;
  }
  const int32_t slot = assignedSlot(cachedState_.midiProfile, static_cast<uint8_t>(channel + 1),
                                    static_cast<uint8_t>(midiControllerNumber));
  if (slot < 0) return kResultFalse;
  id = static_cast<ParamID>(morse_plugin::midiSlotIndexToParamId(slot));
  return kResultTrue;
}

tresult PLUGIN_API MorseController::onLiveMIDIControllerInput(
    int32 busIndex,
    int16 channel,
    CtrlNumber midiCC) {
  if (busIndex != 0 || channel < 0 || channel >= 16) {
    return kResultFalse;
  }
  if (!midiLearn_.isArmed()) {
    return kResultFalse;
  }
  const bool changed = midiLearn_.onLiveMidiCc(
      static_cast<uint8_t>(channel + 1),
      static_cast<int32_t>(midiCC),
      cachedState_.midiProfile,
      true);
  if (changed) {
    sendMidiProfileToProcessor(cachedState_.midiProfile);
    notifyObserversFullState();
  }
  notifyObserversMidiLearn();
  return kResultTrue;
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

  if (std::strcmp(id, kMsgIdMidiTelemetrySnapshot) == 0) {
    if (IAttributeList* attrs = message->getAttributes()) {
      const void* data = nullptr;
      uint32 size = 0;
      if (attrs->getBinary(kAttrPayload, data, size) == kResultOk &&
          data && size == sizeof(morse_plugin::MorseMidiTelemetrySnapshot)) {
        std::memcpy(&cachedMidiTelemetry_, data, sizeof(cachedMidiTelemetry_));
        notifyObserversMidiTelemetry();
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

void MorseController::notifyObserversMidiTelemetry() {
  for (auto* obs : observers_) {
    if (obs) obs->onControllerMidiTelemetryReceived(cachedMidiTelemetry_);
  }
}

void MorseController::notifyObserversMidiLearn() {
  for (auto* obs : observers_) {
    if (obs) obs->onControllerMidiLearnChanged(midiLearn_.state());
  }
}

void MorseController::notifyObserversUserPresets() {
  for (auto* obs : observers_) {
    if (obs) obs->onControllerUserPresetsChanged();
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

void MorseController::sendMidiProfileToProcessor(const morse_plugin::MorseMidiProfileData& profile) {
  cachedState_.midiProfile = profile;
  morse_plugin::sanitizeMidiProfile(cachedState_.midiProfile);

  if (auto* msg = allocateMessage()) {
    FReleaser releaser(msg);
    msg->setMessageID(kMsgIdMidiConfigUpdate);
    if (IAttributeList* attrs = msg->getAttributes()) {
      attrs->setBinary(kAttrPayload, &cachedState_.midiProfile, sizeof(cachedState_.midiProfile));
      sendMessage(msg);
    }
  }

  if (componentHandler) {
    componentHandler->restartComponent(Steinberg::Vst::RestartFlags::kMidiCCAssignmentChanged);
  }
  markComponentDirty();
}

void MorseController::sendPerfLockToProcessor(uint32_t lockMask, uint32_t uiFlags) {
  cachedState_.performanceLockMask = lockMask & morse_plugin::kPerfLockAllMask;
  cachedState_.uiFlags = uiFlags & (morse_plugin::kUiFlagPerformanceMode | morse_plugin::kUiFlagGridLocked);

  if (auto* msg = allocateMessage()) {
    FReleaser releaser(msg);
    msg->setMessageID(kMsgIdPerfLockUpdate);
    if (IAttributeList* attrs = msg->getAttributes()) {
      MorsePerfLockMsg payload{};
      payload.lockMask = cachedState_.performanceLockMask;
      payload.uiFlags = cachedState_.uiFlags;
      attrs->setBinary(kAttrPayload, &payload, sizeof(payload));
      sendMessage(msg);
    }
  }
  markComponentDirty();
}

void MorseController::sendUserPresetLoadToProcessor(const morse_plugin::MorseUserPresetDocument& doc) {
  if (auto* msg = allocateMessage()) {
    FReleaser releaser(msg);
    msg->setMessageID(kMsgIdLoadUserPreset);
    if (IAttributeList* attrs = msg->getAttributes()) {
      MorseUserPresetLoadMsg payload{};
      std::memcpy(payload.plainParams, doc.state.plainParams, sizeof(payload.plainParams));
      payload.monoToStereo = doc.state.monoToStereo ? 1 : 0;
      const size_t nLen = std::min(sizeof(payload.presetName) - 1, doc.meta.name.size());
      std::memcpy(payload.presetName, doc.meta.name.data(), nLen);
      payload.presetName[nLen] = '\0';
      std::memcpy(payload.bankAL, doc.state.bankAL, sizeof(payload.bankAL));
      std::memcpy(payload.bankAR, doc.state.bankAR, sizeof(payload.bankAR));
      std::memcpy(payload.bankBL, doc.state.bankBL, sizeof(payload.bankBL));
      std::memcpy(payload.bankBR, doc.state.bankBR, sizeof(payload.bankBR));
      attrs->setBinary(kAttrPayload, &payload, sizeof(payload));
      sendMessage(msg);
    }
  }
}

bool MorseController::handleUserPresetAction(int32_t actionType, int32_t slotIdx, const char* uiName) {
  using Store = morse_plugin::MorseUserPresetStore;
  bool ok = false;
  switch (actionType) {
    case Store::kActionSaveCurrent:
      ok = userPresetStore_.saveCurrent(cachedState_, uiName) >= 0;
      break;
    case Store::kActionLoad: {
      morse_plugin::MorseUserPresetDocument doc{};
      if (userPresetStore_.loadSlot(slotIdx, doc)) {
        updatingDependentParams_ = true;
        Store::applyUserPresetRespectingLocks(doc, cachedState_);
        for (int32_t i = 0; i < morse_plugin::kNumPluginParameters; ++i) {
          const uint32_t pid = morse_plugin::paramIndexToId(i);
          if (pid == morse_plugin::kParamBypass ||
              pid == morse_plugin::kParamSync ||
              pid == morse_plugin::kParamFactoryPreset) {
            continue;
          }
          const double depNorm = morse_plugin::plainToNormalized(pid, cachedState_.plainParams[i]);
          EditControllerEx1::setParamNormalized(pid, depNorm);
        }
        lastChainMode_ = static_cast<int32_t>(std::lround(
            cachedState_.plainParams[morse_plugin::paramIdToIndex(morse_plugin::kParamChain)]));
        updatingDependentParams_ = false;
        sendUserPresetLoadToProcessor(doc);
        notifyObserversFullState();
        if (componentHandler) {
          componentHandler->restartComponent(Steinberg::Vst::RestartFlags::kParamValuesChanged);
        }
        markComponentDirty();
        ok = true;
      }
      break;
    }
    case Store::kActionDuplicate:
      ok = userPresetStore_.duplicateSlot(slotIdx) >= 0;
      break;
    case Store::kActionDelete:
      ok = userPresetStore_.deleteSlot(slotIdx);
      break;
    case Store::kActionToggleFavorite:
      ok = userPresetStore_.toggleFavoriteSlot(slotIdx) >= 0;
      break;
    case Store::kActionRename:
      ok = userPresetStore_.renameSlot(slotIdx, uiName) >= 0;
      break;
    case Store::kActionOverwrite:
      ok = userPresetStore_.overwriteSlot(slotIdx, cachedState_);
      break;
    default:
      break;
  }
  notifyObserversUserPresets();
  return ok;
}

void MorseController::armMidiLearn(
    morse_plugin::MidiTargetKind kind,
    uint32_t targetId,
    morse_plugin::MidiSlotMode mode) {
  midiLearn_.arm(kind, targetId, mode);
  notifyObserversMidiLearn();
}

void MorseController::cancelMidiLearn() {
  midiLearn_.cancel();
  notifyObserversMidiLearn();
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

void MorseController::requestMidiTelemetryFromProcessor() {
  if (auto* msg = allocateMessage()) {
    FReleaser releaser(msg);
    msg->setMessageID(kMsgIdRequestMidiTelemetry);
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
