#ifndef MORSE_PLUGIN_ENGINE_H
#define MORSE_PLUGIN_ENGINE_H

#include "MorseAtomicSnapshot.h"
#include "MorseAutomation.h"
#include "MorseHostSync.h"
#include "MorseParameterDefinitions.h"
#include "MorsePluginState.h"
#include "morse_c_api.h"

#include <cstdint>
#include <string>
#include <vector>

namespace morse_plugin {

/**
 * Host-agnostic MORSE native plugin engine (M2.2).
 *
 * Strictly drives the real GeaStack-generated C++20 DSP via `morse_c_api.h`
 * (`MorseInstance*`) — never uses any manual C++ reimplementation.
 *
 * Lifecycle & Threading Contract:
 *  - `prepare()`, `release()`, `setStateBinary()`, `getStateBinary()`,
 *    `loadFactoryPreset()`, `setParameterFromUi()`, `setStepFromUi()` run on
 *    non-RT host/UI threads and publish lock-free snapshots to the audio thread.
 *  - `process()` runs on the real-time audio thread with ZERO heap allocations
 *    and ZERO mutex locks.
 */
class MorsePluginEngine {
public:
  MorsePluginEngine();
  ~MorsePluginEngine();

  MorsePluginEngine(const MorsePluginEngine&) = delete;
  MorsePluginEngine& operator=(const MorsePluginEngine&) = delete;

  // Non-RT lifecycle
  bool prepare(double sampleRate, int32_t maxBlockFrames);
  void release();
  void reset();
  bool isPrepared() const noexcept { return dsp_ != nullptr; }
  double sampleRate() const noexcept { return sampleRate_; }
  int32_t maxBlockFrames() const noexcept { return maxBlockFrames_; }
  int32_t latencySamples() const noexcept { return morse_get_latency_samples(); }

  // Non-RT parameter & preset management (publishes lock-free snapshot)
  void loadFactoryPreset(int32_t presetIndex, bool snapSmoothers = false);
  void setParameterPlainFromUi(uint32_t paramId, double plainValue);
  void setParameterNormalizedFromUi(uint32_t paramId, double normalizedValue);
  void setStepFromUi(int32_t bankIndex, int32_t channelIndex, int32_t stepIndex, const MorseStepData& step);
  void setMonoToStereoFromUi(bool enabled);

  double getParameterPlain(uint32_t paramId) const noexcept;
  double getParameterNormalized(uint32_t paramId) const noexcept;
  const MorsePluginStateData& hostState() const noexcept { return hostState_; }

  // Non-RT state serialization (VST3 setState / getState + Web JSON interchange)
  std::vector<uint8_t> getStateBinary() const;
  StateLoadStatus setStateBinary(const uint8_t* data, size_t size, bool snapSmoothers = true);
  std::string exportWebJson(const char* presetName = "MORSE Plugin State") const;
  bool importWebJson(const std::string& json, bool snapSmoothers = true);

  // Real-time audio processing (ZERO allocations, ZERO locks)
  void process(
      const float* inL,
      const float* inR,
      float* outL,
      float* outR,
      int32_t frames,
      const MorseHostContext& hostCtx,
      SampleAccurateAutomationQueue* automationQueue = nullptr) noexcept;

  // Lock-free UI telemetry reader
  bool readTelemetry(MorsePluginTelemetry& out) const noexcept {
    return telemetryMailbox_.read(out);
  }

  // Diagnostic readbacks (non-RT / test inspection)
  uint64_t hostSyncResyncCount() const noexcept { return hostSync_.resyncCount(); }
  MorseInstance* rawDspHandle() const noexcept { return dsp_; }

private:
  void publishControlSnapshot(bool includePatterns, bool snapSmoothers, bool resetClock);
  void applySnapshotOnAudioThread(const MorseControlSnapshot& snap) noexcept;
  void applySingleParamOnAudioThread(uint32_t paramId, double plainValue) noexcept;
  void applyPatternsOnAudioThread(
      const MorseStepData bankAL[kMorseMaxSteps],
      const MorseStepData bankAR[kMorseMaxSteps],
      const MorseStepData bankBL[kMorseMaxSteps],
      const MorseStepData bankBR[kMorseMaxSteps]) noexcept;
  void syncHostStateFromAudioParams() noexcept;

  MorseInstance* dsp_ = nullptr;
  double sampleRate_ = 48000.0;
  int32_t maxBlockFrames_ = 512;

  // Host/UI-side authoritative state
  MorsePluginStateData hostState_{};
  uint64_t publishGen_ = 0;

  // Audio-thread active mirror (mutated exclusively on audio thread)
  double audioParams_[kNumPluginParameters]{};
  uint8_t audioMonoToStereo_ = 0;
  uint64_t appliedGen_ = 0;
  int32_t lastAppliedFactoryPreset_ = -1;
  bool audioInitialized_ = false;

  HostSyncTracker hostSync_{};
  TripleBuffer<MorseControlSnapshot> controlMailbox_{};
  mutable AtomicTelemetryMailbox telemetryMailbox_{};
};

} // namespace morse_plugin

#endif /* MORSE_PLUGIN_ENGINE_H */
