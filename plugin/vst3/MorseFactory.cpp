#include "MorseController.h"
#include "MorseProcessor.h"
#include "MorseVersion.h"

#ifdef MORSE_HAS_VST3_SDK

#include "public.sdk/source/main/pluginfactory.h"

namespace morse_vst3 {

static const Steinberg::FUID kProcessorFuid(
    kProcessorUid0, kProcessorUid1, kProcessorUid2, kProcessorUid3);
static const Steinberg::FUID kControllerFuid(
    kControllerUid0, kControllerUid1, kControllerUid2, kControllerUid3);

} // namespace morse_vst3

BEGIN_FACTORY_DEF(
    morse_vst3::kPluginVendor,
    morse_vst3::kPluginUrl,
    morse_vst3::kPluginEmail)

  DEF_CLASS2(
      INLINE_UID_FROM_FUID(morse_vst3::kProcessorFuid),
      PClassInfo::kManyInstances,
      kVstAudioEffectClass,
      morse_vst3::kPluginName,
      Steinberg::Vst::kDistributable,
      morse_vst3::kPluginCategory,
      morse_vst3::kPluginVersion,
      kVstVersionString,
      morse_vst3::MorseProcessor::createInstance)

  DEF_CLASS2(
      INLINE_UID_FROM_FUID(morse_vst3::kControllerFuid),
      PClassInfo::kManyInstances,
      kVstComponentControllerClass,
      "MORSE Controller",
      0,
      "",
      morse_vst3::kPluginVersion,
      kVstVersionString,
      morse_vst3::MorseController::createInstance)

END_FACTORY

#endif /* MORSE_HAS_VST3_SDK */
