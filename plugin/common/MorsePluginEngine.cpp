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
  lastAppliedFactoryPreset_ =
      static_cast<int32_t>(std::lround(hostState_.plainParams[paramIdToIndex(kParamFactoryPreset)]));
}

MorsePluginEngine::~MorsePluginEngine() {
  release();
}

bool MorsePluginEngine::prepare(double sampleRate, int32_t maxBlockFrames) {
  const double safeSr = clampDouble(sampleRate, 8000.0, 384000.0);
  const int32_t safeMaxBlock = std::max<int32_t>(16, std::min<int32_t>(8192, maxBlockFrames));

  release();
  morse_runtime_init();
  dsp_ = morse_create_with_block_size(safeSr, safeMaxBlock);
  if (!dsp_) return false;

  sampleRate_ = safeSr;
  maxBlockFrames_ = safeMaxBlock;
  hostSync_.reset();
  audioInitialized_ = false;

  // Apply full initial state synchronously on prepare() (non-RT setup thread)
  // so the very first audio callback is immediately ready without extra work.
  morse_set_parameter(dsp_, MORSE_PARAM_METERING_ENABLED, 1.0);
  morse_set_parameter(dsp_, MORSE_PARAM_METERING_MODE, 1.0); // PeakOnly (fast)

  MorseControlSnapshot initSnap{};
  initSnap.generation = ++publishGen_;
  std::memcpy(initSnap.plainParams, hostState_.plainParams, sizeof(initSnap.plainParams));
  initSnap.monoToStereo = hostState_.monoToStereo;
  initSnap.hasPatternUpdate = 1;
  initSnap.snapSmoothersOnApply = 1;
  initSnap.resetClockOnApply = 1;
  std::memcpy(initSnap.bankAL, hostState_.bankAL, sizeof(initSnap.bankAL));
  std::memcpy(initSnap.bankAR, hostState_.bankAR, sizeof(initSnap.bankAR));
  std::memcpy(initSnap.bankBL, hostState_.bankBL, sizeof(initSnap.bankBL));
  std::memcpy(initSnap.bankBR, hostState_.bankBR, sizeof(initSnap.bankBR));

  applySnapshotOnAudioThread(initSnap);
  appliedGen_ = initSnap.generation;
  audioInitialized_ = true;

  // Also seed triple buffer cleanly (not dirty)
  controlMailbox_.writeBuffer() = initSnap;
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
    morse_snap_smoothers(dsp_);
  }
}

void MorsePluginEngine::publishControlSnapshot(
    bool includePatterns,
    bool snapSmoothers,
    bool resetClock) {
  MorseControlSnapshot& buf = controlMailbox_.writeBuffer();
  buf.generation = ++publishGen_;
  std::memcpy(buf.plainParams, hostState_.plainParams, sizeof(buf.plainParams));
  buf.monoToStereo = hostState_.monoToStereo;
  buf.hasPatternUpdate = includePatterns ? 1 : 0;
  buf.snapSmoothersOnApply = snapSmoothers ? 1 : 0;
  buf.resetClockOnApply = resetClock ? 1 : 0;
  if (includePatterns) {
    std::memcpy(buf.bankAL, hostState_.bankAL, sizeof(buf.bankAL));
    std::memcpy(buf.bankAR, hostState_.bankAR, sizeof(buf.bankAR));
    std::memcpy(buf.bankBL, hostState_.bankBL, sizeof(buf.bankBL));
    std::memcpy(buf.bankBR, hostState_.bankBR, sizeof(buf.bankBR));
  }
  controlMailbox_.publish();
}

void MorsePluginEngine::loadFactoryPreset(int32_t presetIndex, bool snapSmoothers) {
  // Preserve current bypass & sync mode across preset switches (musical host expectation)
  const double prevBypass = hostState_.plainParams[paramIdToIndex(kParamBypass)];
  const double prevSync = hostState_.plainParams[paramIdToIndex(kParamSync)];
  loadFactoryPresetIntoState(presetIndex, hostState_);
  hostState_.plainParams[paramIdToIndex(kParamBypass)] = prevBypass;
  hostState_.plainParams[paramIdToIndex(kParamSync)] = prevSync;
  publishControlSnapshot(true, snapSmoothers, false);
}

void MorsePluginEngine::setParameterPlainFromUi(uint32_t paramId, double plainValue) {
  const int32_t idx = paramIdToIndex(paramId);
  if (idx < 0) return;
  const double safe = sanitizePlainValue(paramId, plainValue);
  if (paramId == kParamFactoryPreset) {
    loadFactoryPreset(static_cast<int32_t>(std::lround(safe)), false);
    return;
  }
  hostState_.plainParams[idx] = safe;
  publishControlSnapshot(false, false, false);
}

void MorsePluginEngine::setParameterNormalizedFromUi(uint32_t paramId, double normalizedValue) {
  setParameterPlainFromUi(paramId, normalizedToPlain(paramId, normalizedValue));
}

void MorsePluginEngine::setStepFromUi(
    int32_t bankIndex,
    int32_t channelIndex,
    int32_t stepIndex,
    const MorseStepData& step) {
  if (stepIndex < 0 || stepIndex >= kMorseMaxSteps) return;
  MorseStepData clean = step;
  sanitizeStep(clean);
  if (bankIndex == 0 && channelIndex == 0) hostState_.bankAL[stepIndex] = clean;
  else if (bankIndex == 0 && channelIndex == 1) hostState_.bankAR[stepIndex] = clean;
  else if (bankIndex == 1 && channelIndex == 0) hostState_.bankBL[stepIndex] = clean;
  else if (bankIndex == 1 && channelIndex == 1) hostState_.bankBR[stepIndex] = clean;
  else return;
  publishControlSnapshot(true, false, false);
}

void MorsePluginEngine::setMonoToStereoFromUi(bool enabled) {
  hostState_.monoToStereo = enabled ? 1 : 0;
  publishControlSnapshot(false, false, false);
}

double MorsePluginEngine::getParameterPlain(uint32_t paramId) const noexcept {
  const int32_t idx = paramIdToIndex(paramId);
  if (idx < 0) return 0.0;
  return hostState_.plainParams[idx];
}

double MorsePluginEngine::getParameterNormalized(uint32_t paramId) const noexcept {
  return plainToNormalized(paramId, getParameterPlain(paramId));
}

std::vector<uint8_t> MorsePluginEngine::getStateBinary() const {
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
  hostState_ = loaded;
  publishControlSnapshot(true, snapSmoothers, false);
  return StateLoadStatus::Ok;
}

std::string MorsePluginEngine::exportWebJson(const char* presetName) const {
  return exportPluginStateToWebJson(hostState_, presetName);
}

bool MorsePluginEngine::importWebJson(const std::string& json, bool snapSmoothers) {
  MorsePluginStateData loaded{};
  if (!importPluginStateFromWebJson(json, loaded)) return false;
  hostState_ = loaded;
  publishControlSnapshot(true, snapSmoothers, false);
  return true;
}

void MorsePluginEngine::applyPatternsOnAudioThread(
    const MorseStepData bankAL[kMorseMaxSteps],
    const MorseStepData bankAR[kMorseMaxSteps],
    const MorseStepData bankBL[kMorseMaxSteps],
    const MorseStepData bankBR[kMorseMaxSteps]) noexcept {
  if (!dsp_) return;
  for (int32_t i = 0; i < kMorseMaxSteps; ++i) {
    morse_set_step(dsp_, 0, 0, i, bankAL[i].enabled, bankAL[i].tieToNext,
                   bankAL[i].level, bankAL[i].ratchet, bankAL[i].gateOverride);
    morse_set_step(dsp_, 0, 1, i, bankAR[i].enabled, bankAR[i].tieToNext,
                   bankAR[i].level, bankAR[i].ratchet, bankAR[i].gateOverride);
    morse_set_step(dsp_, 1, 0, i, bankBL[i].enabled, bankBL[i].tieToNext,
                   bankBL[i].level, bankBL[i].ratchet, bankBL[i].gateOverride);
    morse_set_step(dsp_, 1, 1, i, bankBR[i].enabled, bankBR[i].tieToNext,
                   bankBR[i].level, bankBR[i].ratchet, bankBR[i].gateOverride);
  }
}

void MorsePluginEngine::applySingleParamOnAudioThread(uint32_t paramId, double plainValue) noexcept {
  if (!dsp_) return;
  const int32_t idx = paramIdToIndex(paramId);
  if (idx < 0) return;

  const double v = sanitizePlainValue(paramId, plainValue);
  audioParams_[idx] = v;

  switch (paramId) {
    case kParamBypass:
      morse_set_parameter(dsp_, MORSE_PARAM_BYPASS, v >= 0.5 ? 1.0 : 0.0);
      break;
    case kParamSync:
      // Applied by HostSyncTracker during process()
      break;
    case kParamBpm:
      morse_set_parameter(dsp_, MORSE_PARAM_BPM, v);
      break;
    case kParamDivision:
      morse_set_parameter(dsp_, MORSE_PARAM_DIVISION, v);
      break;
    case kParamSteps:
      morse_set_parameter(dsp_, MORSE_PARAM_LENGTH, v);
      break;
    case kParamGate:
      morse_set_parameter(dsp_, MORSE_PARAM_GATE, v);
      break;
    case kParamAttack:
      morse_set_parameter(dsp_, MORSE_PARAM_ATTACK_MS, v);
      break;
    case kParamRelease:
      morse_set_parameter(dsp_, MORSE_PARAM_RELEASE_MS, v);
      break;
    case kParamDepth:
      morse_set_parameter(dsp_, MORSE_PARAM_DEPTH, v);
      break;
    case kParamShape:
      morse_set_parameter(dsp_, MORSE_PARAM_SHAPE, v);
      break;
    case kParamSwing:
      morse_set_parameter(dsp_, MORSE_PARAM_SWING, v);
      break;
    case kParamMix:
      morse_set_parameter(dsp_, MORSE_PARAM_MIX, v);
      break;
    case kParamOutput:
      morse_set_parameter(dsp_, MORSE_PARAM_OUTPUT_DB, v);
      break;
    case kParamStereoMode:
      morse_set_parameter(dsp_, MORSE_PARAM_STEREO_MODE, v);
      break;
    case kParamStereoOffset:
      morse_set_parameter(dsp_, MORSE_PARAM_STEREO_OFFSET, v);
      break;
    case kParamPattern: {
      const int bank = v >= 0.5 ? 1 : 0;
      const int forceImmediate =
          audioParams_[paramIdToIndex(kParamQuantize)] >= 0.5 ? 0 : 1;
      morse_select_bank(dsp_, bank, forceImmediate);
      break;
    }
    case kParamChain:
      morse_set_parameter(dsp_, MORSE_PARAM_CHAIN_MODE, v);
      break;
    case kParamQuantize:
      morse_set_parameter(dsp_, MORSE_PARAM_QUANTIZE_BANK_SWITCH, v >= 0.5 ? 1.0 : 0.0);
      break;
    case kParamFactoryPreset: {
      const int32_t presetIdx = static_cast<int32_t>(std::lround(v));
      if (presetIdx != lastAppliedFactoryPreset_ &&
          presetIdx >= 0 && presetIdx < kMorseFactoryPresetCount) {
        lastAppliedFactoryPreset_ = presetIdx;
        const MorseFactoryPresetData& p = kMorseFactoryPresets[presetIdx];
        applySingleParamOnAudioThread(kParamBpm, p.bpm);
        applySingleParamOnAudioThread(kParamDivision, static_cast<double>(p.divisionIndex));
        applySingleParamOnAudioThread(kParamSteps, static_cast<double>(p.length));
        applySingleParamOnAudioThread(kParamSwing, p.swing);
        applySingleParamOnAudioThread(kParamGate, p.gate);
        applySingleParamOnAudioThread(kParamAttack, p.attackMs);
        applySingleParamOnAudioThread(kParamRelease, p.releaseMs);
        applySingleParamOnAudioThread(kParamDepth, p.depth);
        applySingleParamOnAudioThread(kParamShape, static_cast<double>(p.shapeId));
        applySingleParamOnAudioThread(kParamOutput, p.outputDb);
        applySingleParamOnAudioThread(kParamMix, p.mix);
        applySingleParamOnAudioThread(kParamStereoMode, static_cast<double>(p.stereoModeId));
        applySingleParamOnAudioThread(kParamStereoOffset, static_cast<double>(p.stereoOffset));
        applySingleParamOnAudioThread(kParamChain, static_cast<double>(p.chainModeId));
        applySingleParamOnAudioThread(kParamQuantize, p.quantizeBankSwitch ? 1.0 : 0.0);
        audioMonoToStereo_ = p.monoToStereo ? 1 : 0;
        morse_set_parameter(dsp_, MORSE_PARAM_MONO_TO_STEREO, audioMonoToStereo_ ? 1.0 : 0.0);
        applyPatternsOnAudioThread(p.bankAL, p.bankAR, p.bankBL, p.bankBR);
      }
      break;
    }
    default:
      break;
  }
}

void MorsePluginEngine::applySnapshotOnAudioThread(const MorseControlSnapshot& snap) noexcept {
  if (!dsp_) return;

  // Apply non-preset params first, recording active preset index without re-triggering preset overwrite
  lastAppliedFactoryPreset_ =
      static_cast<int32_t>(std::lround(snap.plainParams[paramIdToIndex(kParamFactoryPreset)]));
  audioParams_[paramIdToIndex(kParamFactoryPreset)] =
      static_cast<double>(lastAppliedFactoryPreset_);

  for (int32_t i = 0; i < kNumPluginParameters; ++i) {
    const uint32_t pid = paramIndexToId(i);
    if (pid == kParamFactoryPreset || pid == kParamPattern) continue;
    applySingleParamOnAudioThread(pid, snap.plainParams[i]);
  }
  audioMonoToStereo_ = snap.monoToStereo ? 1 : 0;
  morse_set_parameter(dsp_, MORSE_PARAM_MONO_TO_STEREO, audioMonoToStereo_ ? 1.0 : 0.0);

  if (snap.hasPatternUpdate) {
    applyPatternsOnAudioThread(snap.bankAL, snap.bankAR, snap.bankBL, snap.bankBR);
  }

  // Apply bank selection after quantize & chain parameters
  const double bankVal = snap.plainParams[paramIdToIndex(kParamPattern)];
  audioParams_[paramIdToIndex(kParamPattern)] = bankVal;
  if (snap.resetClockOnApply || snap.snapSmoothersOnApply) {
    morse_select_bank(dsp_, bankVal >= 0.5 ? 1 : 0, 1);
  } else {
    applySingleParamOnAudioThread(kParamPattern, bankVal);
  }

  if (snap.resetClockOnApply) {
    morse_reset(dsp_);
    morse_play(dsp_);
  }
  if (snap.snapSmoothersOnApply) {
    morse_snap_smoothers(dsp_);
  }
}

void MorsePluginEngine::process(
    const float* inL,
    const float* inR,
    float* outL,
    float* outR,
    int32_t frames,
    const MorseHostContext& hostCtx,
    SampleAccurateAutomationQueue* automationQueue) noexcept {
  if (!dsp_ || frames <= 0 || !inL || !outL) return;

  // 1. Wait-free consume of any pending UI/state snapshot
  if (controlMailbox_.consume()) {
    const MorseControlSnapshot& snap = controlMailbox_.readBuffer();
    if (snap.generation != appliedGen_) {
      applySnapshotOnAudioThread(snap);
      appliedGen_ = snap.generation;
    }
  }

  // 2. Sort sample-accurate automation events (in-place, zero allocs)
  int32_t eventCount = 0;
  if (automationQueue && automationQueue->count() > 0) {
    automationQueue->sortBySampleOffset();
    eventCount = automationQueue->count();
  }

  // 3. Apply frame-0 automation events BEFORE Host Sync evaluation so
  //    sync/division/length/swing changes at offset 0 affect sync immediately
  int32_t eventIdx = 0;
  while (eventIdx < eventCount && automationQueue->at(eventIdx).sampleOffset == 0) {
    const MorseParamEvent& ev = automationQueue->at(eventIdx++);
    const double plain =
        ev.isPlain ? sanitizePlainValue(ev.paramId, ev.value)
                   : normalizedToPlain(ev.paramId, ev.value);
    applySingleParamOnAudioThread(ev.paramId, plain);
  }

  // 4. Evaluate Host Sync / Internal transport state
  const bool hostSyncEnabled = audioParams_[paramIdToIndex(kParamSync)] >= 0.5;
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
      hostSyncEnabled, hostCtx, internalBpm, divIdx, length, swing, chainMode,
      selectedBank, sampleRate_, frames);

  if (syncDec.applyTempo) {
    morse_set_parameter(dsp_, MORSE_PARAM_BPM, syncDec.effectiveBpm);
  }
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

  // 5. Sub-block sample-accurate automation splitting & GeaStack DSP processing
  int32_t cursor = 0;
  while (cursor < frames) {
    // Apply all events scheduled exactly at `cursor`
    while (eventIdx < eventCount && automationQueue->at(eventIdx).sampleOffset == cursor) {
      const MorseParamEvent& ev = automationQueue->at(eventIdx++);
      const double plain =
          ev.isPlain ? sanitizePlainValue(ev.paramId, ev.value)
                     : normalizedToPlain(ev.paramId, ev.value);
      applySingleParamOnAudioThread(ev.paramId, plain);
      // If Host Sync is active and host tempo is authoritative, keep host tempo on BPM writes
      if (ev.paramId == kParamBpm && hostSyncEnabled && hostCtx.valid && hostCtx.hasTempo) {
        morse_set_parameter(dsp_, MORSE_PARAM_BPM, syncDec.effectiveBpm);
      }
    }

    const int32_t nextSplit =
        (eventIdx < eventCount) ? std::min(frames, automationQueue->at(eventIdx).sampleOffset)
                                : frames;
    const int32_t segFrames = nextSplit - cursor;
    if (segFrames > 0) {
      morse_process_block(
          dsp_,
          inL + cursor,
          inR ? (inR + cursor) : nullptr,
          outL + cursor,
          outR ? (outR + cursor) : nullptr,
          segFrames);
      cursor = nextSplit;
    } else if (eventIdx < eventCount) {
      // Defensive guard against malformed offsets
      ++eventIdx;
    } else {
      break;
    }
  }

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
  tel.hostSyncActive = (hostSyncEnabled && hostCtx.valid) ? 1 : 0;
  tel.hostPlaying = (hostCtx.valid && hostCtx.isPlaying) ? 1 : 0;
  telemetryMailbox_.publish(tel);
}

} // namespace morse_plugin
