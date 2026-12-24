#ifndef MORSE_UI_MESSAGES_H
#define MORSE_UI_MESSAGES_H

#include "MorseAtomicSnapshot.h"
#include "MorseFactoryPresets.h"
#include "midi/MorseMidiTelemetry.h"

#include <cstdint>

namespace morse_vst3 {

/**
 * Non-RT Steinberg VST3 IMessage protocol between MorseController (UI/message thread)
 * and MorseProcessor (message thread `notify()`).
 *
 * Strictly NEVER constructed or dispatched on the audio thread!
 * Processor->Controller telemetry is read wait-free via `engine_.readTelemetry()` /
 * `engine_.readMidiTelemetry()` inside Processor::notify() on the host message thread
 * when requested by the open editor's 30 FPS timer (0 messages when editor is closed!).
 */
static constexpr const char* kMsgIdStepEdit = "MorseStepEdit";
static constexpr const char* kMsgIdStepBatchEdit = "MorseStepBatchEdit";
static constexpr const char* kMsgIdRequestFullSync = "MorseRequestFullSync";
static constexpr const char* kMsgIdFullPatternSync = "MorseFullPatternSync";
static constexpr const char* kMsgIdRequestTelemetry = "MorseRequestTelemetry";
static constexpr const char* kMsgIdTelemetrySnapshot = "MorseTelemetrySnapshot";

// M3.2 MIDI & Performance non-RT messages
static constexpr const char* kMsgIdMidiConfigUpdate = "MorseMidiConfigUpdate";
static constexpr const char* kMsgIdPerfLockUpdate = "MorsePerfLockUpdate";
static constexpr const char* kMsgIdRequestMidiTelemetry = "MorseRequestMidiTelemetry";
static constexpr const char* kMsgIdMidiTelemetrySnapshot = "MorseMidiTelemetrySnapshot";
static constexpr const char* kMsgIdLoadUserPreset = "MorseLoadUserPreset";

static constexpr const char* kAttrPayload = "payload";
static constexpr int32_t kMaxBatchStepEdits = 32;

#pragma pack(push, 1)
struct MorseStepEditMsg {
  int32_t bankIndex = 0;    // 0=A, 1=B
  int32_t channelIndex = 0; // 0=L, 1=R, 2=both L+R
  int32_t stepIndex = 0;    // 0..31
  uint8_t enabled = 0;
  uint8_t tieToNext = 0;
  uint8_t ratchet = 1;
  uint8_t reserved = 0;
  float level = 1.0f;
  float gateOverride = -1.0f;
};

struct MorseStepBatchEditMsg {
  int32_t count = 0; // 1..kMaxBatchStepEdits
  MorseStepEditMsg items[kMaxBatchStepEdits]{};
};

struct MorseFullPatternSyncMsg {
  morse_plugin::MorseStepData bankAL[morse_plugin::kMorseMaxSteps]{};
  morse_plugin::MorseStepData bankAR[morse_plugin::kMorseMaxSteps]{};
  morse_plugin::MorseStepData bankBL[morse_plugin::kMorseMaxSteps]{};
  morse_plugin::MorseStepData bankBR[morse_plugin::kMorseMaxSteps]{};
};

struct MorseTelemetryMsg {
  int32_t stepIndex = 0;
  int32_t playingBank = 0;
  int32_t pendingBank = -1;
  uint8_t hostSyncActive = 0;
  uint8_t hostPlaying = 0;
  uint8_t reserved[2]{};
  double stepPhase = 0.0;
  double cycleProgress = 0.0;
  double effectiveBpm = 120.0;
  double envL = 0.0;
  double envR = 0.0;
};

struct MorsePerfLockMsg {
  uint32_t lockMask = 0u;
  uint32_t uiFlags = 0u;
};

struct MorseUserPresetLoadMsg {
  double plainParams[morse_plugin::kNumPluginParameters]{};
  uint8_t monoToStereo = 0;
  uint8_t reserved[3]{};
  char presetName[64]{};
  morse_plugin::MorseStepData bankAL[morse_plugin::kMorseMaxSteps]{};
  morse_plugin::MorseStepData bankAR[morse_plugin::kMorseMaxSteps]{};
  morse_plugin::MorseStepData bankBL[morse_plugin::kMorseMaxSteps]{};
  morse_plugin::MorseStepData bankBR[morse_plugin::kMorseMaxSteps]{};
};
#pragma pack(pop)

} // namespace morse_vst3

#endif /* MORSE_UI_MESSAGES_H */
