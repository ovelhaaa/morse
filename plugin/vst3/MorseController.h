#ifndef MORSE_VST3_CONTROLLER_H
#define MORSE_VST3_CONTROLLER_H

#include "MorseParameterDefinitions.h"
#include "MorsePluginState.h"
#include "MorseVersion.h"

#ifdef MORSE_HAS_VST3_SDK
#include "public.sdk/source/vst/vsteditcontroller.h"

namespace morse_vst3 {

class MorseController : public Steinberg::Vst::EditControllerEx1 {
public:
  MorseController() = default;
  ~MorseController() override = default;

  static Steinberg::FUnknown* createInstance(void*) {
    return static_cast<Steinberg::Vst::IEditController*>(new MorseController());
  }

  Steinberg::tresult PLUGIN_API initialize(Steinberg::FUnknown* context) override;
  Steinberg::tresult PLUGIN_API setComponentState(Steinberg::IBStream* state) override;
  Steinberg::tresult PLUGIN_API setParamNormalized(
      Steinberg::Vst::ParamID tag,
      Steinberg::Vst::ParamValue value) override;
  Steinberg::tresult PLUGIN_API getParamStringByValue(
      Steinberg::Vst::ParamID id,
      Steinberg::Vst::ParamValue valueNormalized,
      Steinberg::Vst::String128 string) override;
  Steinberg::tresult PLUGIN_API getParamValueByString(
      Steinberg::Vst::ParamID id,
      Steinberg::Vst::TChar* string,
      Steinberg::Vst::ParamValue& valueNormalized) override;
  Steinberg::Vst::ParamValue PLUGIN_API normalizedParamToPlain(
      Steinberg::Vst::ParamID id,
      Steinberg::Vst::ParamValue valueNormalized) override;
  Steinberg::Vst::ParamValue PLUGIN_API plainParamToNormalized(
      Steinberg::Vst::ParamID id,
      Steinberg::Vst::ParamValue plainValue) override;

#ifdef MORSE_ENABLE_EXPERIMENTAL_GUI
  Steinberg::IPlugView* PLUGIN_API createView(Steinberg::FIDString name) override;
#endif

private:
  int32_t lastExpandedPreset_ = 2; // Default factory preset 03. MORSE CODE (index 2)
  int32_t lastChainMode_ = 0;      // Default Chain A
  bool updatingDependentParams_ = false;
  bool syncingFromComponentState_ = false;
};

} // namespace morse_vst3
#endif /* MORSE_HAS_VST3_SDK */

#endif /* MORSE_VST3_CONTROLLER_H */
