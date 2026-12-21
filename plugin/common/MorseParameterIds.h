#ifndef MORSE_PARAMETER_IDS_H
#define MORSE_PARAMETER_IDS_H

#include <stdint.h>

namespace morse_plugin {

/**
 * Stable numeric parameter IDs for the MORSE native/VST3 plugin (M2.2).
 * Once published, numeric IDs MUST NEVER be renumbered so DAW project recall
 * and automation lanes remain permanently compatible across plugin versions.
 */
enum MorsePluginParamId : uint32_t {
  kParamBypass = 100,
  kParamSync = 101,
  kParamBpm = 102,
  kParamDivision = 103,
  kParamSteps = 104,
  kParamGate = 105,
  kParamAttack = 106,
  kParamRelease = 107,
  kParamDepth = 108,
  kParamShape = 109,
  kParamSwing = 110,
  kParamMix = 111,
  kParamOutput = 112,
  kParamStereoMode = 113,
  kParamStereoOffset = 114,
  kParamPattern = 115,
  kParamChain = 116,
  kParamQuantize = 117,
  kParamFactoryPreset = 118
};

static constexpr int32_t kNumPluginParameters = 19;
static constexpr uint32_t kFirstParamId = kParamBypass;
static constexpr uint32_t kLastParamId = kParamFactoryPreset;

inline int32_t paramIdToIndex(uint32_t id) {
  if (id < kFirstParamId || id > kLastParamId) return -1;
  return static_cast<int32_t>(id - kFirstParamId);
}

inline uint32_t paramIndexToId(int32_t index) {
  if (index < 0 || index >= kNumPluginParameters) return 0;
  return kFirstParamId + static_cast<uint32_t>(index);
}

} // namespace morse_plugin

#endif /* MORSE_PARAMETER_IDS_H */
