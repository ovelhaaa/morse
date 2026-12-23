#ifndef MORSE_VST3_CONTROLLER_H
#define MORSE_VST3_CONTROLLER_H

#include "MorseParameterDefinitions.h"
#include "MorsePluginState.h"
#include "MorseUiMessages.h"
#include "MorseVersion.h"

#ifdef MORSE_HAS_VST3_SDK
#include "public.sdk/source/vst/vsteditcontroller.h"

#include <vector>

namespace morse_vst3 {

class IMorseEditorObserver {
public:
  virtual ~IMorseEditorObserver() = default;
  virtual void onControllerParamChanged(Steinberg::Vst::ParamID id, Steinberg::Vst::ParamValue normValue) = 0;
  virtual void onControllerFullStateSynced(const morse_plugin::MorsePluginStateData& state) = 0;
  virtual void onControllerTelemetryReceived(const MorseTelemetryMsg& telemetry) = 0;
};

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
  Steinberg::tresult PLUGIN_API notify(Steinberg::Vst::IMessage* message) override;

#if defined(MORSE_GUI_BACKEND_VSTGUI) || defined(MORSE_GUI_BACKEND_OFFSCREEN) || defined(MORSE_ENABLE_EXPERIMENTAL_GUI)
  Steinberg::IPlugView* PLUGIN_API createView(Steinberg::FIDString name) override;
#endif

  // Editor observer registration & non-RT Processor IMessage helpers
  void addEditorObserver(IMorseEditorObserver* obs);
  void removeEditorObserver(IMorseEditorObserver* obs);

  const morse_plugin::MorsePluginStateData& cachedState() const noexcept { return cachedState_; }
  const MorseTelemetryMsg& cachedTelemetry() const noexcept { return cachedTelemetry_; }

  void sendStepEditToProcessor(const MorseStepEditMsg& edit);
  void sendStepBatchEditToProcessor(const MorseStepBatchEditMsg& batch);
  void requestFullSyncFromProcessor();
  void requestTelemetryFromProcessor();

private:
  void markComponentDirty();
  void notifyObserversParam(Steinberg::Vst::ParamID id, Steinberg::Vst::ParamValue normValue);
  void notifyObserversFullState();
  void notifyObserversTelemetry();

  morse_plugin::MorsePluginStateData cachedState_{};
  MorseTelemetryMsg cachedTelemetry_{};
  std::vector<IMorseEditorObserver*> observers_{};

  int32_t lastExpandedPreset_ = 2; // Default factory preset 03. MORSE CODE (index 2)
  int32_t lastChainMode_ = 0;      // Default Chain A
  bool updatingDependentParams_ = false;
  bool syncingFromComponentState_ = false;
};

} // namespace morse_vst3
#endif /* MORSE_HAS_VST3_SDK */

#endif /* MORSE_VST3_CONTROLLER_H */
