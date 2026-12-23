#ifndef MORSE_PLUGIN_ENGINE_H
#define MORSE_PLUGIN_ENGINE_H

#include "MorseAtomicSnapshot.h"
#include "MorseAutomation.h"
#include "MorseHostSync.h"
#include "MorseParameterDefinitions.h"
#include "MorsePluginState.h"
#include "morse_c_api.h"

#include <atomic>
#include <cstdint>
#include <string>
#include <vector>

namespace morse_plugin {

/**
 * Host-agnostic MORSE native plugin engine (M2.5 hardened).
 *
 * Strictly drives the real GeaStack-generated C++20 DSP via `morse_c_api.h`
 * (`MorseInstance*`) — never uses any manual C++ reimplementation.
 *
 * Lifecycle & Threading Contract:
 *  - `prepare()`, `release()`, `setStateBinary()`, `getStateBinary()`,
 *    `loadFactoryPreset()`, `setParameter*FromUi()`, `setStepFromUi()` run on
 *    non-RT host/UI threads and communicate lock-free with the audio thread via
 *    two wait-free triple buffers:
 *      1) Host -> Audio (`controlMailbox_`): complete snapshots + monotonic
 *         per-parameter & pattern revisions (P0-2 fix: zero pattern loss).
 *      2) Audio -> Host (`persistentMirrorMailbox_`): wait-free mirror of
 *         persistent parameter & preset changes applied via host automation
 *         (P0-1 fix: full persistence in getParameter/getState/UI without
 *         exposing transient playhead or temporary Host Sync tempo).
 *  - `process()` and `processParameterFlush()` run on the real-time audio
 *    thread with ZERO heap allocations and ZERO mutex locks.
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

  struct MorseStepBatchItem {
    int32_t bankIndex = 0;
    int32_t channelIndex = 0; // 0=L, 1=R, 2=both L+R
    int32_t stepIndex = 0;
    MorseStepData step{};
  };

  // Non-RT parameter & preset management (publishes lock-free complete snapshot)
  void loadFactoryPreset(int32_t presetIndex, bool snapSmoothers = false);
  void setParameterPlainFromUi(uint32_t paramId, double plainValue);
  void setParameterNormalizedFromUi(uint32_t paramId, double normalizedValue);
  void setStepFromUi(int32_t bankIndex, int32_t channelIndex, int32_t stepIndex, const MorseStepData& step);
  void setStepsBatchFromUi(const MorseStepBatchItem* items, int32_t count);
  void setMonoToStereoFromUi(bool enabled);

  // Non-RT authoritative reads (wait-free merge from Audio -> Host mirror)
  double getParameterPlain(uint32_t paramId) const noexcept;
  double getParameterNormalized(uint32_t paramId) const noexcept;
  const MorsePluginStateData& hostState() const noexcept {
    syncHostStateFromAudioMirror();
    return hostState_;
  }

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

  // Real-time zero-frame parameter flush (VST3 flush-only process() call, ZERO allocs/locks)
  void processParameterFlush(SampleAccurateAutomationQueue* automationQueue) noexcept;

  // Lock-free UI telemetry reader
  bool readTelemetry(MorsePluginTelemetry& out) const noexcept {
    return telemetryMailbox_.read(out);
  }

  // Diagnostic readbacks (non-RT / test inspection)
  uint64_t hostSyncResyncCount() const noexcept { return hostSync_.resyncCount(); }
  uint64_t audioMirrorPublishCount() const noexcept { return audioMirrorCommitSeq_; }
  int32_t lastAppliedFactoryPreset() const noexcept { return lastAppliedFactoryPreset_; }
  MorseInstance* rawDspHandle() const noexcept { return dsp_; }

private:
  void publishControlSnapshot(bool snapSmoothers, bool resetClock, bool fullStateRestore, bool forceBankSelect);
  void syncHostStateFromAudioMirror() const noexcept;
  void applySnapshotOnAudioThread(const MorseControlSnapshot& snap) noexcept;
  void applySingleParamOnAudioThread(uint32_t paramId, double plainValue, bool fromHostAutomation) noexcept;
  void applyPatternsOnAudioThread(
      const MorseStepData bankAL[kMorseMaxSteps],
      const MorseStepData bankAR[kMorseMaxSteps],
      const MorseStepData bankBL[kMorseMaxSteps],
      const MorseStepData bankBR[kMorseMaxSteps],
      bool forceAll = false) noexcept;
  void applyAutomationEventOnAudioThread(const MorseParamEvent& ev) noexcept;
  void publishPersistentMirrorOnAudioThread() noexcept;

  MorseInstance* dsp_ = nullptr;
  double sampleRate_ = 48000.0;
  int32_t maxBlockFrames_ = 512;

  // Host/UI-side authoritative state (mutable for wait-free mirror merge on const reads)
  mutable MorsePluginStateData hostState_{};
  uint64_t publishGen_ = 0;
  uint64_t hostParamRevisions_[kNumPluginParameters]{};
  uint64_t hostPatternRevision_ = 0;
  uint64_t hostMonoToStereoRevision_ = 0;
  uint64_t hostSnapSmoothersSeq_ = 0;
  uint64_t hostResetClockSeq_ = 0;
  uint64_t hostFullStateRestoreSeq_ = 0;
  uint64_t hostBankSelectForceSeq_ = 0;

  // Host-side cursor of already-merged Audio -> Host mirror updates
  mutable uint64_t lastMergedAudioCommitSeq_ = 0;
  mutable uint64_t lastMergedAudioParamSeq_[kNumPluginParameters]{};
  mutable uint64_t lastMergedAudioPatternSeq_ = 0;
  mutable uint64_t lastMergedAudioMonoToStereoSeq_ = 0;

  // Audio-thread active mirror (mutated exclusively on audio thread or non-RT prepare())
  double audioParams_[kNumPluginParameters]{};
  uint8_t audioMonoToStereo_ = 0;
  MorseStepData audioBankAL_[kMorseMaxSteps]{};
  MorseStepData audioBankAR_[kMorseMaxSteps]{};
  MorseStepData audioBankBL_[kMorseMaxSteps]{};
  MorseStepData audioBankBR_[kMorseMaxSteps]{};

  uint64_t appliedGen_ = 0;
  uint64_t appliedParamRevisions_[kNumPluginParameters]{};
  uint64_t appliedPatternRevision_ = 0;
  uint64_t appliedMonoToStereoRevision_ = 0;
  uint64_t appliedSnapSmoothersSeq_ = 0;
  uint64_t appliedResetClockSeq_ = 0;
  uint64_t appliedFullStateRestoreSeq_ = 0;
  uint64_t appliedBankSelectForceSeq_ = 0;

  uint64_t audioParamSeq_[kNumPluginParameters]{};
  uint64_t audioPatternSeq_ = 0;
  uint64_t audioMonoToStereoSeq_ = 0;
  uint64_t audioMirrorCommitSeq_ = 0;
  bool audioMirrorDirty_ = false;

  int32_t lastAppliedFactoryPreset_ = -1;
  bool audioInitialized_ = false;

  HostSyncTracker hostSync_{};
  TripleBuffer<MorseControlSnapshot> controlMailbox_{};
  mutable TripleBuffer<MorsePersistentAudioMirror> persistentMirrorMailbox_{};
  std::atomic<bool> hasPersistentMirror_{false};
  mutable AtomicTelemetryMailbox telemetryMailbox_{};
};

} // namespace morse_plugin

#endif /* MORSE_PLUGIN_ENGINE_H */
