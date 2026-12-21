#include "MorseController.h"

#ifdef MORSE_HAS_VST3_SDK

#include "pluginterfaces/base/ibstream.h"
#include "pluginterfaces/base/ustring.h"

#include <vector>

namespace morse_vst3 {

using namespace Steinberg;
using namespace Steinberg::Vst;

tresult PLUGIN_API MorseController::initialize(FUnknown* context) {
  const tresult result = EditController::initialize(context);
  if (result != kResultOk) return result;

  for (int32_t i = 0; i < morse_plugin::kNumPluginParameters; ++i) {
    const auto& spec = morse_plugin::kParameterSpecs[i];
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
    if (spec.isBypass) info.flags |= ParameterInfo::kIsBypass;
    if (spec.isProgramChange) info.flags |= ParameterInfo::kIsProgramChange;
    if (spec.scale == morse_plugin::ParamScale::Stepped && spec.stepCount > 1) {
      info.flags |= ParameterInfo::kIsList;
    }
    parameters.addParameter(new Parameter(info));
  }

  return kResultOk;
}

tresult PLUGIN_API MorseController::setComponentState(IBStream* state) {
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
  morse_plugin::MorsePluginStateData loaded{};
  if (morse_plugin::deserializePluginStateBinary(bytes.data(), bytes.size(), loaded) !=
      morse_plugin::StateLoadStatus::Ok) {
    return kResultFalse;
  }
  for (int32_t i = 0; i < morse_plugin::kNumPluginParameters; ++i) {
    const uint32_t id = morse_plugin::paramIndexToId(i);
    setParamNormalized(id, morse_plugin::plainToNormalized(id, loaded.plainParams[i]));
  }
  return kResultOk;
}

tresult PLUGIN_API MorseController::getParamStringByValue(
    ParamID id,
    ParamValue valueNormalized,
    String128 string) {
  const double plain = morse_plugin::normalizedToPlain(static_cast<uint32_t>(id), valueNormalized);
  char buf[128];
  morse_plugin::formatPlainValue(static_cast<uint32_t>(id), plain, buf, sizeof(buf));
  UString(string, 128).fromAscii(buf);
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

} // namespace morse_vst3

#endif /* MORSE_HAS_VST3_SDK */
