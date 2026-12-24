#ifndef MORSE_PLUGIN_STATE_H
#define MORSE_PLUGIN_STATE_H

#include "MorseFactoryPresets.h"
#include "MorseParameterDefinitions.h"
#include "midi/MorseMidiProfile.h"

#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace morse_plugin {

static constexpr uint8_t kStateMagic[4] = { 'M', 'R', 'S', 'E' };
static constexpr uint32_t kStateVersionV1 = 1;
static constexpr uint32_t kStateVersion = 2;

static constexpr uint32_t kUiFlagPerformanceMode = 1u << 0;
static constexpr uint32_t kUiFlagGridLocked      = 1u << 1;

struct MorsePluginStateData {
  double plainParams[kNumPluginParameters] = {};
  uint8_t monoToStereo = 0;
  MorseStepData bankAL[kMorseMaxSteps] = {};
  MorseStepData bankAR[kMorseMaxSteps] = {};
  MorseStepData bankBL[kMorseMaxSteps] = {};
  MorseStepData bankBR[kMorseMaxSteps] = {};

  // M3.2 extended state (preserved independently of musical factory/user preset loads)
  uint32_t performanceLockMask = kPerfLockNone;
  uint32_t uiFlags = 0u;
  char activeUserPresetName[64] = {};
  MorseMidiProfileData midiProfile{};
};

inline void setActiveUserPresetNameSafe(MorsePluginStateData& state, const char* name) noexcept {
  std::memset(state.activeUserPresetName, 0, sizeof(state.activeUserPresetName));
  if (!name) return;
  const size_t len = std::min(sizeof(state.activeUserPresetName) - 1, std::strlen(name));
  std::memcpy(state.activeUserPresetName, name, len);
  state.activeUserPresetName[len] = '\0';
}

inline void loadFactoryPresetIntoState(int32_t presetIndex, MorsePluginStateData& state) {
  const int32_t idx =
      (presetIndex >= 0 && presetIndex < kMorseFactoryPresetCount)
          ? presetIndex
          : kMorseDefaultPresetIndex;
  const MorseFactoryPresetData& p = kMorseFactoryPresets[idx];

  state.plainParams[paramIdToIndex(kParamBypass)] = 0.0;
  state.plainParams[paramIdToIndex(kParamSync)] = 1.0;
  state.plainParams[paramIdToIndex(kParamBpm)] = sanitizePlainValue(kParamBpm, p.bpm);
  state.plainParams[paramIdToIndex(kParamDivision)] =
      sanitizePlainValue(kParamDivision, static_cast<double>(p.divisionIndex));
  state.plainParams[paramIdToIndex(kParamSteps)] =
      sanitizePlainValue(kParamSteps, static_cast<double>(p.length));
  state.plainParams[paramIdToIndex(kParamGate)] = sanitizePlainValue(kParamGate, p.gate);
  state.plainParams[paramIdToIndex(kParamAttack)] = sanitizePlainValue(kParamAttack, p.attackMs);
  state.plainParams[paramIdToIndex(kParamRelease)] = sanitizePlainValue(kParamRelease, p.releaseMs);
  state.plainParams[paramIdToIndex(kParamDepth)] = sanitizePlainValue(kParamDepth, p.depth);
  state.plainParams[paramIdToIndex(kParamShape)] =
      sanitizePlainValue(kParamShape, static_cast<double>(p.shapeId));
  state.plainParams[paramIdToIndex(kParamSwing)] = sanitizePlainValue(kParamSwing, p.swing);
  state.plainParams[paramIdToIndex(kParamMix)] = sanitizePlainValue(kParamMix, p.mix);
  state.plainParams[paramIdToIndex(kParamOutput)] = sanitizePlainValue(kParamOutput, p.outputDb);
  state.plainParams[paramIdToIndex(kParamStereoMode)] =
      sanitizePlainValue(kParamStereoMode, static_cast<double>(p.stereoModeId));
  state.plainParams[paramIdToIndex(kParamStereoOffset)] =
      sanitizePlainValue(kParamStereoOffset, static_cast<double>(p.stereoOffset));
  state.plainParams[paramIdToIndex(kParamPattern)] = (p.chainModeId == 1) ? 1.0 : 0.0;
  state.plainParams[paramIdToIndex(kParamChain)] =
      sanitizePlainValue(kParamChain, static_cast<double>(p.chainModeId));
  state.plainParams[paramIdToIndex(kParamQuantize)] = p.quantizeBankSwitch ? 1.0 : 0.0;
  state.plainParams[paramIdToIndex(kParamFactoryPreset)] = static_cast<double>(idx);
  state.monoToStereo = p.monoToStereo ? 1 : 0;

  std::memcpy(state.bankAL, p.bankAL, sizeof(state.bankAL));
  std::memcpy(state.bankAR, p.bankAR, sizeof(state.bankAR));
  std::memcpy(state.bankBL, p.bankBL, sizeof(state.bankBL));
  std::memcpy(state.bankBR, p.bankBR, sizeof(state.bankBR));
  setActiveUserPresetNameSafe(state, "");
}

inline void initDefaultPluginState(MorsePluginStateData& state) {
  std::memset(state.plainParams, 0, sizeof(state.plainParams));
  state.monoToStereo = 0;
  std::memset(state.bankAL, 0, sizeof(state.bankAL));
  std::memset(state.bankAR, 0, sizeof(state.bankAR));
  std::memset(state.bankBL, 0, sizeof(state.bankBL));
  std::memset(state.bankBR, 0, sizeof(state.bankBR));
  state.performanceLockMask = kPerfLockNone;
  state.uiFlags = 0u;
  std::memset(state.activeUserPresetName, 0, sizeof(state.activeUserPresetName));
  loadBuiltinMidiProfile(BuiltinMidiProfileId::MorsePerformanceDefault, state.midiProfile);
  loadFactoryPresetIntoState(kMorseDefaultPresetIndex, state);
}

inline void sanitizeStep(MorseStepData& s) {
  s.enabled = s.enabled ? 1 : 0;
  if (s.ratchet < 1) s.ratchet = 1;
  if (s.ratchet > 4) s.ratchet = 4;
  s.tieToNext = (s.enabled && s.ratchet == 1 && s.tieToNext) ? 1 : 0;
  if (!std::isfinite(s.level)) s.level = 1.0f;
  if (s.level < 0.0f) s.level = 0.0f;
  if (s.level > 1.0f) s.level = 1.0f;
  if (!std::isfinite(s.gateOverride) || s.gateOverride < 0.0f) {
    s.gateOverride = -1.0f;
  } else {
    if (s.gateOverride < 0.01f) s.gateOverride = 0.01f;
    if (s.gateOverride > 1.0f) s.gateOverride = 1.0f;
    if (s.tieToNext && s.gateOverride <= 0.40f) {
      s.gateOverride = -1.0f;
    }
  }
}

inline void sanitizePluginState(MorsePluginStateData& state) {
  for (int32_t i = 0; i < kNumPluginParameters; ++i) {
    const uint32_t id = paramIndexToId(i);
    state.plainParams[i] = sanitizePlainValue(id, state.plainParams[i]);
  }
  state.monoToStereo = state.monoToStereo ? 1 : 0;
  for (int32_t i = 0; i < kMorseMaxSteps; ++i) {
    sanitizeStep(state.bankAL[i]);
    sanitizeStep(state.bankAR[i]);
    sanitizeStep(state.bankBL[i]);
    sanitizeStep(state.bankBR[i]);
  }
  state.performanceLockMask &= kPerfLockAllMask;
  state.uiFlags &= (kUiFlagPerformanceMode | kUiFlagGridLocked);
  state.activeUserPresetName[sizeof(state.activeUserPresetName) - 1] = '\0';
  sanitizeMidiProfile(state.midiProfile);
}

inline uint32_t crc32Bytes(const uint8_t* data, size_t len) {
  uint32_t crc = 0xFFFFFFFFu;
  for (size_t i = 0; i < len; ++i) {
    crc ^= data[i];
    for (int b = 0; b < 8; ++b) {
      const uint32_t mask = -(crc & 1u);
      crc = (crc >> 1) ^ (0xEDB88320u & mask);
    }
  }
  return ~crc;
}

namespace state_io {

inline void appendU32LE(std::vector<uint8_t>& out, uint32_t v) {
  out.push_back(static_cast<uint8_t>(v & 0xFFu));
  out.push_back(static_cast<uint8_t>((v >> 8) & 0xFFu));
  out.push_back(static_cast<uint8_t>((v >> 16) & 0xFFu));
  out.push_back(static_cast<uint8_t>((v >> 24) & 0xFFu));
}

inline void appendF32LE(std::vector<uint8_t>& out, float f) {
  uint32_t bits = 0;
  std::memcpy(&bits, &f, sizeof(bits));
  appendU32LE(out, bits);
}

inline void appendF64LE(std::vector<uint8_t>& out, double d) {
  uint64_t bits = 0;
  std::memcpy(&bits, &d, sizeof(bits));
  appendU32LE(out, static_cast<uint32_t>(bits & 0xFFFFFFFFu));
  appendU32LE(out, static_cast<uint32_t>((bits >> 32) & 0xFFFFFFFFu));
}

inline bool readU32LE(const uint8_t* data, size_t size, size_t& pos, uint32_t& out) {
  if (pos + 4 > size) return false;
  out = static_cast<uint32_t>(data[pos]) |
        (static_cast<uint32_t>(data[pos + 1]) << 8) |
        (static_cast<uint32_t>(data[pos + 2]) << 16) |
        (static_cast<uint32_t>(data[pos + 3]) << 24);
  pos += 4;
  return true;
}

inline bool readF32LE(const uint8_t* data, size_t size, size_t& pos, float& out) {
  uint32_t bits = 0;
  if (!readU32LE(data, size, pos, bits)) return false;
  std::memcpy(&out, &bits, sizeof(out));
  return true;
}

inline bool readF64LE(const uint8_t* data, size_t size, size_t& pos, double& out) {
  uint32_t lo = 0, hi = 0;
  if (!readU32LE(data, size, pos, lo) || !readU32LE(data, size, pos, hi)) return false;
  const uint64_t bits = static_cast<uint64_t>(lo) | (static_cast<uint64_t>(hi) << 32);
  std::memcpy(&out, &bits, sizeof(out));
  return true;
}

inline void appendSteps(std::vector<uint8_t>& out, const MorseStepData steps[kMorseMaxSteps]) {
  for (int32_t i = 0; i < kMorseMaxSteps; ++i) {
    out.push_back(steps[i].enabled ? 1 : 0);
    out.push_back(steps[i].tieToNext ? 1 : 0);
    out.push_back(steps[i].ratchet);
    out.push_back(0); // reserved padding
    appendF32LE(out, steps[i].level);
    appendF32LE(out, steps[i].gateOverride);
  }
}

inline bool readSteps(const uint8_t* data, size_t size, size_t& pos, MorseStepData steps[kMorseMaxSteps]) {
  for (int32_t i = 0; i < kMorseMaxSteps; ++i) {
    if (pos + 4 > size) return false;
    steps[i].enabled = data[pos++];
    steps[i].tieToNext = data[pos++];
    steps[i].ratchet = data[pos++];
    ++pos; // reserved
    if (!readF32LE(data, size, pos, steps[i].level)) return false;
    if (!readF32LE(data, size, pos, steps[i].gateOverride)) return false;
  }
  return true;
}

inline void appendMidiSlot(std::vector<uint8_t>& out, const MorseMidiSlot& s) {
  out.push_back(s.enabled ? 1 : 0);
  out.push_back(s.channel);
  out.push_back(s.cc);
  out.push_back(s.targetKind);
  appendU32LE(out, s.targetId);
  out.push_back(s.mode);
  out.push_back(s.curve);
  out.push_back(s.invert ? 1 : 0);
  out.push_back(s.pickup ? 1 : 0);
  appendF32LE(out, s.minNorm);
  appendF32LE(out, s.maxNorm);
  appendF32LE(out, s.threshold);
}

inline bool readMidiSlot(const uint8_t* data, size_t size, size_t& pos, MorseMidiSlot& s) {
  if (pos + 4 > size) return false;
  s.enabled = data[pos++];
  s.channel = data[pos++];
  s.cc = data[pos++];
  s.targetKind = data[pos++];
  if (!readU32LE(data, size, pos, s.targetId)) return false;
  if (pos + 4 > size) return false;
  s.mode = data[pos++];
  s.curve = data[pos++];
  s.invert = data[pos++];
  s.pickup = data[pos++];
  if (!readF32LE(data, size, pos, s.minNorm) ||
      !readF32LE(data, size, pos, s.maxNorm) ||
      !readF32LE(data, size, pos, s.threshold)) {
    return false;
  }
  return true;
}

} // namespace state_io

/**
 * Legacy v1 serializer (M2.7..M3.1 format) preserved for compatibility regression tests.
 */
inline std::vector<uint8_t> serializePluginStateBinaryV1(const MorsePluginStateData& stateIn) {
  MorsePluginStateData state = stateIn;
  sanitizePluginState(state);

  std::vector<uint8_t> out;
  out.reserve(16 + kNumPluginParameters * 12 + 4 * kMorseMaxSteps * 12 + 4);
  out.insert(out.end(), kStateMagic, kStateMagic + 4);
  state_io::appendU32LE(out, kStateVersionV1);
  state_io::appendU32LE(out, static_cast<uint32_t>(kNumPluginParameters));
  state_io::appendU32LE(out, state.monoToStereo ? 1u : 0u);

  for (int32_t i = 0; i < kNumPluginParameters; ++i) {
    state_io::appendU32LE(out, paramIndexToId(i));
    state_io::appendF64LE(out, state.plainParams[i]);
  }

  state_io::appendSteps(out, state.bankAL);
  state_io::appendSteps(out, state.bankAR);
  state_io::appendSteps(out, state.bankBL);
  state_io::appendSteps(out, state.bankBR);

  const uint32_t crc = crc32Bytes(out.data(), out.size());
  state_io::appendU32LE(out, crc);
  return out;
}

/**
 * Serializes plugin state into a portable, little-endian, versioned binary payload (v2):
 *   [0..3]   Magic "MRSE"
 *   [4..7]   Format version (uint32 = 2)
 *   [8..11]  Param count (uint32 = 19)
 *   [12..15] Flags (bit 0 = monoToStereo)
 *   [...]    19 x (uint32 paramId + float64 plainValue)
 *   [...]    4 x 32 steps (Bank A L, A R, B L, B R)
 *   [...]    v2 tail: performanceLockMask (u32), uiFlags (u32), activeUserPresetName (64B),
 *            midiEnabled/programChangeEnabled/channelFilter/profileId (4B), profileName (48B),
 *            slotCount (u32) + slotCount x MorseMidiSlot (24B each)
 *   [end-4]  CRC-32 over all preceding bytes
 */
inline std::vector<uint8_t> serializePluginStateBinary(const MorsePluginStateData& stateIn) {
  MorsePluginStateData state = stateIn;
  sanitizePluginState(state);

  std::vector<uint8_t> out;
  out.reserve(16 + kNumPluginParameters * 12 + 4 * kMorseMaxSteps * 12 + 128 + kMaxMidiSlots * 24 + 4);
  out.insert(out.end(), kStateMagic, kStateMagic + 4);
  state_io::appendU32LE(out, kStateVersion);
  state_io::appendU32LE(out, static_cast<uint32_t>(kNumPluginParameters));
  state_io::appendU32LE(out, state.monoToStereo ? 1u : 0u);

  for (int32_t i = 0; i < kNumPluginParameters; ++i) {
    state_io::appendU32LE(out, paramIndexToId(i));
    state_io::appendF64LE(out, state.plainParams[i]);
  }

  state_io::appendSteps(out, state.bankAL);
  state_io::appendSteps(out, state.bankAR);
  state_io::appendSteps(out, state.bankBL);
  state_io::appendSteps(out, state.bankBR);

  // v2 extension
  state_io::appendU32LE(out, state.performanceLockMask);
  state_io::appendU32LE(out, state.uiFlags);
  out.insert(out.end(),
             reinterpret_cast<const uint8_t*>(state.activeUserPresetName),
             reinterpret_cast<const uint8_t*>(state.activeUserPresetName) + sizeof(state.activeUserPresetName));

  const MorseMidiProfileData& mp = state.midiProfile;
  out.push_back(mp.midiEnabled ? 1 : 0);
  out.push_back(mp.programChangeEnabled ? 1 : 0);
  out.push_back(mp.channelFilter);
  out.push_back(mp.profileId);
  out.insert(out.end(),
             reinterpret_cast<const uint8_t*>(mp.profileName),
             reinterpret_cast<const uint8_t*>(mp.profileName) + sizeof(mp.profileName));

  const uint32_t slotCount = std::min<uint32_t>(mp.slotCount, static_cast<uint32_t>(kMaxMidiSlots));
  state_io::appendU32LE(out, slotCount);
  for (uint32_t i = 0; i < slotCount; ++i) {
    state_io::appendMidiSlot(out, mp.slots[i]);
  }

  const uint32_t crc = crc32Bytes(out.data(), out.size());
  state_io::appendU32LE(out, crc);
  return out;
}

enum class StateLoadStatus : uint8_t {
  Ok = 0,
  Truncated = 1,
  BadMagic = 2,
  UnsupportedVersion = 3,
  BadChecksum = 4,
  MalformedPayload = 5
};

/**
 * Deserializes a versioned binary state payload (accepts BOTH v1 M2.7..M3.1 AND v2 M3.2).
 * On any error (corrupt bytes, truncated buffer, bad CRC, unknown future version),
 * `outState` is left untouched and an explicit error status is returned.
 */
inline StateLoadStatus deserializePluginStateBinary(
    const uint8_t* data,
    size_t size,
    MorsePluginStateData& outState) {
  if (!data || size < 20) return StateLoadStatus::Truncated;
  if (std::memcmp(data, kStateMagic, 4) != 0) return StateLoadStatus::BadMagic;

  // Verify trailing CRC-32 first
  const size_t payloadLen = size - 4;
  size_t crcPos = payloadLen;
  uint32_t storedCrc = 0;
  if (!state_io::readU32LE(data, size, crcPos, storedCrc)) return StateLoadStatus::Truncated;
  const uint32_t computedCrc = crc32Bytes(data, payloadLen);
  if (storedCrc != computedCrc) return StateLoadStatus::BadChecksum;

  size_t pos = 4;
  uint32_t version = 0;
  uint32_t paramCount = 0;
  uint32_t flags = 0;
  if (!state_io::readU32LE(data, payloadLen, pos, version) ||
      !state_io::readU32LE(data, payloadLen, pos, paramCount) ||
      !state_io::readU32LE(data, payloadLen, pos, flags)) {
    return StateLoadStatus::Truncated;
  }

  if (version != kStateVersionV1 && version != kStateVersion) {
    return StateLoadStatus::UnsupportedVersion;
  }
  if (paramCount > 256) {
    return StateLoadStatus::MalformedPayload;
  }

  MorsePluginStateData candidate{};
  initDefaultPluginState(candidate);
  candidate.monoToStereo = (flags & 1u) ? 1 : 0;

  for (uint32_t i = 0; i < paramCount; ++i) {
    uint32_t pid = 0;
    double pval = 0.0;
    if (!state_io::readU32LE(data, payloadLen, pos, pid) ||
        !state_io::readF64LE(data, payloadLen, pos, pval)) {
      return StateLoadStatus::Truncated;
    }
    const int32_t idx = paramIdToIndex(pid);
    if (idx >= 0) {
      candidate.plainParams[idx] = sanitizePlainValue(pid, pval);
    }
  }

  if (!state_io::readSteps(data, payloadLen, pos, candidate.bankAL) ||
      !state_io::readSteps(data, payloadLen, pos, candidate.bankAR) ||
      !state_io::readSteps(data, payloadLen, pos, candidate.bankBL) ||
      !state_io::readSteps(data, payloadLen, pos, candidate.bankBR)) {
    return StateLoadStatus::Truncated;
  }

  if (version == kStateVersion) {
    if (!state_io::readU32LE(data, payloadLen, pos, candidate.performanceLockMask) ||
        !state_io::readU32LE(data, payloadLen, pos, candidate.uiFlags)) {
      return StateLoadStatus::Truncated;
    }
    if (pos + sizeof(candidate.activeUserPresetName) > payloadLen) {
      return StateLoadStatus::Truncated;
    }
    std::memcpy(candidate.activeUserPresetName, data + pos, sizeof(candidate.activeUserPresetName));
    pos += sizeof(candidate.activeUserPresetName);

    if (pos + 4 + sizeof(candidate.midiProfile.profileName) > payloadLen) {
      return StateLoadStatus::Truncated;
    }
    resetMidiProfile(candidate.midiProfile);
    candidate.midiProfile.midiEnabled = data[pos++];
    candidate.midiProfile.programChangeEnabled = data[pos++];
    candidate.midiProfile.channelFilter = data[pos++];
    candidate.midiProfile.profileId = data[pos++];
    std::memcpy(candidate.midiProfile.profileName, data + pos, sizeof(candidate.midiProfile.profileName));
    pos += sizeof(candidate.midiProfile.profileName);

    uint32_t slotCount = 0;
    if (!state_io::readU32LE(data, payloadLen, pos, slotCount)) {
      return StateLoadStatus::Truncated;
    }
    if (slotCount > static_cast<uint32_t>(kMaxMidiSlots)) {
      return StateLoadStatus::MalformedPayload;
    }
    candidate.midiProfile.slotCount = static_cast<uint8_t>(slotCount);
    for (uint32_t i = 0; i < slotCount; ++i) {
      if (!state_io::readMidiSlot(data, payloadLen, pos, candidate.midiProfile.slots[i])) {
        return StateLoadStatus::Truncated;
      }
    }
  }

  sanitizePluginState(candidate);
  outState = candidate;
  return StateLoadStatus::Ok;
}

/**
 * Exports plugin state in the exact Web MORSE JSON preset format (`src/presets/factoryPresets.ts`)
 * for Web <-> Native/VST3 round-trip interchange.
 */
inline std::string exportPluginStateToWebJson(
    const MorsePluginStateData& stateIn,
    const char* presetName = "MORSE Plugin State") {
  MorsePluginStateData s = stateIn;
  sanitizePluginState(s);

  auto appendStepsJson = [](std::string& out, const MorseStepData steps[kMorseMaxSteps]) {
    out += "[";
    char buf[160];
    for (int32_t i = 0; i < kMorseMaxSteps; ++i) {
      if (i > 0) out += ",";
      if (steps[i].gateOverride < 0.0f) {
        std::snprintf(
            buf, sizeof(buf),
            "{\"enabled\":%s,\"tieToNext\":%s,\"level\":%.6f,\"ratchet\":%u,\"gateOverride\":null}",
            steps[i].enabled ? "true" : "false",
            steps[i].tieToNext ? "true" : "false",
            static_cast<double>(steps[i].level),
            static_cast<unsigned>(steps[i].ratchet));
      } else {
        std::snprintf(
            buf, sizeof(buf),
            "{\"enabled\":%s,\"tieToNext\":%s,\"level\":%.6f,\"ratchet\":%u,\"gateOverride\":%.6f}",
            steps[i].enabled ? "true" : "false",
            steps[i].tieToNext ? "true" : "false",
            static_cast<double>(steps[i].level),
            static_cast<unsigned>(steps[i].ratchet),
            static_cast<double>(steps[i].gateOverride));
      }
      out += buf;
    }
    out += "]";
  };

  const int divIdx = static_cast<int>(std::lround(s.plainParams[paramIdToIndex(kParamDivision)]));
  const int shapeIdx = static_cast<int>(std::lround(s.plainParams[paramIdToIndex(kParamShape)]));
  const int stereoIdx = static_cast<int>(std::lround(s.plainParams[paramIdToIndex(kParamStereoMode)]));
  const int chainIdx = static_cast<int>(std::lround(s.plainParams[paramIdToIndex(kParamChain)]));

  static constexpr const char* kShapeJson[4] = { "linear", "smooth", "exponential", "optical" };
  static constexpr const char* kStereoJson[4] = { "linked", "offset", "inverse", "independent" };

  char hdr[1024];
  std::snprintf(
      hdr, sizeof(hdr),
      "{\"id\":\"plugin-export\",\"name\":\"%s\",\"category\":\"Plugin\",\"version\":%d,"
      "\"params\":{\"bpm\":%.4f,\"division\":\"%s\",\"length\":%d,\"swing\":%.6f,\"gate\":%.6f,"
      "\"attackMs\":%.6f,\"releaseMs\":%.6f,\"depth\":%.6f,\"shape\":\"%s\",\"outputDb\":%.6f,"
      "\"mix\":%.6f,\"stereoMode\":\"%s\",\"stereoOffset\":%d,\"monoToStereo\":%s,"
      "\"chainMode\":\"%s\",\"quantizeBankSwitch\":%s},\"patterns\":{\"A\":{\"L\":",
      presetName ? presetName : "MORSE Plugin State",
      kMorsePresetFormatVersion,
      s.plainParams[paramIdToIndex(kParamBpm)],
      kDivisionNames[std::max(0, std::min(kDivisionCount - 1, divIdx))],
      static_cast<int>(std::lround(s.plainParams[paramIdToIndex(kParamSteps)])),
      s.plainParams[paramIdToIndex(kParamSwing)],
      s.plainParams[paramIdToIndex(kParamGate)],
      s.plainParams[paramIdToIndex(kParamAttack)],
      s.plainParams[paramIdToIndex(kParamRelease)],
      s.plainParams[paramIdToIndex(kParamDepth)],
      kShapeJson[std::max(0, std::min(3, shapeIdx))],
      s.plainParams[paramIdToIndex(kParamOutput)],
      s.plainParams[paramIdToIndex(kParamMix)],
      kStereoJson[std::max(0, std::min(3, stereoIdx))],
      static_cast<int>(std::lround(s.plainParams[paramIdToIndex(kParamStereoOffset)])),
      s.monoToStereo ? "true" : "false",
      kChainModeNames[std::max(0, std::min(kChainModeCount - 1, chainIdx))],
      s.plainParams[paramIdToIndex(kParamQuantize)] >= 0.5 ? "true" : "false");

  std::string out(hdr);
  appendStepsJson(out, s.bankAL);
  out += ",\"R\":";
  appendStepsJson(out, s.bankAR);
  out += "},\"B\":{\"L\":";
  appendStepsJson(out, s.bankBL);
  out += ",\"R\":";
  appendStepsJson(out, s.bankBR);
  out += "}}}";
  return out;
}

namespace json_parse {

inline bool findKeyAfter(const std::string& src, size_t startPos, const char* key, size_t& valuePos) {
  std::string needle = std::string("\"") + key + "\"";
  const size_t pos = src.find(needle, startPos);
  if (pos == std::string::npos) return false;
  size_t colon = src.find(':', pos + needle.size());
  if (colon == std::string::npos) return false;
  ++colon;
  while (colon < src.size() && std::isspace(static_cast<unsigned char>(src[colon]))) ++colon;
  valuePos = colon;
  return colon < src.size();
}

inline bool readNumberAt(const std::string& src, size_t pos, double& out) {
  if (pos >= src.size()) return false;
  char* endPtr = nullptr;
  out = std::strtod(src.c_str() + pos, &endPtr);
  return endPtr != (src.c_str() + pos) && std::isfinite(out);
}

inline bool readBoolAt(const std::string& src, size_t pos, bool& out) {
  if (src.compare(pos, 4, "true") == 0) {
    out = true;
    return true;
  }
  if (src.compare(pos, 5, "false") == 0) {
    out = false;
    return true;
  }
  return false;
}

inline bool readStringAt(const std::string& src, size_t pos, std::string& out) {
  if (pos >= src.size() || src[pos] != '"') return false;
  const size_t end = src.find('"', pos + 1);
  if (end == std::string::npos) return false;
  out = src.substr(pos + 1, end - pos - 1);
  return true;
}

inline bool parseStepArray(const std::string& src, size_t arrayStart, MorseStepData dst[kMorseMaxSteps]) {
  if (arrayStart >= src.size() || src[arrayStart] != '[') return false;
  size_t pos = arrayStart + 1;
  int32_t idx = 0;
  while (pos < src.size() && idx < kMorseMaxSteps) {
    while (pos < src.size() && (std::isspace(static_cast<unsigned char>(src[pos])) || src[pos] == ',')) ++pos;
    if (pos >= src.size() || src[pos] == ']') break;
    if (src[pos] != '{') return false;
    const size_t objEnd = src.find('}', pos);
    if (objEnd == std::string::npos) return false;
    const std::string obj = src.substr(pos, objEnd - pos + 1);
    MorseStepData s{ 0, 0, 1, 1.0f, -1.0f };
    size_t vp = 0;
    bool bVal = false;
    double dVal = 0.0;
    if (findKeyAfter(obj, 0, "enabled", vp) && readBoolAt(obj, vp, bVal)) s.enabled = bVal ? 1 : 0;
    if (findKeyAfter(obj, 0, "tieToNext", vp) && readBoolAt(obj, vp, bVal)) s.tieToNext = bVal ? 1 : 0;
    if (findKeyAfter(obj, 0, "level", vp) && readNumberAt(obj, vp, dVal)) s.level = static_cast<float>(dVal);
    if (findKeyAfter(obj, 0, "ratchet", vp) && readNumberAt(obj, vp, dVal)) {
      s.ratchet = static_cast<uint8_t>(std::max(1, std::min(4, static_cast<int>(std::lround(dVal)))));
    }
    if (findKeyAfter(obj, 0, "gateOverride", vp)) {
      if (obj.compare(vp, 4, "null") == 0) {
        s.gateOverride = -1.0f;
      } else if (readNumberAt(obj, vp, dVal)) {
        s.gateOverride = static_cast<float>(dVal);
      }
    }
    sanitizeStep(s);
    dst[idx++] = s;
    pos = objEnd + 1;
  }
  return idx > 0;
}

} // namespace json_parse

/**
 * Imports a Web MORSE JSON preset into `MorsePluginStateData` with strict validation.
 */
inline bool importPluginStateFromWebJson(const std::string& json, MorsePluginStateData& outState) {
  size_t paramsPos = 0;
  size_t patternsPos = 0;
  if (!json_parse::findKeyAfter(json, 0, "params", paramsPos)) return false;
  if (!json_parse::findKeyAfter(json, 0, "patterns", patternsPos)) return false;

  MorsePluginStateData candidate{};
  initDefaultPluginState(candidate);

  const std::string paramsSection =
      json.substr(paramsPos, patternsPos > paramsPos ? patternsPos - paramsPos : json.size() - paramsPos);

  size_t vp = 0;
  double num = 0.0;
  bool flag = false;
  std::string str;

  if (json_parse::findKeyAfter(paramsSection, 0, "bpm", vp) && json_parse::readNumberAt(paramsSection, vp, num)) {
    candidate.plainParams[paramIdToIndex(kParamBpm)] = num;
  }
  if (json_parse::findKeyAfter(paramsSection, 0, "division", vp) && json_parse::readStringAt(paramsSection, vp, str)) {
    for (int i = 0; i < kDivisionCount; ++i) {
      if (str == kDivisionNames[i]) candidate.plainParams[paramIdToIndex(kParamDivision)] = static_cast<double>(i);
    }
  }
  if (json_parse::findKeyAfter(paramsSection, 0, "length", vp) && json_parse::readNumberAt(paramsSection, vp, num)) {
    candidate.plainParams[paramIdToIndex(kParamSteps)] = num;
  }
  if (json_parse::findKeyAfter(paramsSection, 0, "swing", vp) && json_parse::readNumberAt(paramsSection, vp, num)) {
    candidate.plainParams[paramIdToIndex(kParamSwing)] = num;
  }
  if (json_parse::findKeyAfter(paramsSection, 0, "gate", vp) && json_parse::readNumberAt(paramsSection, vp, num)) {
    candidate.plainParams[paramIdToIndex(kParamGate)] = num;
  }
  if (json_parse::findKeyAfter(paramsSection, 0, "attackMs", vp) && json_parse::readNumberAt(paramsSection, vp, num)) {
    candidate.plainParams[paramIdToIndex(kParamAttack)] = num;
  }
  if (json_parse::findKeyAfter(paramsSection, 0, "releaseMs", vp) && json_parse::readNumberAt(paramsSection, vp, num)) {
    candidate.plainParams[paramIdToIndex(kParamRelease)] = num;
  }
  if (json_parse::findKeyAfter(paramsSection, 0, "depth", vp) && json_parse::readNumberAt(paramsSection, vp, num)) {
    candidate.plainParams[paramIdToIndex(kParamDepth)] = num;
  }
  if (json_parse::findKeyAfter(paramsSection, 0, "shape", vp) && json_parse::readStringAt(paramsSection, vp, str)) {
    static constexpr const char* kShapeJson[4] = { "linear", "smooth", "exponential", "optical" };
    for (int i = 0; i < 4; ++i) {
      if (str == kShapeJson[i]) candidate.plainParams[paramIdToIndex(kParamShape)] = static_cast<double>(i);
    }
  }
  if (json_parse::findKeyAfter(paramsSection, 0, "outputDb", vp) && json_parse::readNumberAt(paramsSection, vp, num)) {
    candidate.plainParams[paramIdToIndex(kParamOutput)] = num;
  }
  if (json_parse::findKeyAfter(paramsSection, 0, "mix", vp) && json_parse::readNumberAt(paramsSection, vp, num)) {
    candidate.plainParams[paramIdToIndex(kParamMix)] = num;
  }
  if (json_parse::findKeyAfter(paramsSection, 0, "stereoMode", vp) && json_parse::readStringAt(paramsSection, vp, str)) {
    static constexpr const char* kStereoJson[4] = { "linked", "offset", "inverse", "independent" };
    for (int i = 0; i < 4; ++i) {
      if (str == kStereoJson[i]) candidate.plainParams[paramIdToIndex(kParamStereoMode)] = static_cast<double>(i);
    }
  }
  if (json_parse::findKeyAfter(paramsSection, 0, "stereoOffset", vp) && json_parse::readNumberAt(paramsSection, vp, num)) {
    candidate.plainParams[paramIdToIndex(kParamStereoOffset)] = num;
  }
  if (json_parse::findKeyAfter(paramsSection, 0, "monoToStereo", vp) && json_parse::readBoolAt(paramsSection, vp, flag)) {
    candidate.monoToStereo = flag ? 1 : 0;
  }
  if (json_parse::findKeyAfter(paramsSection, 0, "chainMode", vp) && json_parse::readStringAt(paramsSection, vp, str)) {
    for (int i = 0; i < kChainModeCount; ++i) {
      if (str == kChainModeNames[i]) candidate.plainParams[paramIdToIndex(kParamChain)] = static_cast<double>(i);
    }
  }
  if (json_parse::findKeyAfter(paramsSection, 0, "quantizeBankSwitch", vp) && json_parse::readBoolAt(paramsSection, vp, flag)) {
    candidate.plainParams[paramIdToIndex(kParamQuantize)] = flag ? 1.0 : 0.0;
  }

  size_t bankAPos = 0, bankBPos = 0, arrPos = 0;
  if (!json_parse::findKeyAfter(json, patternsPos, "A", bankAPos)) return false;
  if (!json_parse::findKeyAfter(json, bankAPos, "B", bankBPos)) return false;

  if (!json_parse::findKeyAfter(json, bankAPos, "L", arrPos) ||
      !json_parse::parseStepArray(json, arrPos, candidate.bankAL)) return false;
  if (!json_parse::findKeyAfter(json, bankAPos, "R", arrPos) ||
      !json_parse::parseStepArray(json, arrPos, candidate.bankAR)) return false;
  if (!json_parse::findKeyAfter(json, bankBPos, "L", arrPos) ||
      !json_parse::parseStepArray(json, arrPos, candidate.bankBL)) return false;
  if (!json_parse::findKeyAfter(json, bankBPos, "R", arrPos) ||
      !json_parse::parseStepArray(json, arrPos, candidate.bankBR)) return false;

  sanitizePluginState(candidate);
  outState = candidate;
  return true;
}

} // namespace morse_plugin

#endif /* MORSE_PLUGIN_STATE_H */
