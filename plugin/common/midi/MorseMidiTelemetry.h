#ifndef MORSE_MIDI_TELEMETRY_H
#define MORSE_MIDI_TELEMETRY_H

#include "../MorseAtomicSnapshot.h"
#include "MorseMidiContract.generated.h"

#include <atomic>
#include <cstdint>

namespace morse_plugin {

inline const char* midiEventSourceLabel(MidiEventSource src) noexcept {
  switch (src) {
    case MidiEventSource::MidiController:  return "MIDI CC";
    case MidiEventSource::HostParamChange: return "HOST PARAM";
    case MidiEventSource::HostAutomation:  return "AUTOMATION";
    case MidiEventSource::SimulatedTest:   return "SIMULATED";
    case MidiEventSource::ProgramChange:   return "PGM CHG";
    default:                               return "IDLE";
  }
}

struct MorseMidiMonitorEvent {
  uint64_t seq = 0;
  uint8_t source = static_cast<uint8_t>(MidiEventSource::None);
  uint8_t channel = 0;      // 0 = unknown/Omni, 1..16 = confirmed MIDI channel
  uint8_t cc = 255;         // 255 = N/A (not a CC event), 0..119 = CC, 0..15 for PC
  uint8_t rawValue = 0;     // 0..127
  uint8_t targetKind = 0;   // MidiTargetKind
  uint32_t targetId = 0;    // ParamID or ActionId
  float normalizedOut = 0.0f;
  uint8_t pickupWaiting = 0;
};

static constexpr int32_t kMidiMonitorHistorySize = 8;

struct MorseMidiTelemetrySnapshot {
  uint64_t totalEvents = 0;
  uint64_t totalMidiEvents = 0;
  uint64_t totalHostParamEvents = 0;
  uint64_t totalProgramChanges = 0;
  uint32_t perfModeToggleSeq = 0; // Incremented on audio thread when MIDI toggles Performance Mode
  MorseMidiMonitorEvent lastEvent{};
  uint8_t historyCount = 0;
  MorseMidiMonitorEvent history[kMidiMonitorHistorySize]{};
};

/**
 * Wait-free Audio -> UI MIDI telemetry mailbox backed by TripleBuffer.
 * Zero mutexes, zero heap allocations, strictly C++20 data-race-free.
 */
class AtomicMidiTelemetryMailbox {
public:
  void publish(const MorseMidiTelemetrySnapshot& snap) noexcept {
    buffer_.writeBuffer() = snap;
    buffer_.publish();
    hasPublished_.store(true, std::memory_order_release);
  }

  bool read(MorseMidiTelemetrySnapshot& out) noexcept {
    if (!hasPublished_.load(std::memory_order_acquire)) {
      return false;
    }
    buffer_.consume();
    out = buffer_.readBuffer();
    return true;
  }

private:
  TripleBuffer<MorseMidiTelemetrySnapshot> buffer_{};
  std::atomic<bool> hasPublished_{false};
};

} // namespace morse_plugin

#endif /* MORSE_MIDI_TELEMETRY_H */
