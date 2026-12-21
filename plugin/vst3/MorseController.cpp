#include "MorseController.h"
#include "MorseStreamUtils.h"

#ifdef MORSE_HAS_VST3_SDK

#include "pluginterfaces/base/ibstream.h"
#include "pluginterfaces/base/ustring.h"

#include <vector>

namespace morse_vst3 {

using namespace Steinberg;
using namespace Steinberg::Vst;

static constexpr ProgramListID kFactoryProgramListId =
    static_cast<ProgramListID>(morse_plugin::kParamFactoryPreset);

tresult PLUGIN_API MorseController::initialize(FUnknown* context) {
  const tresult result = EditControllerEx1::initialize(context);
  if (result != kResultOk) return result;

  // Register Root Unit + 16-preset VST3 ProgramList so DAW preset bars expose
  // all canonical MORSE factory presets cleanly by name.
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
      // Steinberg validator requires kIsBypass to only combine with kCanAutomate
      info.flags = ParameterInfo::kCanAutomate | ParameterInfo::kIsBypass;
    } else if (spec.isProgramChange) {
      info.flags |= ParameterInfo::kIsProgramChange | ParameterInfo::kIsList;
    } else if (spec.scale == morse_plugin::ParamScale::Stepped && spec.stepCount > 1) {
      info.flags |= ParameterInfo::kIsList;
    }
    parameters.addParameter(new Parameter(info));
  }

  return kResultOk;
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

} // namespace morse_vst3

#endif /* MORSE_HAS_VST3_SDK */
