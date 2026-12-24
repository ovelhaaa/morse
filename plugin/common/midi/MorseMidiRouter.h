#ifndef MORSE_MIDI_ROUTER_H
#define MORSE_MIDI_ROUTER_H

#include "../MorseAutomation.h"
#include "MorseMidiActions.h"
#include "MorseMidiProfile.h"
#include "MorseMidiTelemetry.h"

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace morse_plugin {

struct MorseMidiActionOutput {
  bool emitParam = false;
  uint32_t paramId = 0;
  double paramNormalized = 0.0;
  bool restartPattern = false;
  bool togglePerfMode = false;
  bool pickupWaiting = false;
  bool ignoredOutOfRange = false;
};

/**
 * Zero-allocation, lock-free real-time MIDI routing engine.
 *
 * Lives on the audio thread inside `MorsePluginEngine` and converts:
 *  - VST3 hidden auxiliary MIDI slot inputs (`1000..1023`),
 *  - direct simulated/raw CC messages (for tests & diagnostics), and
 *  - MIDI Program Change (`0..15`, rejecting `>= 16` cleanly)
 * into standard MORSE parameter updates routed through the exact same
 * `SampleAccurateAutomationQueue` / `applySingleParamOnAudioThread()` path.
 *
 * Guarantees:
 *  - ZERO heap allocations, ZERO mutexes, ZERO logging I/O on the audio thread.
 *  - Respects `PerformanceLockMask` on preset switches and Tap Tempo.
 *  - Records honest `MidiEventSource` in `MorseMidiTelemetrySnapshot` (never invents CH/CC).
 */
class MorseMidiRouter {
public:
  MorseMidiRouter() {
    loadBuiltinMidiProfile(BuiltinMidiProfileId::MorsePerformanceDefault, profile_);
    resetRuntime();
  }

  void setProfile(const MorseMidiProfileData& profile) noexcept {
    profile_ = profile;
    sanitizeMidiProfile(profile_);
    resetSlotRuntime();
  }

  const MorseMidiProfileData& profile() const noexcept { return profile_; }

  void resetRuntime() noexcept {
    resetSlotRuntime();
    tapTracker_.reset();
    sampleClock_ = 0;
    telemetry_ = MorseMidiTelemetrySnapshot{};
    telemetryDirty_ = false;
  }

  void resetSlotRuntime() noexcept {
    for (int32_t i = 0; i < kMaxMidiSlots; ++i) {
      slotRt_[i] = MorseMidiSlotRuntimeState{};
    }
  }

  void advanceSampleClock(int64_t frames) noexcept {
    if (frames > 0) sampleClock_ += frames;
  }

  int64_t sampleClock() const noexcept { return sampleClock_; }

  void notifyParameterEditedExternally(uint32_t paramId) noexcept {
    // Re-arm Pickup for any Pickup-enabled slot targeting this parameter
    for (int32_t i = 0; i < static_cast<int32_t>(profile_.slotCount) && i < kMaxMidiSlots; ++i) {
      if (profile_.slots[i].enabled &&
          profile_.slots[i].pickup &&
          profile_.slots[i].targetKind == static_cast<uint8_t>(MidiTargetKind::Parameter) &&
          profile_.slots[i].targetId == paramId) {
        slotRt_[i].pickupCaught = 0;
      }
    }
  }

  /**
   * Process an incoming VST3 hidden MIDI slot change (`paramId == 1000 + slotIdx`)
   * or simulated CC mapped to `slotIdx`.
   */
  MorseMidiActionOutput processSlotValue(
      int32_t slotIdx,
      double inputNorm,
      int32_t sampleOffset,
      double sampleRate,
      const double currentPlainParams[kNumPluginParameters],
      uint32_t perfLockMask,
      MidiEventSource source,
      uint8_t confirmedChannel = 0) noexcept {
    MorseMidiActionOutput out{};
    if (!profile_.midiEnabled) return out;
    if (slotIdx < 0 || slotIdx >= static_cast<int32_t>(profile_.slotCount) || slotIdx >= kMaxMidiSlots) {
      return out;
    }

    const MorseMidiSlot& slot = profile_.slots[slotIdx];
    if (!slot.enabled) return out;

    const uint8_t ch = confirmedChannel != 0 ? confirmedChannel : slot.channel;
    const uint8_t rawVal = static_cast<uint8_t>(
        std::max(0, std::min(127, static_cast<int>(std::lround(clampDouble(inputNorm, 0.0, 1.0) * 127.0)))));

    double currentTargetNorm = 0.0;
    if (slot.targetKind == static_cast<uint8_t>(MidiTargetKind::Parameter)) {
      const int32_t pidx = paramIdToIndex(slot.targetId);
      if (pidx >= 0) {
        currentTargetNorm = plainToNormalized(slot.targetId, currentPlainParams[pidx]);
      }
    } else if (slot.targetKind == static_cast<uint8_t>(MidiTargetKind::Action)) {
      if (slot.targetId == static_cast<uint32_t>(MidiActionId::ToggleBankAB)) {
        const int32_t pidx = paramIdToIndex(kParamPattern);
        if (pidx >= 0) currentTargetNorm = plainToNormalized(kParamPattern, currentPlainParams[pidx]);
      } else if (slot.targetId == static_cast<uint32_t>(MidiActionId::ToggleBypass)) {
        const int32_t pidx = paramIdToIndex(kParamBypass);
        if (pidx >= 0) currentTargetNorm = plainToNormalized(kParamBypass, currentPlainParams[pidx]);
      } else if (slot.targetId == static_cast<uint32_t>(MidiActionId::ToggleSync)) {
        const int32_t pidx = paramIdToIndex(kParamSync);
        if (pidx >= 0) currentTargetNorm = plainToNormalized(kParamSync, currentPlainParams[pidx]);
      } else if (slot.targetId == static_cast<uint32_t>(MidiActionId::ToggleQuantize)) {
        const int32_t pidx = paramIdToIndex(kParamQuantize);
        if (pidx >= 0) currentTargetNorm = plainToNormalized(kParamQuantize, currentPlainParams[pidx]);
      }
    }

    const MorseMidiSwitchEval ev = evaluateMidiSlotInput(slot, slotRt_[slotIdx], inputNorm, currentTargetNorm);
    out.pickupWaiting = ev.pickupWaiting;

    recordEvent(
        source,
        ch,
        slot.cc,
        rawVal,
        slot.targetKind,
        slot.targetId,
        static_cast<float>(ev.outputNorm),
        ev.pickupWaiting ? 1 : 0);

    if (!ev.shouldEmit) {
      return out;
    }

    if (slot.targetKind == static_cast<uint8_t>(MidiTargetKind::Parameter)) {
      out.emitParam = true;
      out.paramId = slot.targetId;
      out.paramNormalized = clampDouble(ev.outputNorm, 0.0, 1.0);
      return out;
    }

    if (slot.targetKind != static_cast<uint8_t>(MidiTargetKind::Action)) {
      return out;
    }

    // Handle MIDI Actions
    const auto action = static_cast<MidiActionId>(slot.targetId);
    switch (action) {
      case MidiActionId::TapTempo: {
        // Ignore Tap Tempo if Host Sync is active or BPM is locked by Performance Lock
        const bool hostSyncOn = currentPlainParams[paramIdToIndex(kParamSync)] >= 0.5;
        if (!hostSyncOn && (perfLockMask & kPerfLockBpm) == 0u) {
          double bpm = 120.0;
          if (tapTracker_.registerTap(sampleClock_ + std::max<int32_t>(0, sampleOffset), sampleRate, bpm)) {
            out.emitParam = true;
            out.paramId = kParamBpm;
            out.paramNormalized = plainToNormalized(kParamBpm, bpm);
          }
        }
        break;
      }

      case MidiActionId::PrevPreset:
      case MidiActionId::NextPreset: {
        const int32_t curPreset = static_cast<int32_t>(
            std::lround(currentPlainParams[paramIdToIndex(kParamFactoryPreset)]));
        const int32_t delta = (action == MidiActionId::NextPreset) ? 1 : -1;
        const int32_t nextPreset =
            (curPreset + delta + kMorseFactoryPresetCount) % kMorseFactoryPresetCount;
        out.emitParam = true;
        out.paramId = kParamFactoryPreset;
        out.paramNormalized = plainToNormalized(kParamFactoryPreset, static_cast<double>(nextPreset));
        break;
      }

      case MidiActionId::RestartPattern: {
        out.restartPattern = true;
        break;
      }

      case MidiActionId::TogglePerformanceMode: {
        telemetry_.perfModeToggleSeq += 1;
        telemetryDirty_ = true;
        out.togglePerfMode = true;
        break;
      }

      case MidiActionId::SelectBankA: {
        out.emitParam = true;
        out.paramId = kParamPattern;
        out.paramNormalized = 0.0;
        break;
      }

      case MidiActionId::SelectBankB: {
        out.emitParam = true;
        out.paramId = kParamPattern;
        out.paramNormalized = 1.0;
        break;
      }

      case MidiActionId::ToggleBankAB: {
        const bool isB = currentPlainParams[paramIdToIndex(kParamPattern)] >= 0.5;
        out.emitParam = true;
        out.paramId = kParamPattern;
        out.paramNormalized = isB ? 0.0 : 1.0;
        break;
      }

      case MidiActionId::ToggleBypass: {
        out.emitParam = true;
        out.paramId = kParamBypass;
        if (slot.mode == static_cast<uint8_t>(MidiSlotMode::Momentary) ||
            slot.mode == static_cast<uint8_t>(MidiSlotMode::Absolute)) {
          out.paramNormalized = clampDouble(ev.outputNorm, 0.0, 1.0);
        } else {
          const bool isBypassed = currentPlainParams[paramIdToIndex(kParamBypass)] >= 0.5;
          out.paramNormalized = isBypassed ? 0.0 : 1.0;
        }
        break;
      }

      case MidiActionId::SetBypassOn: {
        out.emitParam = true;
        out.paramId = kParamBypass;
        out.paramNormalized = 1.0;
        break;
      }

      case MidiActionId::SetBypassOff: {
        out.emitParam = true;
        out.paramId = kParamBypass;
        out.paramNormalized = 0.0;
        break;
      }

      case MidiActionId::ToggleSync: {
        const bool isSync = currentPlainParams[paramIdToIndex(kParamSync)] >= 0.5;
        out.emitParam = true;
        out.paramId = kParamSync;
        out.paramNormalized = isSync ? 0.0 : 1.0;
        break;
      }

      case MidiActionId::ToggleQuantize: {
        const bool isQ = currentPlainParams[paramIdToIndex(kParamQuantize)] >= 0.5;
        out.emitParam = true;
        out.paramId = kParamQuantize;
        out.paramNormalized = isQ ? 0.0 : 1.0;
        break;
      }

      default:
        break;
    }

    return out;
  }

  /**
   * Process a raw MIDI CC `(channel 1..16, cc 0..127, value 0..127)`.
   * Used by simulated host tests & diagnostics. Rejects reserved CCs `120..127`.
   */
  MorseMidiActionOutput processRawMidiCc(
      uint8_t channel1Based,
      uint8_t cc,
      uint8_t value7,
      int32_t sampleOffset,
      double sampleRate,
      const double currentPlainParams[kNumPluginParameters],
      uint32_t perfLockMask,
      MidiEventSource source = MidiEventSource::SimulatedTest) noexcept {
    MorseMidiActionOutput out{};
    if (!profile_.midiEnabled) return out;
    if (!isAssignableMidiCc(static_cast<int32_t>(cc))) return out;
    if (channel1Based < 1 || channel1Based > 16) return out;
    if (profile_.channelFilter != kMidiChannelOmni && channel1Based != profile_.channelFilter) {
      return out;
    }

    const double norm = clampDouble(static_cast<double>(value7) / 127.0, 0.0, 1.0);
    for (int32_t i = 0; i < static_cast<int32_t>(profile_.slotCount) && i < kMaxMidiSlots; ++i) {
      if (midiSlotMatchesChannelAndCc(profile_.slots[i], channel1Based, cc, profile_.channelFilter)) {
        return processSlotValue(
            i, norm, sampleOffset, sampleRate, currentPlainParams, perfLockMask, source, channel1Based);
      }
    }

    // Unmapped CC: still record honestly in monitor without modifying any DSP parameter
    recordEvent(
        source,
        channel1Based,
        cc,
        static_cast<uint8_t>(std::min<int>(127, value7)),
        static_cast<uint8_t>(MidiTargetKind::Action),
        static_cast<uint32_t>(MidiActionId::None),
        static_cast<float>(norm),
        0);
    return out;
  }

  /**
   * Process a MIDI Program Change `0..127`.
   * Explicit contract:
   *  - `0..15` => Factory Preset `0..15` (1..16 in 1-based musical numbering).
   *  - `>= 16` => ignored cleanly (`ignoredOutOfRange = true`, zero crash, zero arbitrary jump).
   */
  MorseMidiActionOutput processProgramChange(
      uint8_t channel1Based,
      int32_t programNumber,
      MidiEventSource source = MidiEventSource::ProgramChange) noexcept {
    MorseMidiActionOutput out{};
    if (!profile_.midiEnabled || !profile_.programChangeEnabled) return out;
    if (profile_.channelFilter != kMidiChannelOmni &&
        channel1Based >= 1 && channel1Based <= 16 &&
        channel1Based != profile_.channelFilter) {
      return out;
    }

    if (programNumber < 0 || programNumber >= kMorseFactoryPresetCount) {
      out.ignoredOutOfRange = true;
      recordEvent(
          source,
          channel1Based,
          kMidiCcUnassigned,
          static_cast<uint8_t>(std::max(0, std::min(127, programNumber))),
          static_cast<uint8_t>(MidiTargetKind::Action),
          static_cast<uint32_t>(MidiActionId::None),
          0.0f,
          0);
      return out;
    }

    const double norm = plainToNormalized(kParamFactoryPreset, static_cast<double>(programNumber));
    telemetry_.totalProgramChanges += 1;
    recordEvent(
        source,
        channel1Based,
        kMidiCcUnassigned,
        static_cast<uint8_t>(programNumber),
        static_cast<uint8_t>(MidiTargetKind::Parameter),
        kParamFactoryPreset,
        static_cast<float>(norm),
        0);

    out.emitParam = true;
    out.paramId = kParamFactoryPreset;
    out.paramNormalized = norm;
    return out;
  }

  /**
   * Records a direct host parameter change (`100..118`) honestly as
   * `HostParamChange` or `HostAutomation` with `channel = 0, cc = 255` (NEVER fabricated).
   */
  void recordDirectHostParamEvent(
      uint32_t paramId,
      double normalizedVal,
      MidiEventSource source = MidiEventSource::HostParamChange) noexcept {
    const uint8_t rawVal = static_cast<uint8_t>(
        std::max(0, std::min(127, static_cast<int>(std::lround(clampDouble(normalizedVal, 0.0, 1.0) * 127.0)))));
    recordEvent(
        source,
        0,
        kMidiCcUnassigned,
        rawVal,
        static_cast<uint8_t>(MidiTargetKind::Parameter),
        paramId,
        static_cast<float>(clampDouble(normalizedVal, 0.0, 1.0)),
        0);
  }

  bool isTelemetryDirty() const noexcept { return telemetryDirty_; }
  const MorseMidiTelemetrySnapshot& telemetry() const noexcept { return telemetry_; }
  void clearTelemetryDirty() noexcept { telemetryDirty_ = false; }

private:
  void recordEvent(
      MidiEventSource source,
      uint8_t channel,
      uint8_t cc,
      uint8_t rawValue,
      uint8_t targetKind,
      uint32_t targetId,
      float normOut,
      uint8_t pickupWaiting) noexcept {
    telemetry_.totalEvents += 1;
    if (source == MidiEventSource::MidiController ||
        source == MidiEventSource::SimulatedTest ||
        source == MidiEventSource::ProgramChange) {
      telemetry_.totalMidiEvents += 1;
    } else if (source == MidiEventSource::HostParamChange ||
               source == MidiEventSource::HostAutomation) {
      telemetry_.totalHostParamEvents += 1;
    }

    MorseMidiMonitorEvent ev{};
    ev.seq = telemetry_.totalEvents;
    ev.source = static_cast<uint8_t>(source);
    ev.channel = channel;
    ev.cc = cc;
    ev.rawValue = rawValue;
    ev.targetKind = targetKind;
    ev.targetId = targetId;
    ev.normalizedOut = normOut;
    ev.pickupWaiting = pickupWaiting;

    telemetry_.lastEvent = ev;
    // Shift fixed 8-item history ring (most recent at index 0)
    const int32_t limit = std::min<int32_t>(telemetry_.historyCount, kMidiMonitorHistorySize - 1);
    for (int32_t i = limit; i > 0; --i) {
      telemetry_.history[i] = telemetry_.history[i - 1];
    }
    telemetry_.history[0] = ev;
    if (telemetry_.historyCount < static_cast<uint8_t>(kMidiMonitorHistorySize)) {
      telemetry_.historyCount += 1;
    }
    telemetryDirty_ = true;
  }

  MorseMidiProfileData profile_{};
  MorseMidiSlotRuntimeState slotRt_[kMaxMidiSlots]{};
  MorseTapTempoTracker tapTracker_{};
  int64_t sampleClock_ = 0;
  MorseMidiTelemetrySnapshot telemetry_{};
  bool telemetryDirty_ = false;
};

} // namespace morse_plugin

#endif /* MORSE_MIDI_ROUTER_H */
