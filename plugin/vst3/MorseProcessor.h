#ifndef MORSE_VST3_PROCESSOR_H
#define MORSE_VST3_PROCESSOR_H

#include "MorsePluginEngine.h"
#include "MorseVersion.h"

#ifdef MORSE_HAS_VST3_SDK
#include "public.sdk/source/vst/vstaudioeffect.h"

namespace morse_vst3 {

class MorseProcessor : public Steinberg::Vst::AudioEffect {
public:
  MorseProcessor();
  ~MorseProcessor() override = default;

  static Steinberg::FUnknown* createInstance(void*) {
    return static_cast<Steinberg::Vst::IAudioProcessor*>(new MorseProcessor());
  }

  Steinberg::tresult PLUGIN_API initialize(Steinberg::FUnknown* context) override;
  Steinberg::tresult PLUGIN_API terminate() override;
  Steinberg::tresult PLUGIN_API setActive(Steinberg::TBool state) override;
  Steinberg::tresult PLUGIN_API setProcessing(Steinberg::TBool state) override;
  Steinberg::tresult PLUGIN_API setupProcessing(Steinberg::Vst::ProcessSetup& newSetup) override;
  Steinberg::tresult PLUGIN_API setBusArrangements(
      Steinberg::Vst::SpeakerArrangement* inputs,
      Steinberg::int32 numIns,
      Steinberg::Vst::SpeakerArrangement* outputs,
      Steinberg::int32 numOuts) override;
  Steinberg::tresult PLUGIN_API canProcessSampleSize(Steinberg::int32 symbolicSampleSize) override;
  Steinberg::uint32 PLUGIN_API getLatencySamples() override;
  Steinberg::uint32 PLUGIN_API getTailSamples() override;
  Steinberg::uint32 PLUGIN_API getProcessContextRequirements() override;
  Steinberg::tresult PLUGIN_API process(Steinberg::Vst::ProcessData& data) override;
  Steinberg::tresult PLUGIN_API setState(Steinberg::IBStream* state) override;
  Steinberg::tresult PLUGIN_API getState(Steinberg::IBStream* state) override;
  Steinberg::tresult PLUGIN_API notify(Steinberg::Vst::IMessage* message) override;

private:
  void sendFullPatternSync();
  void sendTelemetrySnapshot();
  void sendMidiTelemetrySnapshot();

  morse_plugin::MorsePluginEngine engine_{};
  morse_plugin::SampleAccurateAutomationQueue automationQueue_{};
  double currentSampleRate_ = 48000.0;
  int32_t currentMaxBlockSize_ = 512;
  bool active_ = false;
  bool processing_ = false;
};

} // namespace morse_vst3
#endif /* MORSE_HAS_VST3_SDK */

#endif /* MORSE_VST3_PROCESSOR_H */
