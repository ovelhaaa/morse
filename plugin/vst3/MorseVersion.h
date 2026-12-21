#ifndef MORSE_VST3_VERSION_H
#define MORSE_VST3_VERSION_H

#include <cstdint>

namespace morse_vst3 {

static constexpr const char* kPluginName = "MORSE";
static constexpr const char* kPluginFullName = "MORSE — Rhythmic Tremolo";
static constexpr const char* kPluginVersion = "0.2.0";
static constexpr const char* kPluginVendor = "MORSE Audio Lab";
static constexpr const char* kPluginUrl = "https://github.com/ovelhaaa/morse";
static constexpr const char* kPluginEmail = "mailto:dev@morse-audio.local";
static constexpr const char* kPluginCategory = "Fx|Modulation";

// Deterministic 128-bit VST3 FUIDs (Processor and Controller) for MORSE 0.2.0
static constexpr uint32_t kProcessorUid0 = 0x4D525345u; // 'MRSE'
static constexpr uint32_t kProcessorUid1 = 0x50524F43u; // 'PROC'
static constexpr uint32_t kProcessorUid2 = 0x00020200u; // M2.2 v0.2.0
static constexpr uint32_t kProcessorUid3 = 0x9A7C3E11u;

static constexpr uint32_t kControllerUid0 = 0x4D525345u; // 'MRSE'
static constexpr uint32_t kControllerUid1 = 0x4354524Cu; // 'CTRL'
static constexpr uint32_t kControllerUid2 = 0x00020200u; // M2.2 v0.2.0
static constexpr uint32_t kControllerUid3 = 0x4B82D5F2u;

} // namespace morse_vst3

#endif /* MORSE_VST3_VERSION_H */
