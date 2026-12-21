#include "MorseProcessor.h"

#ifdef MORSE_HAS_VST3_SDK

#include "base/source/fstreamer.h"
#include "pluginterfaces/base/ibstream.h"
#include "pluginterfaces/vst/ivstparameterchanges.h"
#include "pluginterfaces/vst/ivstprocesscontext.h"

#include <algorithm>
#include <vector>

namespace morse_vst3 {

using namespace Steinberg;
using namespace Steinberg::Vst;

static const FUID kMorseControllerFuid(
    kControllerUid0, kControllerUid1, kControllerUid2, kControllerUid3);

MorseProcessor::MorseProcessor() {
  setControllerClass(kMorseControllerFuid);
}

tresult PLUGIN_API MorseProcessor::initialize(FUnknown* context) {
  const tresult result = AudioEffect::initialize(context);
  if (result != kResultOk) return result;

  addAudioInput(STR16("Stereo In"), SpeakerArr::kStereo);
  addAudioOutput(STR16("Stereo Out"), SpeakerArr::kStereo);
  return kResultOk;
}

tresult PLUGIN_API MorseProcessor::terminate() {
  engine_.release();
  active_ = false;
  return AudioEffect::terminate();
}

tresult PLUGIN_API MorseProcessor::setBusArrangements(
    SpeakerArrangement* inputs,
    int32 numIns,
    SpeakerArrangement* outputs,
    int32 numOuts) {
  if (numIns != 1 || numOuts != 1) return kResultFalse;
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
  currentSampleRate_ = newSetup.sampleRate > 0.0 ? newSetup.sampleRate : 48000.0;
  currentMaxBlockSize_ = newSetup.maxSamplesPerBlock > 0 ? newSetup.maxSamplesPerBlock : 512;
  return AudioEffect::setupProcessing(newSetup);
}

tresult PLUGIN_API MorseProcessor::setActive(TBool state) {
  active_ = (state != 0);
  if (active_) {
    if (!engine_.prepare(currentSampleRate_, currentMaxBlockSize_)) {
      return kResultFalse;
    }
  } else {
    engine_.release();
  }
  return AudioEffect::setActive(state);
}

uint32 PLUGIN_API MorseProcessor::getLatencySamples() {
  return static_cast<uint32>(engine_.latencySamples());
}

uint32 PLUGIN_API MorseProcessor::getTailSamples() {
  return kNoTail;
}

tresult PLUGIN_API MorseProcessor::process(ProcessData& data) {
  // Extract sample-accurate parameter automation events (zero-alloc fixed queue)
  automationQueue_.clear();
  if (data.inputParameterChanges) {
    const int32 numParamsChanged = data.inputParameterChanges->getParameterCount();
    for (int32 i = 0; i < numParamsChanged; ++i) {
      IParamValueQueue* paramQueue = data.inputParameterChanges->getParameterData(i);
      if (!paramQueue) continue;
      const ParamID paramId = paramQueue->getParameterId();
      const int32 numPoints = paramQueue->getPointCount();
      for (int32 p = 0; p < numPoints; ++p) {
        ParamValue value = 0.0;
        int32 sampleOffset = 0;
        if (paramQueue->getPoint(p, sampleOffset, value) == kResultTrue) {
          automationQueue_.pushNormalized(
              sampleOffset, static_cast<uint32_t>(paramId), value, data.numSamples);
        }
      }
    }
  }

  // Handle flush-only / 0-frame parameter updates cleanly
  if (data.numInputs == 0 || data.numOutputs == 0 || data.numSamples <= 0) {
    for (int32 i = 0; i < automationQueue_.count(); ++i) {
      const auto& ev = automationQueue_.at(i);
      engine_.setParameterNormalizedFromUi(ev.paramId, ev.value);
    }
    return kResultOk;
  }

  if (!engine_.isPrepared()) {
    return kResultOk;
  }

  AudioBusBuffers& inBus = data.inputs[0];
  AudioBusBuffers& outBus = data.outputs[0];
  if (inBus.numChannels < 1 || outBus.numChannels < 1 || !inBus.channelBuffers32 || !outBus.channelBuffers32) {
    return kResultOk;
  }

  const float* inL = inBus.channelBuffers32[0];
  const float* inR = inBus.numChannels >= 2 ? inBus.channelBuffers32[1] : nullptr;
  float* outL = outBus.channelBuffers32[0];
  float* outR = outBus.numChannels >= 2 ? outBus.channelBuffers32[1] : nullptr;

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

  engine_.process(inL, inR, outL, outR, data.numSamples, hostCtx, &automationQueue_);
  outBus.silenceFlags = 0;
  return kResultOk;
}

tresult PLUGIN_API MorseProcessor::getState(IBStream* state) {
  if (!state) return kInvalidArgument;
  const std::vector<uint8_t> bytes = engine_.getStateBinary();
  int32 written = 0;
  const tresult res = state->write(
      const_cast<uint8_t*>(bytes.data()), static_cast<int32>(bytes.size()), &written);
  return (res == kResultOk && written == static_cast<int32>(bytes.size())) ? kResultOk : kResultFalse;
}

tresult PLUGIN_API MorseProcessor::setState(IBStream* state) {
  if (!state) return kInvalidArgument;
  std::vector<uint8_t> bytes;
  uint8_t chunk[1024];
  int32 numRead = 0;
  constexpr size_t kMaxStateBytes = 1024 * 1024;
  while (state->read(chunk, static_cast<int32>(sizeof(chunk)), &numRead) == kResultOk && numRead > 0) {
    if (bytes.size() + static_cast<size_t>(numRead) > kMaxStateBytes) {
      return kResultFalse;
    }
    bytes.insert(bytes.end(), chunk, chunk + numRead);
  }
  const auto status = engine_.setStateBinary(bytes.data(), bytes.size(), true);
  return status == morse_plugin::StateLoadStatus::Ok ? kResultOk : kResultFalse;
}

} // namespace morse_vst3

#endif /* MORSE_HAS_VST3_SDK */
