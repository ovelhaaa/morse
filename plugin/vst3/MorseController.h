#ifndef MORSE_VST3_CONTROLLER_H
#define MORSE_VST3_CONTROLLER_H

#include "MorseParameterDefinitions.h"
#include "MorsePluginState.h"
#include "MorseUiMessages.h"
#include "MorseUserPresetStore.h"
#include "MorseVersion.h"
#include "midi/MorseMidiLearn.h"

#ifdef MORSE_HAS_VST3_SDK
#include "pluginterfaces/vst/ivsteditcontroller.h"
#include "pluginterfaces/vst/ivstmidilearn.h"
#include "public.sdk/source/vst/vsteditcontroller.h"

#include <vector>

namespace morse_vst3 {

class IMorseEditorObserver {
public:
  virtual ~IMorseEditorObserver() = default;
  virtual void onControllerParamChanged(Steinberg::Vst::ParamID id, Steinberg::Vst::ParamValue normValue) = 0;
  virtual void onControllerFullStateSynced(const morse_plugin::MorsePluginStateData& state) = 0;
  virtual void onControllerTelemetryReceived(const MorseTelemetryMsg& telemetry) = 0;
  virtual void onControllerMidiTelemetryReceived(const morse_plugin::MorseMidiTelemetrySnapshot&) {}
  virtual void onControllerMidiLearnChanged(const morse_plugin::MorseMidiLearnState&) {}
  virtual void onControllerUserPresetsChanged() {}
};

class MorseController
    : public Steinberg::Vst::EditControllerEx1,
      public Steinberg::Vst::IMidiMapping,
      public Steinberg::Vst::IMidiLearn {
public:
  MorseController() = default;
  ~MorseController() override = default;

  static Steinberg::FUnknown* createInstance(void*) {
    return static_cast<Steinberg::Vst::IEditController*>(new MorseController());
  }

  DEFINE_INTERFACES
    DEF_INTERFACE(Steinberg::Vst::IMidiMapping)
    DEF_INTERFACE(Steinberg::Vst::IMidiLearn)
  END_DEFINE_INTERFACES(Steinberg::Vst::EditControllerEx1)
  DELEGATE_REFCOUNT(Steinberg::Vst::EditControllerEx1)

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

  // Steinberg IUnitInfo::getUnitByBus — connects MIDI Event Input Bus 0 to Root ProgramList
  Steinberg::tresult PLUGIN_API getUnitByBus(
      Steinberg::Vst::MediaType type,
      Steinberg::Vst::BusDirection dir,
      Steinberg::int32 busIndex,
      Steinberg::int32 channel,
      Steinberg::Vst::UnitID& unitId) override;

  // Steinberg IMidiMapping — exposes active MIDI CC slots to the host without opening raw ports
  Steinberg::tresult PLUGIN_API getMidiControllerAssignment(
      Steinberg::int32 busIndex,
      Steinberg::int16 channel,
      Steinberg::Vst::CtrlNumber midiControllerNumber,
      Steinberg::Vst::ParamID& id) override;

  // Steinberg IMidiLearn — receives live MIDI CC inputs from hosts supporting IMidiLearn
  Steinberg::tresult PLUGIN_API onLiveMIDIControllerInput(
      Steinberg::int32 busIndex,
      Steinberg::int16 channel,
      Steinberg::Vst::CtrlNumber midiCC) override;

#if defined(MORSE_GUI_BACKEND_VSTGUI) || defined(MORSE_GUI_BACKEND_OFFSCREEN) || defined(MORSE_ENABLE_EXPERIMENTAL_GUI)
  Steinberg::IPlugView* PLUGIN_API createView(Steinberg::FIDString name) override;
#endif

  // Editor observer registration & non-RT Processor IMessage helpers
  void addEditorObserver(IMorseEditorObserver* obs);
  void removeEditorObserver(IMorseEditorObserver* obs);

  const morse_plugin::MorsePluginStateData& cachedState() const noexcept { return cachedState_; }
  const MorseTelemetryMsg& cachedTelemetry() const noexcept { return cachedTelemetry_; }
  const morse_plugin::MorseMidiTelemetrySnapshot& cachedMidiTelemetry() const noexcept {
    return cachedMidiTelemetry_;
  }
  const morse_plugin::MorseMidiLearnState& midiLearnState() const noexcept {
    return midiLearn_.state();
  }

  void sendStepEditToProcessor(const MorseStepEditMsg& edit);
  void sendStepBatchEditToProcessor(const MorseStepBatchEditMsg& batch);
  void sendMidiProfileToProcessor(const morse_plugin::MorseMidiProfileData& profile);
  void sendPerfLockToProcessor(uint32_t lockMask, uint32_t uiFlags);
  bool handleUserPresetAction(int32_t actionType, int32_t slotIdx, const char* uiName = nullptr);
  const morse_plugin::MorseUserPresetStore& userPresetStore() const noexcept { return userPresetStore_; }
  morse_plugin::MorseUserPresetStore& userPresetStore() noexcept { return userPresetStore_; }
  void armMidiLearn(
      morse_plugin::MidiTargetKind kind,
      uint32_t targetId,
      morse_plugin::MidiSlotMode mode);
  void cancelMidiLearn();
  void requestFullSyncFromProcessor();
  void requestTelemetryFromProcessor();
  void requestMidiTelemetryFromProcessor();

private:
  void markComponentDirty();
  void sendUserPresetLoadToProcessor(const morse_plugin::MorseUserPresetDocument& doc);
  void notifyObserversParam(Steinberg::Vst::ParamID id, Steinberg::Vst::ParamValue normValue);
  void notifyObserversFullState();
  void notifyObserversTelemetry();
  void notifyObserversMidiTelemetry();
  void notifyObserversMidiLearn();
  void notifyObserversUserPresets();

  morse_plugin::MorsePluginStateData cachedState_{};
  MorseTelemetryMsg cachedTelemetry_{};
  morse_plugin::MorseMidiTelemetrySnapshot cachedMidiTelemetry_{};
  morse_plugin::MorseMidiLearnController midiLearn_{};
  morse_plugin::MorseUserPresetStore userPresetStore_{};
  std::vector<IMorseEditorObserver*> observers_{};

  int32_t lastExpandedPreset_ = 2; // Default factory preset 03. MORSE CODE (index 2)
  int32_t lastChainMode_ = 0;      // Default Chain A
  bool updatingDependentParams_ = false;
  bool syncingFromComponentState_ = false;
};

} // namespace morse_vst3
#endif /* MORSE_HAS_VST3_SDK */

#endif /* MORSE_VST3_CONTROLLER_H */
