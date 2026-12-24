#include "MorsePluginEngine.h"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace morse_plugin {

MorsePluginEngine::MorsePluginEngine() {
  initDefaultPluginState(hostState_);
  for (int32_t i = 0; i < kNumPluginParameters; ++i) {
    audioParams_[i] = hostState_.plainParams[i];
  }
  audioMonoToStereo_ = hostState_.monoToStereo;
  audioPerfLockMask_ = hostState_.performanceLockMask;
  midiRouter_.setProfile(hostState_.midiProfile);
  std::memcpy(audioBankAL_, hostState_.bankAL, sizeof(audioBankAL_));
  std::memcpy(audioBankAR_, hostState_.bankAR, sizeof(audioBankAR_));
  std::memcpy(audioBankBL_, hostState_.bankBL, sizeof(audioBankBL_));
  std::memcpy(audioBankBR_, hostState_.bankBR, sizeof(audioBankBR_));
  lastAppliedFactoryPreset_ =
      static_cast<int32_t>(std::lround(hostState_.plainParams[paramIdToIndex(kParamFactoryPreset)]));
}

MorsePluginEngine::~MorsePluginEngine() {
  release();
}

bool MorsePluginEngine::prepare(double sampleRate, int32_t maxBlockFrames) {
  // Merge any persisted automation updates from a prior active session before re-preparing
  syncHostStateFromAudioMirror();

  const double safeSr = clampDouble(sampleRate, 8000.0, 384000.0);
  const int32_t safeMaxBlock = std::max<int32_t>(16, std::min<int32_t>(8192, maxBlockFrames));

  release();
  morse_runtime_init();
  dsp_ = morse_create_with_block_size(safeSr, safeMaxBlock);
  if (!dsp_) return false;

  sampleRate_ = safeSr;
  maxBlockFrames_ = safeMaxBlock;
  hostSync_.reset();
  midiRouter_.resetRuntime();
  midiRouter_.setProfile(hostState_.midiProfile);
  pendingRestartCount_ = 0;
  audioInitialized_ = false;

  // Apply full initial state synchronously on prepare() (non-RT setup thread)
  // so the very first audio callback is immediately ready without extra work.
  morse_set_parameter(dsp_, MORSE_PARAM_METERING_ENABLED, 1.0);
  morse_set_parameter(dsp_, MORSE_PARAM_METERING_MODE, 1.0); // PeakOnly (fast)

  for (int32_t i = 0; i < kNumPluginParameters; ++i) {
    hostParamRevisions_[i] += 1;
  }
  hostPatternRevision_ += 1;
  hostMonoToStereoRevision_ += 1;
  hostMidiProfileRevision_ += 1;
  hostPerfLockRevision_ += 1;
  hostSnapSmoothersSeq_ += 1;
  hostResetClockSeq_ += 1;
  hostFullStateRestoreSeq_ += 1;
  hostBankSelectForceSeq_ += 1;

  MorseControlSnapshot initSnap{};
  initSnap.generation = ++publishGen_;
  std::memcpy(initSnap.paramRevisions, hostParamRevisions_, sizeof(initSnap.paramRevisions));
  initSnap.patternRevision = hostPatternRevision_;
  initSnap.monoToStereoRevision = hostMonoToStereoRevision_;
  initSnap.midiProfileRevision = hostMidiProfileRevision_;
  initSnap.perfLockRevision = hostPerfLockRevision_;
  initSnap.snapSmoothersSeq = hostSnapSmoothersSeq_;
  initSnap.resetClockSeq = hostResetClockSeq_;
  initSnap.fullStateRestoreSeq = hostFullStateRestoreSeq_;
  initSnap.bankSelectForceSeq = hostBankSelectForceSeq_;
  std::memcpy(initSnap.plainParams, hostState_.plainParams, sizeof(initSnap.plainParams));
  initSnap.monoToStereo = hostState_.monoToStereo;
  std::memcpy(initSnap.bankAL, hostState_.bankAL, sizeof(initSnap.bankAL));
  std::memcpy(initSnap.bankAR, hostState_.bankAR, sizeof(initSnap.bankAR));
  std::memcpy(initSnap.bankBL, hostState_.bankBL, sizeof(initSnap.bankBL));
  std::memcpy(initSnap.bankBR, hostState_.bankBR, sizeof(initSnap.bankBR));
  initSnap.performanceLockMask = hostState_.performanceLockMask;
  initSnap.midiProfile = hostState_.midiProfile;

  applySnapshotOnAudioThread(initSnap);
  appliedGen_ = initSnap.generation;
  audioMirrorDirty_ = false;
  audioInitialized_ = true;

  // Seed triple buffer cleanly and drain any pre-prepare stale dirty snapshot
  // so block 1 never consumes an older generation and reverts applied*Seq_ counters.
  controlMailbox_.consume();
  controlMailbox_.writeBuffer() = initSnap;
  controlMailbox_.publish();
  controlMailbox_.consume();
  return true;
}

void MorsePluginEngine::release() {
  if (dsp_) {
    morse_destroy(dsp_);
    dsp_ = nullptr;
  }
  hostSync_.reset();
  audioInitialized_ = false;
}

void MorsePluginEngine::reset() {
  hostSync_.reset();
  if (dsp_) {
    morse_reset(dsp_);
    const int32_t chainMode =
        static_cast<int32_t>(std::lround(audioParams_[paramIdToIndex(kParamChain)]));
    if (chainMode < 2) {
      const int bank = audioParams_[paramIdToIndex(kParamPattern)] >= 0.5 ? 1 : 0;
      morse_select_bank(dsp_, bank, 1);
    }
    morse_snap_smoothers(dsp_);
  }
}

void MorsePluginEngine::syncHostStateFromAudioMirror() const noexcept {
  if (!hasPersistentMirror_.load(std::memory_order_acquire)) {
    return;
  }
  persistentMirrorMailbox_.consume();
  const MorsePersistentAudioMirror& m = persistentMirrorMailbox_.readBuffer();
  if (m.commitSeq == 0 || m.commitSeq == lastMergedAudioCommitSeq_) {
    return;
  }

  for (int32_t i = 0; i < kNumPluginParameters; ++i) {
    if (m.paramAudioSeq[i] > lastMergedAudioParamSeq_[i]) {
      // Only merge if the audio thread has already observed our latest UI revision
      // for this parameter (prevents stale audio mirror from reverting a newer UI write).
      if (m.ackUiParamRev[i] == hostParamRevisions_[i]) {
        hostState_.plainParams[i] = sanitizePlainValue(paramIndexToId(i), m.persistentParams[i]);
        lastMergedAudioParamSeq_[i] = m.paramAudioSeq[i];
      }
    }
  }

  if (m.monoToStereoAudioSeq > lastMergedAudioMonoToStereoSeq_) {
    if (m.ackUiMonoToStereoRev == hostMonoToStereoRevision_) {
      hostState_.monoToStereo = m.monoToStereo ? 1 : 0;
      lastMergedAudioMonoToStereoSeq_ = m.monoToStereoAudioSeq;
    }
  }

  if (m.patternAudioSeq > lastMergedAudioPatternSeq_) {
    if (m.ackUiPatternRev == hostPatternRevision_) {
      std::memcpy(hostState_.bankAL, m.bankAL, sizeof(hostState_.bankAL));
      std::memcpy(hostState_.bankAR, m.bankAR, sizeof(hostState_.bankAR));
      std::memcpy(hostState_.bankBL, m.bankBL, sizeof(hostState_.bankBL));
      std::memcpy(hostState_.bankBR, m.bankBR, sizeof(hostState_.bankBR));
      lastMergedAudioPatternSeq_ = m.patternAudioSeq;
    }
  }

  lastMergedAudioCommitSeq_ = m.commitSeq;
}

void MorsePluginEngine::publishControlSnapshot(
    bool snapSmoothers,
    bool resetClock,
    bool fullStateRestore,
    bool forceBankSelect) {
  if (snapSmoothers) hostSnapSmoothersSeq_ += 1;
  if (resetClock) hostResetClockSeq_ += 1;
  if (fullStateRestore) hostFullStateRestoreSeq_ += 1;
  if (forceBankSelect) hostBankSelectForceSeq_ += 1;

  // ALWAYS copy the complete state (all 19 params + all 4 banks + all monotonic revisions)
  // so no subsequent UI edit can ever discard an unconsumed pattern or preset update (P0-2).
  MorseControlSnapshot& buf = controlMailbox_.writeBuffer();
  buf.generation = ++publishGen_;
  std::memcpy(buf.paramRevisions, hostParamRevisions_, sizeof(buf.paramRevisions));
  buf.patternRevision = hostPatternRevision_;
  buf.monoToStereoRevision = hostMonoToStereoRevision_;
  buf.midiProfileRevision = hostMidiProfileRevision_;
  buf.perfLockRevision = hostPerfLockRevision_;
  buf.snapSmoothersSeq = hostSnapSmoothersSeq_;
  buf.resetClockSeq = hostResetClockSeq_;
  buf.fullStateRestoreSeq = hostFullStateRestoreSeq_;
  buf.bankSelectForceSeq = hostBankSelectForceSeq_;
  std::memcpy(buf.plainParams, hostState_.plainParams, sizeof(buf.plainParams));
  buf.monoToStereo = hostState_.monoToStereo;
  std::memcpy(buf.bankAL, hostState_.bankAL, sizeof(buf.bankAL));
  std::memcpy(buf.bankAR, hostState_.bankAR, sizeof(buf.bankAR));
  std::memcpy(buf.bankBL, hostState_.bankBL, sizeof(buf.bankBL));
  std::memcpy(buf.bankBR, hostState_.bankBR, sizeof(buf.bankBR));
  buf.performanceLockMask = hostState_.performanceLockMask;
  buf.midiProfile = hostState_.midiProfile;
  controlMailbox_.publish();
}

void MorsePluginEngine::loadFactoryPreset(int32_t presetIndex, bool snapSmoothers) {
  syncHostStateFromAudioMirror();

  // Always preserve Bypass & Sync across preset switches PLUS any parameter locked
  // in Performance Lock (`hostState_.performanceLockMask`). MIDI profile is NEVER
  // altered by loading a musical preset.
  double prevParams[kNumPluginParameters]{};
  std::memcpy(prevParams, hostState_.plainParams, sizeof(prevParams));
  const uint32_t lockMask = hostState_.performanceLockMask;

  loadFactoryPresetIntoState(presetIndex, hostState_);

  const int32_t bypassIdx = paramIdToIndex(kParamBypass);
  const int32_t syncIdx = paramIdToIndex(kParamSync);
  hostState_.plainParams[bypassIdx] = prevParams[bypassIdx];
  hostState_.plainParams[syncIdx] = prevParams[syncIdx];

  for (int32_t i = 0; i < kNumPluginParameters; ++i) {
    const uint32_t pid = paramIndexToId(i);
    if (i == bypassIdx || i == syncIdx) continue;
    if (isParamLockedByPerfMask(pid, lockMask)) {
      hostState_.plainParams[i] = prevParams[i];
      continue;
    }
    hostParamRevisions_[i] += 1;
  }
  hostPatternRevision_ += 1;
  hostMonoToStereoRevision_ += 1;

  publishControlSnapshot(snapSmoothers, false, false, false);
}

void MorsePluginEngine::loadUserPresetState(
    const MorsePluginStateData& presetState,
    const char* presetName,
    bool snapSmoothers) {
  syncHostStateFromAudioMirror();

  double prevParams[kNumPluginParameters]{};
  std::memcpy(prevParams, hostState_.plainParams, sizeof(prevParams));
  const uint32_t lockMask = hostState_.performanceLockMask;

  MorsePluginStateData clean = presetState;
  sanitizePluginState(clean);

  const int32_t bypassIdx = paramIdToIndex(kParamBypass);
  const int32_t syncIdx = paramIdToIndex(kParamSync);

  for (int32_t i = 0; i < kNumPluginParameters; ++i) {
    const uint32_t pid = paramIndexToId(i);
    if (i == bypassIdx || i == syncIdx || isParamLockedByPerfMask(pid, lockMask)) {
      hostState_.plainParams[i] = prevParams[i];
      continue;
    }
    hostState_.plainParams[i] = clean.plainParams[i];
    hostParamRevisions_[i] += 1;
  }

  hostState_.monoToStereo = clean.monoToStereo;
  std::memcpy(hostState_.bankAL, clean.bankAL, sizeof(hostState_.bankAL));
  std::memcpy(hostState_.bankAR, clean.bankAR, sizeof(hostState_.bankAR));
  std::memcpy(hostState_.bankBL, clean.bankBL, sizeof(hostState_.bankBL));
  std::memcpy(hostState_.bankBR, clean.bankBR, sizeof(hostState_.bankBR));
  setActiveUserPresetNameSafe(hostState_, presetName ? presetName : "User Preset");

  hostPatternRevision_ += 1;
  hostMonoToStereoRevision_ += 1;
  publishControlSnapshot(snapSmoothers, false, false, false);
}

void MorsePluginEngine::setParameterPlainFromUi(uint32_t paramId, double plainValue) {
  syncHostStateFromAudioMirror();

  const int32_t idx = paramIdToIndex(paramId);
  if (idx < 0) return;
  const double safe = sanitizePlainValue(paramId, plainValue);
  if (paramId == kParamFactoryPreset) {
    loadFactoryPreset(static_cast<int32_t>(std::lround(safe)), false);
    return;
  }
  const double prev = hostState_.plainParams[idx];
  hostState_.plainParams[idx] = safe;
  hostParamRevisions_[idx] += 1;

  // Coherent Chain <-> Pattern semantics for single-bank modes (A=0, B=1):
  // explicitly changing Chain to A or B aligns Pattern Bank to that bank.
  if (paramId == kParamChain) {
    const int32_t prevChain = static_cast<int32_t>(std::lround(prev));
    const int32_t nextChain = static_cast<int32_t>(std::lround(safe));
    if (nextChain != prevChain && (nextChain == 0 || nextChain == 1)) {
      const int32_t patternIdx = paramIdToIndex(kParamPattern);
      hostState_.plainParams[patternIdx] = static_cast<double>(nextChain);
      hostParamRevisions_[patternIdx] += 1;
    }
  }

  publishControlSnapshot(false, false, false, false);
}

void MorsePluginEngine::setParameterNormalizedFromUi(uint32_t paramId, double normalizedValue) {
  setParameterPlainFromUi(paramId, normalizedToPlain(paramId, normalizedValue));
}

void MorsePluginEngine::setStepFromUi(
    int32_t bankIndex,
    int32_t channelIndex,
    int32_t stepIndex,
    const MorseStepData& step) {
  MorseStepBatchItem item{};
  item.bankIndex = bankIndex;
  item.channelIndex = channelIndex;
  item.stepIndex = stepIndex;
  item.step = step;
  setStepsBatchFromUi(&item, 1);
}

void MorsePluginEngine::setStepsBatchFromUi(const MorseStepBatchItem* items, int32_t count) {
  if (!items || count <= 0) return;
  syncHostStateFromAudioMirror();

  bool mutated = false;
  for (int32_t i = 0; i < count; ++i) {
    const auto& it = items[i];
    if (it.stepIndex < 0 || it.stepIndex >= kMorseMaxSteps) continue;
    MorseStepData clean = it.step;
    sanitizeStep(clean);
    if (it.bankIndex == 0) {
      if (it.channelIndex == 0 || it.channelIndex == 2) {
        hostState_.bankAL[it.stepIndex] = clean;
        mutated = true;
      }
      if (it.channelIndex == 1 || it.channelIndex == 2) {
        hostState_.bankAR[it.stepIndex] = clean;
        mutated = true;
      }
    } else if (it.bankIndex == 1) {
      if (it.channelIndex == 0 || it.channelIndex == 2) {
        hostState_.bankBL[it.stepIndex] = clean;
        mutated = true;
      }
      if (it.channelIndex == 1 || it.channelIndex == 2) {
        hostState_.bankBR[it.stepIndex] = clean;
        mutated = true;
      }
    }
  }

  if (!mutated) return;
  hostPatternRevision_ += 1;
  publishControlSnapshot(false, false, false, false);
}

void MorsePluginEngine::setMonoToStereoFromUi(bool enabled) {
  syncHostStateFromAudioMirror();

  hostState_.monoToStereo = enabled ? 1 : 0;
  hostMonoToStereoRevision_ += 1;
  publishControlSnapshot(false, false, false, false);
}

void MorsePluginEngine::setMidiProfileFromUi(const MorseMidiProfileData& profile) {
  syncHostStateFromAudioMirror();
  hostState_.midiProfile = profile;
  sanitizeMidiProfile(hostState_.midiProfile);
  hostMidiProfileRevision_ += 1;
  publishControlSnapshot(false, false, false, false);
}

void MorsePluginEngine::loadBuiltinMidiProfileFromUi(BuiltinMidiProfileId id) {
  MorseMidiProfileData p{};
  loadBuiltinMidiProfile(id, p);
  setMidiProfileFromUi(p);
}

void MorsePluginEngine::setPerformanceLockMaskFromUi(uint32_t lockMask) {
  syncHostStateFromAudioMirror();
  hostState_.performanceLockMask = lockMask & kPerfLockAllMask;
  hostPerfLockRevision_ += 1;
  publishControlSnapshot(false, false, false, false);
}

void MorsePluginEngine::setUiFlagsFromUi(uint32_t uiFlags) {
  syncHostStateFromAudioMirror();
  hostState_.uiFlags = uiFlags & (kUiFlagPerformanceMode | kUiFlagGridLocked);
}

void MorsePluginEngine::setActiveUserPresetNameFromUi(const char* name) {
  syncHostStateFromAudioMirror();
  setActiveUserPresetNameSafe(hostState_, name);
}

double MorsePluginEngine::getParameterPlain(uint32_t paramId) const noexcept {
  syncHostStateFromAudioMirror();

  const int32_t idx = paramIdToIndex(paramId);
  if (idx < 0) return 0.0;
  return hostState_.plainParams[idx];
}

double MorsePluginEngine::getParameterNormalized(uint32_t paramId) const noexcept {
  return plainToNormalized(paramId, getParameterPlain(paramId));
}

std::vector<uint8_t> MorsePluginEngine::getStateBinary() const {
  syncHostStateFromAudioMirror();
  return serializePluginStateBinary(hostState_);
}

StateLoadStatus MorsePluginEngine::setStateBinary(
    const uint8_t* data,
    size_t size,
    bool snapSmoothers) {
  MorsePluginStateData loaded{};
  const StateLoadStatus st = deserializePluginStateBinary(data, size, loaded);
  if (st != StateLoadStatus::Ok) {
    return st;
  }
  // Consume any older audio mirror first so restored state strictly supersedes it.
  // Full DAW project restore ALWAYS restores the saved session state faithfully,
  // bypassing any prior in-memory Performance Locks.
  syncHostStateFromAudioMirror();

  hostState_ = loaded;
  for (int32_t i = 0; i < kNumPluginParameters; ++i) {
    hostParamRevisions_[i] += 1;
  }
  hostPatternRevision_ += 1;
  hostMonoToStereoRevision_ += 1;
  hostMidiProfileRevision_ += 1;
  hostPerfLockRevision_ += 1;

  publishControlSnapshot(snapSmoothers, false, true, true);
  return StateLoadStatus::Ok;
}

std::string MorsePluginEngine::exportWebJson(const char* presetName) const {
  syncHostStateFromAudioMirror();
  return exportPluginStateToWebJson(hostState_, presetName);
}

bool MorsePluginEngine::importWebJson(const std::string& json, bool snapSmoothers) {
  MorsePluginStateData loaded{};
  if (!importPluginStateFromWebJson(json, loaded)) return false;
  syncHostStateFromAudioMirror();

  // Preserve current MIDI profile & Performance Lock mask when importing a musical JSON preset
  loaded.midiProfile = hostState_.midiProfile;
  loaded.performanceLockMask = hostState_.performanceLockMask;
  loaded.uiFlags = hostState_.uiFlags;

  hostState_ = loaded;
  for (int32_t i = 0; i < kNumPluginParameters; ++i) {
    hostParamRevisions_[i] += 1;
  }
  hostPatternRevision_ += 1;
  hostMonoToStereoRevision_ += 1;

  publishControlSnapshot(snapSmoothers, false, true, true);
  return true;
}

static inline bool stepDataEqual(const MorseStepData& a, const MorseStepData& b) noexcept {
  return a.enabled == b.enabled &&
         a.tieToNext == b.tieToNext &&
         a.ratchet == b.ratchet &&
         a.level == b.level &&
         a.gateOverride == b.gateOverride;
}

void MorsePluginEngine::applyPatternsOnAudioThread(
    const MorseStepData bankAL[kMorseMaxSteps],
    const MorseStepData bankAR[kMorseMaxSteps],
    const MorseStepData bankBL[kMorseMaxSteps],
    const MorseStepData bankBR[kMorseMaxSteps],
    bool forceAll) noexcept {
  const bool pushAll = forceAll || !audioInitialized_;
  for (int32_t i = 0; i < kMorseMaxSteps; ++i) {
    if (pushAll || !stepDataEqual(audioBankAL_[i], bankAL[i])) {
      audioBankAL_[i] = bankAL[i];
      if (dsp_) {
        morse_set_step(dsp_, 0, 0, i, bankAL[i].enabled, bankAL[i].tieToNext,
                       bankAL[i].level, bankAL[i].ratchet, bankAL[i].gateOverride);
      }
    }
    if (pushAll || !stepDataEqual(audioBankAR_[i], bankAR[i])) {
      audioBankAR_[i] = bankAR[i];
      if (dsp_) {
        morse_set_step(dsp_, 0, 1, i, bankAR[i].enabled, bankAR[i].tieToNext,
                       bankAR[i].level, bankAR[i].ratchet, bankAR[i].gateOverride);
      }
    }
    if (pushAll || !stepDataEqual(audioBankBL_[i], bankBL[i])) {
      audioBankBL_[i] = bankBL[i];
      if (dsp_) {
        morse_set_step(dsp_, 1, 0, i, bankBL[i].enabled, bankBL[i].tieToNext,
                       bankBL[i].level, bankBL[i].ratchet, bankBL[i].gateOverride);
      }
    }
    if (pushAll || !stepDataEqual(audioBankBR_[i], bankBR[i])) {
      audioBankBR_[i] = bankBR[i];
      if (dsp_) {
        morse_set_step(dsp_, 1, 1, i, bankBR[i].enabled, bankBR[i].tieToNext,
                       bankBR[i].level, bankBR[i].ratchet, bankBR[i].gateOverride);
      }
    }
  }
}

void MorsePluginEngine::applySingleParamOnAudioThread(
    uint32_t paramId,
    double plainValue,
    bool fromHostAutomation) noexcept {
  const int32_t idx = paramIdToIndex(paramId);
  if (idx < 0) return;

  const double v = sanitizePlainValue(paramId, plainValue);
  audioParams_[idx] = v;

  if (fromHostAutomation) {
    audioParamSeq_[idx] += 1;
    audioMirrorDirty_ = true;
  }

  switch (paramId) {
    case kParamBypass:
      if (dsp_) morse_set_parameter(dsp_, MORSE_PARAM_BYPASS, v >= 0.5 ? 1.0 : 0.0);
      break;
    case kParamSync:
      // Applied by HostSyncTracker during process()
      break;
    case kParamBpm:
      if (dsp_) morse_set_parameter(dsp_, MORSE_PARAM_BPM, v);
      break;
    case kParamDivision:
      if (dsp_) morse_set_parameter(dsp_, MORSE_PARAM_DIVISION, v);
      break;
    case kParamSteps:
      if (dsp_) morse_set_parameter(dsp_, MORSE_PARAM_LENGTH, v);
      break;
    case kParamGate:
      if (dsp_) morse_set_parameter(dsp_, MORSE_PARAM_GATE, v);
      break;
    case kParamAttack:
      if (dsp_) morse_set_parameter(dsp_, MORSE_PARAM_ATTACK_MS, v);
      break;
    case kParamRelease:
      if (dsp_) morse_set_parameter(dsp_, MORSE_PARAM_RELEASE_MS, v);
      break;
    case kParamDepth:
      if (dsp_) morse_set_parameter(dsp_, MORSE_PARAM_DEPTH, v);
      break;
    case kParamShape:
      if (dsp_) morse_set_parameter(dsp_, MORSE_PARAM_SHAPE, v);
      break;
    case kParamSwing:
      if (dsp_) morse_set_parameter(dsp_, MORSE_PARAM_SWING, v);
      break;
    case kParamMix:
      if (dsp_) morse_set_parameter(dsp_, MORSE_PARAM_MIX, v);
      break;
    case kParamOutput:
      if (dsp_) morse_set_parameter(dsp_, MORSE_PARAM_OUTPUT_DB, v);
      break;
    case kParamStereoMode:
      if (dsp_) morse_set_parameter(dsp_, MORSE_PARAM_STEREO_MODE, v);
      break;
    case kParamStereoOffset:
      if (dsp_) morse_set_parameter(dsp_, MORSE_PARAM_STEREO_OFFSET, v);
      break;
    case kParamPattern: {
      if (dsp_) {
        const int bank = v >= 0.5 ? 1 : 0;
        const int forceImmediate =
            audioParams_[paramIdToIndex(kParamQuantize)] >= 0.5 ? 0 : 1;
        morse_select_bank(dsp_, bank, forceImmediate);
      }
      break;
    }
    case kParamChain:
      if (dsp_) morse_set_parameter(dsp_, MORSE_PARAM_CHAIN_MODE, v);
      break;
    case kParamQuantize:
      if (dsp_) morse_set_parameter(dsp_, MORSE_PARAM_QUANTIZE_BANK_SWITCH, v >= 0.5 ? 1.0 : 0.0);
      break;
    case kParamFactoryPreset: {
      const int32_t presetIdx = static_cast<int32_t>(std::lround(v));
      if (presetIdx != lastAppliedFactoryPreset_ &&
          presetIdx >= 0 && presetIdx < kMorseFactoryPresetCount) {
        lastAppliedFactoryPreset_ = presetIdx;
        const MorseFactoryPresetData& p = kMorseFactoryPresets[presetIdx];
        auto applyIfUnlocked = [this, fromHostAutomation](uint32_t pid, double pv) {
          if (!isParamLockedByPerfMask(pid, audioPerfLockMask_)) {
            applySingleParamOnAudioThread(pid, pv, fromHostAutomation);
          }
        };
        applyIfUnlocked(kParamBpm, p.bpm);
        applyIfUnlocked(kParamDivision, static_cast<double>(p.divisionIndex));
        applyIfUnlocked(kParamSteps, static_cast<double>(p.length));
        applyIfUnlocked(kParamSwing, p.swing);
        applyIfUnlocked(kParamGate, p.gate);
        applyIfUnlocked(kParamAttack, p.attackMs);
        applyIfUnlocked(kParamRelease, p.releaseMs);
        applyIfUnlocked(kParamDepth, p.depth);
        applyIfUnlocked(kParamShape, static_cast<double>(p.shapeId));
        applyIfUnlocked(kParamOutput, p.outputDb);
        applyIfUnlocked(kParamMix, p.mix);
        applyIfUnlocked(kParamStereoMode, static_cast<double>(p.stereoModeId));
        applyIfUnlocked(kParamStereoOffset, static_cast<double>(p.stereoOffset));
        applyIfUnlocked(kParamQuantize, p.quantizeBankSwitch ? 1.0 : 0.0);
        applyIfUnlocked(kParamChain, static_cast<double>(p.chainModeId));
        applyIfUnlocked(kParamPattern, (p.chainModeId == 1) ? 1.0 : 0.0);
        audioMonoToStereo_ = p.monoToStereo ? 1 : 0;
        if (dsp_) {
          morse_set_parameter(dsp_, MORSE_PARAM_MONO_TO_STEREO, audioMonoToStereo_ ? 1.0 : 0.0);
        }
        applyPatternsOnAudioThread(p.bankAL, p.bankAR, p.bankBL, p.bankBR);
        if (fromHostAutomation) {
          audioMonoToStereoSeq_ += 1;
          audioPatternSeq_ += 1;
          audioMirrorDirty_ = true;
        }
      }
      break;
    }
    default:
      break;
  }
}

void MorsePluginEngine::applySnapshotOnAudioThread(const MorseControlSnapshot& snap) noexcept {
  const bool fullRestore = (snap.fullStateRestoreSeq > appliedFullStateRestoreSeq_);
  const bool snapSmoothers = (snap.snapSmoothersSeq > appliedSnapSmoothersSeq_);
  const bool resetClock = (snap.resetClockSeq > appliedResetClockSeq_);
  const bool forceBank = (snap.bankSelectForceSeq > appliedBankSelectForceSeq_);

  const int32_t presetIdxSlot = paramIdToIndex(kParamFactoryPreset);
  const int32_t patternIdxSlot = paramIdToIndex(kParamPattern);
  const int32_t quantizeIdxSlot = paramIdToIndex(kParamQuantize);
  const int32_t chainIdxSlot = paramIdToIndex(kParamChain);

  // Capture which parameters changed from UI/host BEFORE advancing appliedParamRevisions_
  // so Pickup / Soft Takeover re-arms reliably on any external edit.
  bool paramChangedFromUi[kNumPluginParameters]{};
  for (int32_t i = 0; i < kNumPluginParameters; ++i) {
    paramChangedFromUi[i] =
        fullRestore || (snap.paramRevisions[i] > appliedParamRevisions_[i]);
  }

  // Record active preset index when updated by UI/restore without re-triggering preset expansion
  if (fullRestore || snap.paramRevisions[presetIdxSlot] > appliedParamRevisions_[presetIdxSlot]) {
    lastAppliedFactoryPreset_ =
        static_cast<int32_t>(std::lround(snap.plainParams[presetIdxSlot]));
    audioParams_[presetIdxSlot] = static_cast<double>(lastAppliedFactoryPreset_);
    appliedParamRevisions_[presetIdxSlot] = snap.paramRevisions[presetIdxSlot];
  }

  // Apply only parameters whose UI revision actually advanced (or all on full restore).
  // This guarantees a UI edit to Parameter B NEVER overwrites Parameter A previously
  // modified by host automation (P0-1).
  for (int32_t i = 0; i < kNumPluginParameters; ++i) {
    if (i == presetIdxSlot || i == patternIdxSlot || i == quantizeIdxSlot || i == chainIdxSlot) {
      continue;
    }
    if (fullRestore || snap.paramRevisions[i] > appliedParamRevisions_[i]) {
      applySingleParamOnAudioThread(paramIndexToId(i), snap.plainParams[i], false);
      appliedParamRevisions_[i] = snap.paramRevisions[i];
    }
  }

  // Apply Quantize and Chain before Pattern Bank selection
  if (fullRestore || snap.paramRevisions[quantizeIdxSlot] > appliedParamRevisions_[quantizeIdxSlot]) {
    applySingleParamOnAudioThread(kParamQuantize, snap.plainParams[quantizeIdxSlot], false);
    appliedParamRevisions_[quantizeIdxSlot] = snap.paramRevisions[quantizeIdxSlot];
  }
  if (fullRestore || snap.paramRevisions[chainIdxSlot] > appliedParamRevisions_[chainIdxSlot]) {
    applySingleParamOnAudioThread(kParamChain, snap.plainParams[chainIdxSlot], false);
    appliedParamRevisions_[chainIdxSlot] = snap.paramRevisions[chainIdxSlot];
  }

  if (fullRestore || snap.monoToStereoRevision > appliedMonoToStereoRevision_) {
    audioMonoToStereo_ = snap.monoToStereo ? 1 : 0;
    if (dsp_) {
      morse_set_parameter(dsp_, MORSE_PARAM_MONO_TO_STEREO, audioMonoToStereo_ ? 1.0 : 0.0);
    }
    appliedMonoToStereoRevision_ = snap.monoToStereoRevision;
  }

  // Always apply complete patterns whenever patternRevision advanced (P0-2)
  if (fullRestore || snap.patternRevision > appliedPatternRevision_) {
    applyPatternsOnAudioThread(snap.bankAL, snap.bankAR, snap.bankBL, snap.bankBR, fullRestore);
    appliedPatternRevision_ = snap.patternRevision;
  }

  // Reset clock & transport BEFORE applying explicit Pattern Bank selection so
  // sequencerReset() (which sets _playingBank = _chainSeq0) never clobbers a
  // manual Bank A/B override (M2.6 fix).
  if (resetClock && dsp_) {
    morse_reset(dsp_);
    morse_play(dsp_);
  }

  if (fullRestore || forceBank || resetClock ||
      snap.paramRevisions[patternIdxSlot] > appliedParamRevisions_[patternIdxSlot]) {
    const double bankVal = sanitizePlainValue(kParamPattern, snap.plainParams[patternIdxSlot]);
    audioParams_[patternIdxSlot] = bankVal;
    if (dsp_) {
      const int32_t chainMode = static_cast<int32_t>(std::lround(audioParams_[chainIdxSlot]));
      const bool patternExplicitlyChanged =
          (snap.paramRevisions[patternIdxSlot] > appliedParamRevisions_[patternIdxSlot]);
      // On active multi-bank chains (AB/AABB/AAAB/ABBA), only override bank if
      // Pattern was explicitly changed (not merely on clock reset).
      if (chainMode < 2 || patternExplicitlyChanged || fullRestore || forceBank) {
        if (resetClock || snapSmoothers || forceBank || fullRestore) {
          morse_select_bank(dsp_, bankVal >= 0.5 ? 1 : 0, 1);
        } else {
          const int forceImmediate = audioParams_[quantizeIdxSlot] >= 0.5 ? 0 : 1;
          morse_select_bank(dsp_, bankVal >= 0.5 ? 1 : 0, forceImmediate);
        }
      }
    }
    appliedParamRevisions_[patternIdxSlot] =
        std::max(appliedParamRevisions_[patternIdxSlot], snap.paramRevisions[patternIdxSlot]);
  }

  if (fullRestore || snap.midiProfileRevision > appliedMidiProfileRevision_) {
    midiRouter_.setProfile(snap.midiProfile);
    appliedMidiProfileRevision_ = snap.midiProfileRevision;
  }
  if (fullRestore || snap.perfLockRevision > appliedPerfLockRevision_) {
    audioPerfLockMask_ = snap.performanceLockMask & kPerfLockAllMask;
    appliedPerfLockRevision_ = snap.perfLockRevision;
  }

  for (int32_t i = 0; i < kNumPluginParameters; ++i) {
    if (paramChangedFromUi[i]) {
      midiRouter_.notifyParameterEditedExternally(paramIndexToId(i));
    }
  }

  if (snapSmoothers && dsp_) {
    morse_snap_smoothers(dsp_);
  }

  appliedFullStateRestoreSeq_ = std::max(appliedFullStateRestoreSeq_, snap.fullStateRestoreSeq);
  appliedSnapSmoothersSeq_ = std::max(appliedSnapSmoothersSeq_, snap.snapSmoothersSeq);
  appliedResetClockSeq_ = std::max(appliedResetClockSeq_, snap.resetClockSeq);
  appliedBankSelectForceSeq_ = std::max(appliedBankSelectForceSeq_, snap.bankSelectForceSeq);
}

void MorsePluginEngine::handleMidiActionOutputOnAudioThread(
    const MorseMidiActionOutput& out,
    int32_t sampleOffset,
    int32_t blockFrames,
    SampleAccurateAutomationQueue& automationQueue) noexcept {
  if (out.emitParam) {
    automationQueue.pushNormalized(sampleOffset, out.paramId, out.paramNormalized, blockFrames, true);
  }
  if (out.restartPattern) {
    int32_t clamped = sampleOffset < 0 ? 0 : sampleOffset;
    if (blockFrames > 0 && clamped >= blockFrames) clamped = blockFrames - 1;
    else if (blockFrames <= 0) clamped = 0;
    // Deduplicate identical offset & insert sorted into fixed-capacity zero-alloc queue
    bool exists = false;
    for (int32_t i = 0; i < pendingRestartCount_; ++i) {
      if (pendingRestartOffsets_[i] == clamped) {
        exists = true;
        break;
      }
    }
    if (!exists && pendingRestartCount_ < kMaxPendingMidiRestarts) {
      int32_t pos = pendingRestartCount_++;
      while (pos > 0 && pendingRestartOffsets_[pos - 1] > clamped) {
        pendingRestartOffsets_[pos] = pendingRestartOffsets_[pos - 1];
        --pos;
      }
      pendingRestartOffsets_[pos] = clamped;
    }
  }
}

void MorsePluginEngine::processMidiSlotEventOnAudioThread(
    int32_t slotIdx,
    double inputNorm,
    int32_t sampleOffset,
    int32_t blockFrames,
    SampleAccurateAutomationQueue& automationQueue,
    MidiEventSource source,
    uint8_t confirmedChannel) noexcept {
  const MorseMidiActionOutput out = midiRouter_.processSlotValue(
      slotIdx, inputNorm, sampleOffset, sampleRate_, audioParams_, audioPerfLockMask_, source, confirmedChannel);
  handleMidiActionOutputOnAudioThread(out, sampleOffset, blockFrames, automationQueue);
}

void MorsePluginEngine::processRawMidiCcOnAudioThread(
    uint8_t channel1Based,
    uint8_t cc,
    uint8_t value7,
    int32_t sampleOffset,
    int32_t blockFrames,
    SampleAccurateAutomationQueue& automationQueue,
    MidiEventSource source) noexcept {
  const MorseMidiActionOutput out = midiRouter_.processRawMidiCc(
      channel1Based, cc, value7, sampleOffset, sampleRate_, audioParams_, audioPerfLockMask_, source);
  handleMidiActionOutputOnAudioThread(out, sampleOffset, blockFrames, automationQueue);
}

void MorsePluginEngine::processProgramChangeOnAudioThread(
    uint8_t channel1Based,
    int32_t programNumber,
    int32_t sampleOffset,
    int32_t blockFrames,
    SampleAccurateAutomationQueue& automationQueue,
    MidiEventSource source) noexcept {
  const MorseMidiActionOutput out =
      midiRouter_.processProgramChange(channel1Based, programNumber, source);
  handleMidiActionOutputOnAudioThread(out, sampleOffset, blockFrames, automationQueue);
}

void MorsePluginEngine::recordDirectHostParamOnAudioThread(
    uint32_t paramId,
    double normalizedValue,
    MidiEventSource source) noexcept {
  midiRouter_.recordDirectHostParamEvent(paramId, normalizedValue, source);
  midiRouter_.notifyParameterEditedExternally(paramId);
}

void MorsePluginEngine::publishMidiTelemetryOnAudioThread() noexcept {
  if (!midiRouter_.isTelemetryDirty()) return;
  midiTelemetryMailbox_.publish(midiRouter_.telemetry());
  midiRouter_.clearTelemetryDirty();
}

void MorsePluginEngine::applyAutomationEventOnAudioThread(const MorseParamEvent& ev) noexcept {
  const double plain =
      ev.isPlain ? sanitizePlainValue(ev.paramId, ev.value)
                 : normalizedToPlain(ev.paramId, ev.value);
  applySingleParamOnAudioThread(ev.paramId, plain, true);
}

void MorsePluginEngine::publishPersistentMirrorOnAudioThread() noexcept {
  if (!audioMirrorDirty_) return;

  MorsePersistentAudioMirror& dst = persistentMirrorMailbox_.writeBuffer();
  dst.commitSeq = ++audioMirrorCommitSeq_;
  std::memcpy(dst.paramAudioSeq, audioParamSeq_, sizeof(dst.paramAudioSeq));
  std::memcpy(dst.ackUiParamRev, appliedParamRevisions_, sizeof(dst.ackUiParamRev));
  std::memcpy(dst.persistentParams, audioParams_, sizeof(dst.persistentParams));

  dst.monoToStereoAudioSeq = audioMonoToStereoSeq_;
  dst.ackUiMonoToStereoRev = appliedMonoToStereoRevision_;
  dst.monoToStereo = audioMonoToStereo_;

  dst.patternAudioSeq = audioPatternSeq_;
  dst.ackUiPatternRev = appliedPatternRevision_;
  std::memcpy(dst.bankAL, audioBankAL_, sizeof(dst.bankAL));
  std::memcpy(dst.bankAR, audioBankAR_, sizeof(dst.bankAR));
  std::memcpy(dst.bankBL, audioBankBL_, sizeof(dst.bankBL));
  std::memcpy(dst.bankBR, audioBankBR_, sizeof(dst.bankBR));

  persistentMirrorMailbox_.publish();
  hasPersistentMirror_.store(true, std::memory_order_release);
  audioMirrorDirty_ = false;
}

void MorsePluginEngine::processParameterFlush(
    SampleAccurateAutomationQueue* automationQueue) noexcept {
  // 1. Wait-free consume of any pending UI/state snapshot (strict monotonic generation guard)
  if (controlMailbox_.consume()) {
    const MorseControlSnapshot& snap = controlMailbox_.readBuffer();
    if (snap.generation > appliedGen_) {
      applySnapshotOnAudioThread(snap);
      appliedGen_ = snap.generation;
    }
  }

  // 2. Apply all flushed automation events + any overflow final fallbacks
  if (automationQueue && (automationQueue->count() > 0 || automationQueue->totalPushedCount() > 0)) {
    automationQueue->sortBySampleOffset();
    const int32_t eventCount = automationQueue->count();
    for (int32_t i = 0; i < eventCount; ++i) {
      applyAutomationEventOnAudioThread(automationQueue->at(i));
    }
    for (int32_t p = 0; p < kNumPluginParameters; ++p) {
      if (automationQueue->hasFallbackFinal(p)) {
        applyAutomationEventOnAudioThread(automationQueue->fallbackFinal(p));
      }
    }
  }

  // 2b. Apply any MIDI Restart Pattern triggers flushed on zero-frame call
  if (pendingRestartCount_ > 0) {
    pendingRestartCount_ = 0;
    if (dsp_) {
      const int32_t chainMode = static_cast<int32_t>(std::lround(audioParams_[paramIdToIndex(kParamChain)]));
      const int bank = audioParams_[paramIdToIndex(kParamPattern)] >= 0.5 ? 1 : 0;
      morse_set_musical_position(dsp_, 0, 0.0, 0, chainMode < 2 ? bank : 0, 0);
    }
  }

  // 3. Publish reverse Audio -> Host persistent mirror & MIDI telemetry if mutated
  publishPersistentMirrorOnAudioThread();
  publishMidiTelemetryOnAudioThread();
}

void MorsePluginEngine::process(
    const float* inL,
    const float* inR,
    float* outL,
    float* outR,
    int32_t frames,
    const MorseHostContext& hostCtx,
    SampleAccurateAutomationQueue* automationQueue) noexcept {
  // Handle zero-frame parameter flush cleanly (S12)
  if (frames <= 0) {
    processParameterFlush(automationQueue);
    return;
  }

  // Defensive safety for unprepared engine or null audio buffers
  if (!dsp_ || !outL) {
    if (outL) std::memset(outL, 0, static_cast<size_t>(frames) * sizeof(float));
    if (outR) std::memset(outR, 0, static_cast<size_t>(frames) * sizeof(float));
    return;
  }
  if (!inL) {
    std::memset(outL, 0, static_cast<size_t>(frames) * sizeof(float));
    if (outR) std::memset(outR, 0, static_cast<size_t>(frames) * sizeof(float));
    processParameterFlush(automationQueue);
    return;
  }

  // 1. Wait-free consume of any pending UI/state snapshot (strict monotonic generation guard)
  if (controlMailbox_.consume()) {
    const MorseControlSnapshot& snap = controlMailbox_.readBuffer();
    if (snap.generation > appliedGen_) {
      applySnapshotOnAudioThread(snap);
      appliedGen_ = snap.generation;
    }
  }

  // 2. Sort sample-accurate automation events (in-place, zero allocs)
  int32_t eventCount = 0;
  if (automationQueue && (automationQueue->count() > 0 || automationQueue->totalPushedCount() > 0)) {
    automationQueue->sortBySampleOffset();
    eventCount = automationQueue->count();
  }

  // Clamp any queued sample-accurate MIDI Restart Pattern offsets to [0, frames-1]
  int32_t restartCount = pendingRestartCount_;
  int32_t restartOffsets[kMaxPendingMidiRestarts]{};
  for (int32_t r = 0; r < restartCount; ++r) {
    int32_t off = pendingRestartOffsets_[r];
    if (off < 0) off = 0;
    if (off >= frames) off = frames - 1;
    restartOffsets[r] = off;
  }
  pendingRestartCount_ = 0;

  // 3. Sub-block sample-accurate automation & MIDI Restart splitting + per-segment Host Sync
  const double safeSr = clampDouble(sampleRate_, 8000.0, 384000.0);
  const double hostTimelineBpm =
      resolveHostTimelineBpm(hostCtx, audioParams_[paramIdToIndex(kParamBpm)]);

  int32_t eventIdx = 0;
  int32_t restartIdx = 0;
  int32_t cursor = 0;
  bool lastHostSyncEnabled = audioParams_[paramIdToIndex(kParamSync)] >= 0.5;
  double lastEffectiveBpm = audioParams_[paramIdToIndex(kParamBpm)];

  while (cursor < frames) {
    // 3a. Apply all automation events scheduled exactly at `cursor`
    while (eventIdx < eventCount && automationQueue->at(eventIdx).sampleOffset == cursor) {
      applyAutomationEventOnAudioThread(automationQueue->at(eventIdx++));
    }

    // 3a-ii. Apply any MIDI Restart Pattern scheduled exactly at `cursor` (sample-accurate!)
    bool restartedAtCursor = false;
    while (restartIdx < restartCount && restartOffsets[restartIdx] == cursor) {
      ++restartIdx;
      restartedAtCursor = true;
    }
    if (restartedAtCursor && dsp_) {
      const int32_t chainMode =
          static_cast<int32_t>(std::lround(audioParams_[paramIdToIndex(kParamChain)]));
      const int bank = audioParams_[paramIdToIndex(kParamPattern)] >= 0.5 ? 1 : 0;
      morse_set_musical_position(dsp_, 0, 0.0, 0, chainMode < 2 ? bank : 0, 0);
    }

    // 3b. Determine exact sub-block segment length up to the next automation or MIDI Restart split
    int32_t nextSplit = frames;
    if (eventIdx < eventCount) {
      nextSplit = std::min(nextSplit, automationQueue->at(eventIdx).sampleOffset);
    }
    if (restartIdx < restartCount) {
      nextSplit = std::min(nextSplit, restartOffsets[restartIdx]);
    }
    const int32_t segFrames = nextSplit - cursor;
    if (segFrames <= 0) {
      if (eventIdx < eventCount && automationQueue->at(eventIdx).sampleOffset <= cursor) {
        ++eventIdx;
        continue;
      }
      if (restartIdx < restartCount && restartOffsets[restartIdx] <= cursor) {
        ++restartIdx;
        continue;
      }
      break;
    }

    // 3c. Evaluate Host Sync for THIS exact segment using segment-integrated PPQ!
    //     - If timing geometry (Division, Steps, Swing, Chain, Sync, or preset timing)
    //       changed at `cursor`, triggers deterministic hard resync to `segCtx.ppqPosition`.
    //     - If only non-timing params changed, `timingConfigChanged` is false and
    //       `segCtx.ppqPosition == expectedNextPpq_` -> unbroken continuity, zero resyncs.
    //     - Temporary Host Sync BPM is sent ONLY to `dsp_`, NEVER overwriting `audioParams_[kParamBpm]`.
    MorseHostContext segCtx = hostCtx;
    if (segCtx.valid && segCtx.isPlaying) {
      if (segCtx.hasPpq && std::isfinite(segCtx.ppqPosition)) {
        const double segOffsetBeats =
            (static_cast<double>(cursor) / safeSr) * (hostTimelineBpm / 60.0);
        double segPpq = segCtx.ppqPosition + segOffsetBeats;
        if (segCtx.hasLoop && segCtx.loopActive && segCtx.loopEndPpq > segCtx.loopStartPpq &&
            segPpq >= segCtx.loopEndPpq) {
          const double loopLen = segCtx.loopEndPpq - segCtx.loopStartPpq;
          segPpq = segCtx.loopStartPpq + std::fmod(segPpq - segCtx.loopStartPpq, loopLen);
        }
        segCtx.ppqPosition = segPpq;
      }
      if (segCtx.hasProjectTimeSamples) {
        segCtx.projectTimeSamples += static_cast<int64_t>(cursor);
      }
    }

    const bool hostSyncEnabled = audioParams_[paramIdToIndex(kParamSync)] >= 0.5;
    lastHostSyncEnabled = hostSyncEnabled;
    const double internalBpm = audioParams_[paramIdToIndex(kParamBpm)];
    const int32_t divIdx =
        static_cast<int32_t>(std::lround(audioParams_[paramIdToIndex(kParamDivision)]));
    const int32_t length =
        static_cast<int32_t>(std::lround(audioParams_[paramIdToIndex(kParamSteps)]));
    const double swing = audioParams_[paramIdToIndex(kParamSwing)];
    const int32_t chainMode =
        static_cast<int32_t>(std::lround(audioParams_[paramIdToIndex(kParamChain)]));
    const int32_t selectedBank = audioParams_[paramIdToIndex(kParamPattern)] >= 0.5 ? 1 : 0;

    const MorseHostSyncDecision syncDec = hostSync_.evaluate(
        hostSyncEnabled, segCtx, internalBpm, divIdx, length, swing, chainMode,
        selectedBank, safeSr, segFrames);

    if (syncDec.applyTempo) {
      morse_set_parameter(dsp_, MORSE_PARAM_BPM, syncDec.effectiveBpm);
    }
    lastEffectiveBpm = syncDec.effectiveBpm;
    if (syncDec.shouldStop) {
      morse_stop(dsp_);
    } else if (syncDec.shouldPlay) {
      morse_play(dsp_);
      if (syncDec.needsHardResync) {
        morse_set_musical_position(
            dsp_,
            syncDec.position.stepIndex,
            syncDec.position.stepSampleCursor,
            syncDec.position.cycleCount,
            syncDec.position.playingBank,
            syncDec.position.chainPosition);
      }
    }

    // 3d. Process audio segment through real GeaStack C++20 DSP
    morse_process_block(
        dsp_,
        inL + cursor,
        inR ? (inR + cursor) : nullptr,
        outL + cursor,
        outR ? (outR + cursor) : nullptr,
        segFrames);
    cursor = nextSplit;
  }

  // 4. Apply any extreme-overflow final fallback events so all 19 params finish exact
  if (automationQueue && automationQueue->overflowCount() > 0) {
    for (int32_t p = 0; p < kNumPluginParameters; ++p) {
      if (automationQueue->hasFallbackFinal(p)) {
        applyAutomationEventOnAudioThread(automationQueue->fallbackFinal(p));
      }
    }
  }

  // 5. Advance MIDI sample clock and publish wait-free mirrors & MIDI telemetry
  midiRouter_.advanceSampleClock(frames);
  publishPersistentMirrorOnAudioThread();
  publishMidiTelemetryOnAudioThread();

  // 6. Publish lock-free telemetry snapshot (zero alloc, zero lock)
  MorseTelemetrySnapshot raw{};
  morse_get_telemetry_snapshot(dsp_, &raw);

  MorsePluginTelemetry tel{};
  tel.stepIndex = raw.step_index;
  tel.stepPhase = raw.step_phase;
  tel.cycleProgress = raw.cycle_progress;
  tel.playingBank = raw.playing_bank;
  tel.pendingBank = raw.pending_bank;
  tel.chainPosition = raw.chain_position;
  tel.cycleCount = raw.cycle_count;
  tel.transportState = raw.transport_state;
  tel.inPeakL = raw.in_peak_l;
  tel.inPeakR = raw.in_peak_r;
  tel.outPeakL = raw.out_peak_l;
  tel.outPeakR = raw.out_peak_r;
  tel.envL = raw.env_l;
  tel.envR = raw.env_r;
  tel.effectiveBpm = lastEffectiveBpm;
  tel.hostSyncActive = (lastHostSyncEnabled && hostCtx.valid) ? 1 : 0;
  tel.hostPlaying = (hostCtx.valid && hostCtx.isPlaying) ? 1 : 0;
  telemetryMailbox_.publish(tel);
}

} // namespace morse_plugin
