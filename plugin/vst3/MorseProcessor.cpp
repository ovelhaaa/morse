#include "MorseProcessor.h"
#include "MorseStreamUtils.h"
#include "MorseUiMessages.h"

#ifdef MORSE_HAS_VST3_SDK

#include "pluginterfaces/base/ibstream.h"
#include "pluginterfaces/vst/ivstparameterchanges.h"
#include "pluginterfaces/vst/ivstprocesscontext.h"

#include <algorithm>
#include <cstring>
#include <vector>

namespace morse_vst3 {

using namespace Steinberg;
using namespace Steinberg::Vst;

static const FUID kMorseControllerFuid(
    kControllerUid0, kControllerUid1, kControllerUid2, kControllerUid3);

static void clearOutputBusBuffers(AudioBusBuffers& outBus, int32 numSamples) noexcept {
  if (numSamples <= 0 || !outBus.channelBuffers32) return;
  for (int32 ch = 0; ch < outBus.numChannels; ++ch) {
    if (outBus.channelBuffers32[ch]) {
      std::memset(outBus.channelBuffers32[ch], 0, static_cast<size_t>(numSamples) * sizeof(float));
    }
  }
  outBus.silenceFlags = (outBus.numChannels > 0 && outBus.numChannels < 64)
                            ? ((uint64(1) << outBus.numChannels) - 1u)
                            : 0u;
}

MorseProcessor::MorseProcessor() {
  setControllerClass(kMorseControllerFuid);
}

tresult PLUGIN_API MorseProcessor::initialize(FUnknown* context) {
  const tresult result = AudioEffect::initialize(context);
  if (result != kResultOk) return result;

  addAudioInput(STR16("Stereo In"), SpeakerArr::kStereo);
  addAudioOutput(STR16("Stereo Out"), SpeakerArr::kStereo);
  addEventInput(STR16("MIDI In"), 16);
  return kResultOk;
}

tresult PLUGIN_API MorseProcessor::terminate() {
  engine_.release();
  active_ = false;
  processing_ = false;
  return AudioEffect::terminate();
}

tresult PLUGIN_API MorseProcessor::setBusArrangements(
    SpeakerArrangement* inputs,
    int32 numIns,
    SpeakerArrangement* outputs,
    int32 numOuts) {
  if (numIns != 1 || numOuts != 1 || !inputs || !outputs) return kResultFalse;
  const bool inValid = (inputs[0] == SpeakerArr::kStereo || inputs[0] == SpeakerArr::kMono);
  const bool outValid = (outputs[0] == SpeakerArr::kStereo || outputs[0] == SpeakerArr::kMono);
  if (!inValid || !outValid) return kResultFalse;
  // Support Stereo->Stereo, Mono->Mono, and Mono->Stereo
  if (inputs[0] == SpeakerArr::kStereo && outputs[0] == SpeakerArr::kMono) {
    return kResultFalse;
  }
  return AudioEffect::setBusArrangements(inputs, numIns, outputs, numOuts);
}

tresult PLUGIN_API MorseProcessor::canProcessSampleSize(int32 symbolicSampleSize) {
  return symbolicSampleSize == kSample32 ? kResultTrue : kResultFalse;
}

tresult PLUGIN_API MorseProcessor::setupProcessing(ProcessSetup& newSetup) {
  if (newSetup.symbolicSampleSize != kSample32) {
    return kResultFalse;
  }
  currentSampleRate_ = newSetup.sampleRate > 0.0 ? newSetup.sampleRate : 48000.0;
  currentMaxBlockSize_ = newSetup.maxSamplesPerBlock > 0 ? newSetup.maxSamplesPerBlock : 512;
  return AudioEffect::setupProcessing(newSetup);
}

tresult PLUGIN_API MorseProcessor::setActive(TBool state) {
  active_ = (state != 0);
  if (active_) {
    if (!engine_.prepare(currentSampleRate_, currentMaxBlockSize_)) {
      active_ = false;
      return kResultFalse;
    }
  } else {
    processing_ = false;
    engine_.release();
  }
  return AudioEffect::setActive(state);
}

tresult PLUGIN_API MorseProcessor::setProcessing(TBool state) {
  processing_ = (state != 0);
  if (!processing_ && engine_.isPrepared()) {
    // Reset Host Sync continuity tracker across processing pauses so next resume resyncs cleanly
    engine_.reset();
  }
  return kResultOk;
}

uint32 PLUGIN_API MorseProcessor::getLatencySamples() {
  return static_cast<uint32>(engine_.latencySamples());
}

uint32 PLUGIN_API MorseProcessor::getTailSamples() {
  return kNoTail;
}

uint32 PLUGIN_API MorseProcessor::getProcessContextRequirements() {
  return kNeedProjectTimeMusic | kNeedCycleMusic | kNeedTempo | kNeedTransportState;
}

tresult PLUGIN_API MorseProcessor::process(ProcessData& data) {
  // 1. Extract sample-accurate parameter automation & VST3 IMidiMapping slot events (zero-alloc)
  automationQueue_.clear();
  bool hadMidiSlotEmission = false;
  if (data.inputParameterChanges) {
    const int32 numParamsChanged = data.inputParameterChanges->getParameterCount();
    for (int32 i = 0; i < numParamsChanged; ++i) {
      IParamValueQueue* paramQueue = data.inputParameterChanges->getParameterData(i);
      if (!paramQueue) continue;
      const ParamID paramId = paramQueue->getParameterId();
      const int32 numPoints = paramQueue->getPointCount();
      if (morse_plugin::isMidiSlotParamId(static_cast<uint32_t>(paramId))) {
        const int32_t slotIdx =
            morse_plugin::midiSlotParamIdToIndex(static_cast<uint32_t>(paramId));
        for (int32 p = 0; p < numPoints; ++p) {
          ParamValue value = 0.0;
          int32 sampleOffset = 0;
          if (paramQueue->getPoint(p, sampleOffset, value) == kResultTrue) {
            const int32_t beforeCount = automationQueue_.count();
            engine_.processMidiSlotEventOnAudioThread(
                slotIdx,
                value,
                sampleOffset,
                data.numSamples,
                automationQueue_,
                morse_plugin::MidiEventSource::MidiController,
                0);
            if (automationQueue_.count() > beforeCount) {
              hadMidiSlotEmission = true;
            }
          }
        }
      } else {
        for (int32 p = 0; p < numPoints; ++p) {
          ParamValue value = 0.0;
          int32 sampleOffset = 0;
          if (paramQueue->getPoint(p, sampleOffset, value) == kResultTrue) {
            automationQueue_.pushNormalized(
                sampleOffset, static_cast<uint32_t>(paramId), value, data.numSamples);
            if (p == numPoints - 1) {
              engine_.recordDirectHostParamOnAudioThread(
                  static_cast<uint32_t>(paramId),
                  value,
                  morse_plugin::MidiEventSource::HostParamChange);
            }
          }
        }
      }
    }
  }

  // 2. Handle flush-only / zero-frame parameter updates cleanly on the audio thread
  //    (RT-safe, zero allocations, updates persistent Audio->Host mirror!)
  if (data.numInputs == 0 || data.numOutputs == 0 || data.numSamples <= 0) {
    engine_.processParameterFlush(&automationQueue_);
    return kResultOk;
  }

  if (!data.inputs || !data.outputs) {
    engine_.processParameterFlush(&automationQueue_);
    return kResultOk;
  }

  AudioBusBuffers& inBus = data.inputs[0];
  AudioBusBuffers& outBus = data.outputs[0];

  // Defensive validation: only 32-bit float processing is supported
  if (data.symbolicSampleSize != kSample32) {
    return kResultFalse;
  }

  if (!engine_.isPrepared() || inBus.numChannels < 1 || outBus.numChannels < 1 ||
      !inBus.channelBuffers32 || !outBus.channelBuffers32) {
    clearOutputBusBuffers(outBus, data.numSamples);
    engine_.processParameterFlush(&automationQueue_);
    return kResultOk;
  }

  const float* inL = inBus.channelBuffers32[0];
  const float* inR = inBus.numChannels >= 2 ? inBus.channelBuffers32[1] : nullptr;
  float* outL = outBus.channelBuffers32[0];
  float* outR = outBus.numChannels >= 2 ? outBus.channelBuffers32[1] : nullptr;

  if (!inL || !outL) {
    clearOutputBusBuffers(outBus, data.numSamples);
    engine_.processParameterFlush(&automationQueue_);
    return kResultOk;
  }

  morse_plugin::MorseHostContext hostCtx{};
  if (data.processContext) {
    const ProcessContext& pc = *data.processContext;
    hostCtx.valid = true;
    hostCtx.isPlaying = (pc.state & ProcessContext::kPlaying) != 0;
    if ((pc.state & ProcessContext::kTempoValid) != 0) {
      hostCtx.hasTempo = true;
      hostCtx.tempoBpm = pc.tempo;
    }
    if ((pc.state & ProcessContext::kProjectTimeMusicValid) != 0) {
      hostCtx.hasPpq = true;
      hostCtx.ppqPosition = pc.projectTimeMusic;
    }
    if ((pc.state & ProcessContext::kCycleValid) != 0) {
      hostCtx.hasLoop = true;
      hostCtx.loopActive = (pc.state & ProcessContext::kCycleActive) != 0;
      hostCtx.loopStartPpq = pc.cycleStartMusic;
      hostCtx.loopEndPpq = pc.cycleEndMusic;
    }
    hostCtx.hasProjectTimeSamples = true;
    hostCtx.projectTimeSamples = pc.projectTimeSamples;
  }

  const int32_t presetBefore = engine_.lastAppliedFactoryPreset();
  engine_.process(inL, inR, outL, outR, data.numSamples, hostCtx, &automationQueue_);
  const int32_t presetAfter = engine_.lastAppliedFactoryPreset();

  // Report MIDI-slot-emitted canonical parameter updates back to the host/editor
  // via host-allocated outputParameterChanges (strictly RT-safe, zero allocs).
  if (hadMidiSlotEmission && data.outputParameterChanges) {
    const int32_t qCount = automationQueue_.count();
    for (int32_t e = 0; e < qCount; ++e) {
      const auto& ev = automationQueue_.at(e);
      if (ev.fromMidi == 0) continue;
      if (morse_plugin::paramIdToIndex(ev.paramId) < 0) continue;
      const double norm = ev.isPlain ? morse_plugin::plainToNormalized(ev.paramId, ev.value)
                                     : morse_plugin::clampDouble(ev.value, 0.0, 1.0);
      int32 qIdx = 0;
      IParamValueQueue* outQ = data.outputParameterChanges->addParameterData(
          static_cast<ParamID>(ev.paramId), qIdx);
      if (outQ) {
        int32 ptIdx = 0;
        outQ->addPoint(ev.sampleOffset, norm, ptIdx);
      }
    }
  }

  // If host automation or MIDI Program Change switched the factory preset on the audio
  // thread, report the expanded (unlocked) preset parameter values via host-allocated
  // outputParameterChanges so the DAW & editor stay 100% consistent (zero allocs).
  if (presetAfter != presetBefore &&
      presetAfter >= 0 && presetAfter < morse_plugin::kMorseFactoryPresetCount &&
      data.outputParameterChanges) {
    morse_plugin::MorsePluginStateData presetState{};
    morse_plugin::loadFactoryPresetIntoState(presetAfter, presetState);
    const uint32_t lockMask = engine_.audioPerformanceLockMask();
    for (int32_t i = 0; i < morse_plugin::kNumPluginParameters; ++i) {
      const uint32_t depId = morse_plugin::paramIndexToId(i);
      if (depId == morse_plugin::kParamBypass ||
          depId == morse_plugin::kParamSync ||
          depId == morse_plugin::kParamFactoryPreset ||
          morse_plugin::isParamLockedByPerfMask(depId, lockMask)) {
        continue;
      }
      int32 qIdx = 0;
      IParamValueQueue* outQ = data.outputParameterChanges->addParameterData(
          static_cast<ParamID>(depId), qIdx);
      if (outQ) {
        int32 ptIdx = 0;
        const ParamValue norm = morse_plugin::plainToNormalized(depId, presetState.plainParams[i]);
        outQ->addPoint(0, norm, ptIdx);
      }
    }
  }

  // MORSE is purely multiplicative (zero self-oscillation): silent inputs always produce silent outputs
  const uint64 allInSilentMask =
      (inBus.numChannels > 0 && inBus.numChannels < 64)
          ? ((uint64(1) << inBus.numChannels) - 1u)
          : 0u;
  const uint64 allOutSilentMask =
      (outBus.numChannels > 0 && outBus.numChannels < 64)
          ? ((uint64(1) << outBus.numChannels) - 1u)
          : 0u;
  outBus.silenceFlags =
      (allInSilentMask != 0u && (inBus.silenceFlags & allInSilentMask) == allInSilentMask)
          ? allOutSilentMask
          : 0u;

  return kResultOk;
}

tresult PLUGIN_API MorseProcessor::getState(IBStream* state) {
  if (!state) return kInvalidArgument;
  const std::vector<uint8_t> bytes = engine_.getStateBinary();
  return writeAllToIBStream(state, bytes.data(), bytes.size()) ? kResultOk : kResultFalse;
}

tresult PLUGIN_API MorseProcessor::setState(IBStream* state) {
  if (!state) return kInvalidArgument;
  std::vector<uint8_t> bytes;
  if (!readAllFromIBStream(state, bytes)) {
    return kResultFalse;
  }
  // Transactional: engine_.setStateBinary leaves existing state untouched on invalid payload
  const auto status = engine_.setStateBinary(bytes.data(), bytes.size(), true);
  if (status == morse_plugin::StateLoadStatus::Ok) {
    sendFullPatternSync();
    return kResultOk;
  }
  return kResultFalse;
}

void MorseProcessor::sendFullPatternSync() {
  if (auto* msg = allocateMessage()) {
    FReleaser releaser(msg);
    msg->setMessageID(kMsgIdFullPatternSync);
    if (IAttributeList* attrs = msg->getAttributes()) {
      const auto& st = engine_.hostState();
      MorseFullPatternSyncMsg payload{};
      std::memcpy(payload.bankAL, st.bankAL, sizeof(payload.bankAL));
      std::memcpy(payload.bankAR, st.bankAR, sizeof(payload.bankAR));
      std::memcpy(payload.bankBL, st.bankBL, sizeof(payload.bankBL));
      std::memcpy(payload.bankBR, st.bankBR, sizeof(payload.bankBR));
      attrs->setBinary(kAttrPayload, &payload, sizeof(payload));
      sendMessage(msg);
    }
  }
}

void MorseProcessor::sendTelemetrySnapshot() {
  morse_plugin::MorsePluginTelemetry tel{};
  const bool hasTel = engine_.readTelemetry(tel);
  if (auto* msg = allocateMessage()) {
    FReleaser releaser(msg);
    msg->setMessageID(kMsgIdTelemetrySnapshot);
    if (IAttributeList* attrs = msg->getAttributes()) {
      MorseTelemetryMsg payload{};
      if (hasTel) {
        payload.stepIndex = tel.stepIndex;
        payload.playingBank = tel.playingBank;
        payload.pendingBank = tel.pendingBank;
        payload.hostSyncActive = tel.hostSyncActive;
        payload.hostPlaying = tel.hostPlaying;
        payload.stepPhase = tel.stepPhase;
        payload.cycleProgress = tel.cycleProgress;
        payload.effectiveBpm = tel.effectiveBpm;
        payload.envL = tel.envL;
        payload.envR = tel.envR;
      } else {
        payload.effectiveBpm = engine_.getParameterPlain(morse_plugin::kParamBpm);
      }
      attrs->setBinary(kAttrPayload, &payload, sizeof(payload));
      sendMessage(msg);
    }
  }
}

void MorseProcessor::sendMidiTelemetrySnapshot() {
  morse_plugin::MorseMidiTelemetrySnapshot tel{};
  engine_.readMidiTelemetry(tel);
  if (auto* msg = allocateMessage()) {
    FReleaser releaser(msg);
    msg->setMessageID(kMsgIdMidiTelemetrySnapshot);
    if (IAttributeList* attrs = msg->getAttributes()) {
      attrs->setBinary(kAttrPayload, &tel, sizeof(tel));
      sendMessage(msg);
    }
  }
}

tresult PLUGIN_API MorseProcessor::notify(IMessage* message) {
  if (!message) return kInvalidArgument;
  const char* id = message->getMessageID();
  if (!id) return AudioEffect::notify(message);

  if (std::strcmp(id, kMsgIdStepEdit) == 0) {
    if (IAttributeList* attrs = message->getAttributes()) {
      const void* data = nullptr;
      uint32 size = 0;
      if (attrs->getBinary(kAttrPayload, data, size) == kResultOk &&
          data && size == sizeof(MorseStepEditMsg)) {
        MorseStepEditMsg edit{};
        std::memcpy(&edit, data, sizeof(edit));
        morse_plugin::MorsePluginEngine::MorseStepBatchItem item{};
        item.bankIndex = edit.bankIndex;
        item.channelIndex = edit.channelIndex;
        item.stepIndex = edit.stepIndex;
        item.step.enabled = edit.enabled;
        item.step.tieToNext = edit.tieToNext;
        item.step.ratchet = edit.ratchet;
        item.step.level = edit.level;
        item.step.gateOverride = edit.gateOverride;
        engine_.setStepsBatchFromUi(&item, 1);
        return kResultOk;
      }
    }
    return kResultFalse;
  }

  if (std::strcmp(id, kMsgIdStepBatchEdit) == 0) {
    if (IAttributeList* attrs = message->getAttributes()) {
      const void* data = nullptr;
      uint32 size = 0;
      if (attrs->getBinary(kAttrPayload, data, size) == kResultOk &&
          data && size == sizeof(MorseStepBatchEditMsg)) {
        MorseStepBatchEditMsg batch{};
        std::memcpy(&batch, data, sizeof(batch));
        const int32_t safeCount =
            std::min<int32_t>(std::max<int32_t>(0, batch.count), kMaxBatchStepEdits);
        morse_plugin::MorsePluginEngine::MorseStepBatchItem items[kMaxBatchStepEdits]{};
        for (int32_t i = 0; i < safeCount; ++i) {
          const auto& edit = batch.items[i];
          items[i].bankIndex = edit.bankIndex;
          items[i].channelIndex = edit.channelIndex;
          items[i].stepIndex = edit.stepIndex;
          items[i].step.enabled = edit.enabled;
          items[i].step.tieToNext = edit.tieToNext;
          items[i].step.ratchet = edit.ratchet;
          items[i].step.level = edit.level;
          items[i].step.gateOverride = edit.gateOverride;
        }
        engine_.setStepsBatchFromUi(items, safeCount);
        return kResultOk;
      }
    }
    return kResultFalse;
  }

  if (std::strcmp(id, kMsgIdMidiConfigUpdate) == 0) {
    if (IAttributeList* attrs = message->getAttributes()) {
      const void* data = nullptr;
      uint32 size = 0;
      if (attrs->getBinary(kAttrPayload, data, size) == kResultOk &&
          data && size == sizeof(morse_plugin::MorseMidiProfileData)) {
        morse_plugin::MorseMidiProfileData prof{};
        std::memcpy(&prof, data, sizeof(prof));
        engine_.setMidiProfileFromUi(prof);
        return kResultOk;
      }
    }
    return kResultFalse;
  }

  if (std::strcmp(id, kMsgIdPerfLockUpdate) == 0) {
    if (IAttributeList* attrs = message->getAttributes()) {
      const void* data = nullptr;
      uint32 size = 0;
      if (attrs->getBinary(kAttrPayload, data, size) == kResultOk &&
          data && size == sizeof(MorsePerfLockMsg)) {
        MorsePerfLockMsg lockMsg{};
        std::memcpy(&lockMsg, data, sizeof(lockMsg));
        engine_.setPerformanceLockMaskFromUi(lockMsg.lockMask);
        engine_.setUiFlagsFromUi(lockMsg.uiFlags);
        return kResultOk;
      }
    }
    return kResultFalse;
  }

  if (std::strcmp(id, kMsgIdLoadUserPreset) == 0) {
    if (IAttributeList* attrs = message->getAttributes()) {
      const void* data = nullptr;
      uint32 size = 0;
      if (attrs->getBinary(kAttrPayload, data, size) == kResultOk &&
          data && size == sizeof(MorseUserPresetLoadMsg)) {
        MorseUserPresetLoadMsg upMsg{};
        std::memcpy(&upMsg, data, sizeof(upMsg));
        morse_plugin::MorsePluginStateData presetState{};
        morse_plugin::initDefaultPluginState(presetState);
        std::memcpy(presetState.plainParams, upMsg.plainParams, sizeof(presetState.plainParams));
        presetState.monoToStereo = upMsg.monoToStereo ? 1 : 0;
        std::memcpy(presetState.bankAL, upMsg.bankAL, sizeof(presetState.bankAL));
        std::memcpy(presetState.bankAR, upMsg.bankAR, sizeof(presetState.bankAR));
        std::memcpy(presetState.bankBL, upMsg.bankBL, sizeof(presetState.bankBL));
        std::memcpy(presetState.bankBR, upMsg.bankBR, sizeof(presetState.bankBR));
        upMsg.presetName[sizeof(upMsg.presetName) - 1] = '\0';
        engine_.loadUserPresetState(presetState, upMsg.presetName, false);
        return kResultOk;
      }
    }
    return kResultFalse;
  }

  if (std::strcmp(id, kMsgIdRequestFullSync) == 0) {
    sendFullPatternSync();
    return kResultOk;
  }

  if (std::strcmp(id, kMsgIdRequestTelemetry) == 0) {
    sendTelemetrySnapshot();
    return kResultOk;
  }

  if (std::strcmp(id, kMsgIdRequestMidiTelemetry) == 0) {
    sendMidiTelemetrySnapshot();
    return kResultOk;
  }

  return AudioEffect::notify(message);
}

} // namespace morse_vst3

#endif /* MORSE_HAS_VST3_SDK */
