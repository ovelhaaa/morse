#ifndef MORSE_MIDI_LEARN_H
#define MORSE_MIDI_LEARN_H

#include "MorseMidiProfile.h"

#include <cstdint>

namespace morse_plugin {

enum class MidiLearnStatus : uint8_t {
  Idle = 0,
  Armed = 1,
  Learned = 2,
  RejectedReservedCc = 3,
  UnsupportedByHost = 4,
  Cancelled = 5
};

struct MorseMidiLearnState {
  uint8_t status = static_cast<uint8_t>(MidiLearnStatus::Idle);
  uint8_t targetKind = static_cast<uint8_t>(MidiTargetKind::Parameter);
  uint32_t targetId = kParamDepth;
  uint8_t mode = static_cast<uint8_t>(MidiSlotMode::Direct);
  uint8_t learnedChannel = kMidiChannelOmni;
  uint8_t learnedCc = kMidiCcUnassigned;
  uint8_t hostLiveLearnSeen = 0; // Set to 1 once host actually delivers onLiveMIDIControllerInput
};

/**
 * Non-RT MIDI Learn controller (owned by UI / EditController thread).
 * Never runs on the real-time audio thread.
 */
class MorseMidiLearnController {
public:
  void arm(MidiTargetKind kind, uint32_t targetId, MidiSlotMode mode) noexcept {
    if (!isValidMidiTarget(static_cast<uint8_t>(kind), targetId)) {
      state_.status = static_cast<uint8_t>(MidiLearnStatus::Idle);
      return;
    }
    state_.status = static_cast<uint8_t>(MidiLearnStatus::Armed);
    state_.targetKind = static_cast<uint8_t>(kind);
    state_.targetId = targetId;
    state_.mode = static_cast<uint8_t>(mode);
    state_.learnedChannel = kMidiChannelOmni;
    state_.learnedCc = kMidiCcUnassigned;
  }

  void cancel() noexcept {
    if (state_.status == static_cast<uint8_t>(MidiLearnStatus::Armed)) {
      state_.status = static_cast<uint8_t>(MidiLearnStatus::Cancelled);
    }
  }

  void markUnsupportedByHost() noexcept {
    state_.status = static_cast<uint8_t>(MidiLearnStatus::UnsupportedByHost);
  }

  bool isArmed() const noexcept {
    return state_.status == static_cast<uint8_t>(MidiLearnStatus::Armed);
  }

  const MorseMidiLearnState& state() const noexcept { return state_; }

  /**
   * Handles a live MIDI CC input delivered by VST3 `IMidiLearn::onLiveMIDIControllerInput`
   * (or Web MIDI / manual learn capture).
   *
   * Returns `true` if `profile` was modified (caller MUST notify host via
   * `componentHandler->restartComponent(kMidiCCAssignmentChanged)`).
   */
  bool onLiveMidiCc(
      uint8_t channel1Based,
      int32_t cc,
      MorseMidiProfileData& profile,
      bool fromHostLiveLearn = true) noexcept {
    if (fromHostLiveLearn) {
      state_.hostLiveLearnSeen = 1;
    }
    if (!isArmed()) return false;

    if (isReservedMidiCc(cc) || !isAssignableMidiCc(cc)) {
      state_.status = static_cast<uint8_t>(MidiLearnStatus::RejectedReservedCc);
      return false;
    }

    const uint8_t ch = (channel1Based >= 1 && channel1Based <= 16)
                           ? channel1Based
                           : kMidiChannelOmni;
    const int32_t assigned = assignOrUpdateMidiSlot(
        profile,
        ch,
        static_cast<uint8_t>(cc),
        static_cast<MidiTargetKind>(state_.targetKind),
        state_.targetId,
        static_cast<MidiSlotMode>(state_.mode),
        true);

    if (assigned < 0) {
      state_.status = static_cast<uint8_t>(MidiLearnStatus::Cancelled);
      return false;
    }

    state_.learnedChannel = ch;
    state_.learnedCc = static_cast<uint8_t>(cc);
    state_.status = static_cast<uint8_t>(MidiLearnStatus::Learned);
    return true;
  }

private:
  MorseMidiLearnState state_{};
};

} // namespace morse_plugin

#endif /* MORSE_MIDI_LEARN_H */
