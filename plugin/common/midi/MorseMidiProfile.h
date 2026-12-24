#ifndef MORSE_MIDI_PROFILE_H
#define MORSE_MIDI_PROFILE_H

#include "MorseMidiMapping.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

namespace morse_plugin {

static constexpr int32_t kMidiProfileFormatVersion = 1;

struct MorseMidiProfileData {
  uint8_t midiEnabled = 1;
  uint8_t programChangeEnabled = 1;
  uint8_t channelFilter = kMidiChannelOmni; // 0 = Omni, 1..16 = specific channel
  uint8_t profileId = static_cast<uint8_t>(BuiltinMidiProfileId::MorsePerformanceDefault);
  char profileName[48];
  uint8_t slotCount = 0;
  MorseMidiSlot slots[kMaxMidiSlots];
};

inline void resetMidiSlot(MorseMidiSlot& s) noexcept {
  s.enabled = 0;
  s.channel = kMidiChannelOmni;
  s.cc = kMidiCcUnassigned;
  s.targetKind = static_cast<uint8_t>(MidiTargetKind::None);
  s.targetId = 0;
  s.mode = static_cast<uint8_t>(MidiSlotMode::Direct);
  s.curve = static_cast<uint8_t>(MidiCurve::Linear);
  s.invert = 0;
  s.pickup = 0;
  s.minNorm = 0.0f;
  s.maxNorm = 1.0f;
  s.threshold = 0.5f;
}

inline void resetMidiProfile(MorseMidiProfileData& p) noexcept {
  p.midiEnabled = 1;
  p.programChangeEnabled = 1;
  p.channelFilter = kMidiChannelOmni;
  p.profileId = static_cast<uint8_t>(BuiltinMidiProfileId::Empty);
  std::memset(p.profileName, 0, sizeof(p.profileName));
  p.slotCount = 0;
  for (int32_t i = 0; i < kMaxMidiSlots; ++i) {
    resetMidiSlot(p.slots[i]);
  }
}

inline void setProfileNameSafe(MorseMidiProfileData& p, const char* name) noexcept {
  std::memset(p.profileName, 0, sizeof(p.profileName));
  if (!name) return;
  const size_t len = std::min(sizeof(p.profileName) - 1, std::strlen(name));
  std::memcpy(p.profileName, name, len);
  p.profileName[len] = '\0';
}

inline MorseMidiSlot makeParamSlot(
    uint8_t cc,
    uint32_t paramId,
    MidiSlotMode mode = MidiSlotMode::Direct,
    MidiCurve curve = MidiCurve::Linear,
    float minNorm = 0.0f,
    float maxNorm = 1.0f,
    uint8_t pickup = 0,
    uint8_t invert = 0,
    uint8_t channel = kMidiChannelOmni) noexcept {
  MorseMidiSlot s{};
  s.enabled = 1;
  s.channel = channel;
  s.cc = cc;
  s.targetKind = static_cast<uint8_t>(MidiTargetKind::Parameter);
  s.targetId = paramId;
  s.mode = static_cast<uint8_t>(mode);
  s.curve = static_cast<uint8_t>(curve);
  s.invert = invert;
  s.pickup = pickup;
  s.minNorm = minNorm;
  s.maxNorm = maxNorm;
  s.threshold = 0.5f;
  sanitizeMidiSlot(s);
  return s;
}

inline MorseMidiSlot makeActionSlot(
    uint8_t cc,
    MidiActionId action,
    MidiSlotMode mode = MidiSlotMode::Trigger,
    uint8_t channel = kMidiChannelOmni) noexcept {
  MorseMidiSlot s{};
  s.enabled = 1;
  s.channel = channel;
  s.cc = cc;
  s.targetKind = static_cast<uint8_t>(MidiTargetKind::Action);
  s.targetId = static_cast<uint32_t>(action);
  s.mode = static_cast<uint8_t>(mode);
  s.curve = static_cast<uint8_t>(MidiCurve::Linear);
  s.invert = 0;
  s.pickup = 0;
  s.minNorm = 0.0f;
  s.maxNorm = 1.0f;
  s.threshold = 0.5f;
  sanitizeMidiSlot(s);
  return s;
}

/**
 * Computes the accurate high-water `slotCount` across `p.slots[0..kMaxMidiSlots-1]`
 * after sanitizing each slot, preserving sparse & disabled interior slots without
 * truncating higher populated slots. Empty profiles deterministically yield `0`.
 */
inline uint8_t recomputeMidiProfileSlotCount(MorseMidiProfileData& p) noexcept {
  int32_t highWater = 0;
  for (int32_t i = 0; i < kMaxMidiSlots; ++i) {
    sanitizeMidiSlot(p.slots[i]);
    if (isMidiSlotPopulated(p.slots[i])) {
      highWater = i + 1;
    }
  }
  p.slotCount = static_cast<uint8_t>(highWater);
  return p.slotCount;
}

inline void sanitizeMidiProfile(MorseMidiProfileData& p) noexcept {
  p.midiEnabled = p.midiEnabled ? 1 : 0;
  p.programChangeEnabled = p.programChangeEnabled ? 1 : 0;
  if (p.channelFilter > 16) p.channelFilter = kMidiChannelOmni;
  if (p.profileId > static_cast<uint8_t>(BuiltinMidiProfileId::Custom)) {
    p.profileId = static_cast<uint8_t>(BuiltinMidiProfileId::Custom);
  }
  p.profileName[sizeof(p.profileName) - 1] = '\0';
  if (p.profileName[0] == '\0') {
    setProfileNameSafe(p, builtinMidiProfileName(static_cast<BuiltinMidiProfileId>(p.profileId)));
  }
  if (p.slotCount > static_cast<uint8_t>(kMaxMidiSlots)) {
    p.slotCount = static_cast<uint8_t>(kMaxMidiSlots);
  }
  for (int32_t i = 0; i < kMaxMidiSlots; ++i) {
    if (i < static_cast<int32_t>(p.slotCount)) {
      sanitizeMidiSlot(p.slots[i]);
    } else {
      resetMidiSlot(p.slots[i]);
    }
  }
}

inline void loadBuiltinMidiProfile(BuiltinMidiProfileId id, MorseMidiProfileData& out) noexcept {
  resetMidiProfile(out);
  out.midiEnabled = 1;
  out.programChangeEnabled = 1;
  out.channelFilter = kMidiChannelOmni;
  out.profileId = static_cast<uint8_t>(id);
  setProfileNameSafe(out, builtinMidiProfileName(id));

  int32_t specCount = 0;
  const MorseMidiCanonicalSlotSpec* specs = getBuiltinMidiProfileSlots(id, specCount);
  if (specs != nullptr && specCount > 0) {
    const int32_t limit = std::min(specCount, kMaxMidiSlots);
    for (int32_t i = 0; i < limit; ++i) {
      const MorseMidiCanonicalSlotSpec& sp = specs[i];
      MorseMidiSlot s{};
      s.enabled = 1;
      s.channel = sp.channel;
      s.cc = sp.cc;
      s.targetKind = sp.targetKind;
      s.targetId = sp.targetId;
      s.mode = sp.mode;
      s.curve = sp.curve;
      s.invert = sp.invert;
      s.pickup = sp.pickup;
      s.minNorm = sp.minNorm;
      s.maxNorm = sp.maxNorm;
      s.threshold = 0.5f;
      sanitizeMidiSlot(s);
      out.slots[out.slotCount++] = s;
    }
  }

  sanitizeMidiProfile(out);
}

/**
 * Find an existing slot matching `(channel, cc)` (returns index or -1).
 */
inline int32_t findSlotByChannelCc(
    const MorseMidiProfileData& p,
    uint8_t channel,
    uint8_t cc) noexcept {
  for (int32_t i = 0; i < static_cast<int32_t>(p.slotCount) && i < kMaxMidiSlots; ++i) {
    if (p.slots[i].enabled && p.slots[i].cc == cc &&
        (p.slots[i].channel == channel ||
         p.slots[i].channel == kMidiChannelOmni ||
         channel == kMidiChannelOmni)) {
      return i;
    }
  }
  return -1;
}

/**
 * Assign or replace a MIDI CC mapping cleanly without creating duplicate CC conflicts.
 * Rejects reserved CCs 120..127. Returns the assigned slot index, or -1 if rejected.
 */
inline int32_t assignOrUpdateMidiSlot(
    MorseMidiProfileData& p,
    uint8_t channel,
    uint8_t cc,
    MidiTargetKind targetKind,
    uint32_t targetId,
    MidiSlotMode mode,
    bool replaceExistingTarget = true) noexcept {
  if (!isAssignableMidiCc(static_cast<int32_t>(cc))) return -1;
  if (!isValidMidiTarget(static_cast<uint8_t>(targetKind), targetId)) return -1;

  // Disable any conflicting slot using the same channel+CC on another target
  for (int32_t i = 0; i < static_cast<int32_t>(p.slotCount) && i < kMaxMidiSlots; ++i) {
    if (p.slots[i].enabled && p.slots[i].cc == cc &&
        (p.slots[i].channel == channel || p.slots[i].channel == kMidiChannelOmni || channel == kMidiChannelOmni)) {
      if (p.slots[i].targetKind != static_cast<uint8_t>(targetKind) || p.slots[i].targetId != targetId) {
        p.slots[i].enabled = 0;
        p.slots[i].cc = kMidiCcUnassigned;
      }
    }
  }

  int32_t slotIdx = -1;
  if (replaceExistingTarget) {
    for (int32_t i = 0; i < static_cast<int32_t>(p.slotCount) && i < kMaxMidiSlots; ++i) {
      if (p.slots[i].targetKind == static_cast<uint8_t>(targetKind) &&
          p.slots[i].targetId == targetId) {
        slotIdx = i;
        break;
      }
    }
  }
  if (slotIdx < 0) {
    for (int32_t i = 0; i < static_cast<int32_t>(p.slotCount) && i < kMaxMidiSlots; ++i) {
      if (!p.slots[i].enabled) {
        slotIdx = i;
        break;
      }
    }
  }
  if (slotIdx < 0) {
    if (p.slotCount < static_cast<uint8_t>(kMaxMidiSlots)) {
      slotIdx = static_cast<int32_t>(p.slotCount++);
    } else {
      return -1;
    }
  }

  MorseMidiSlot s{};
  s.enabled = 1;
  s.channel = channel <= 16 ? channel : kMidiChannelOmni;
  s.cc = cc;
  s.targetKind = static_cast<uint8_t>(targetKind);
  s.targetId = targetId;
  s.mode = static_cast<uint8_t>(mode);
  s.curve = static_cast<uint8_t>(MidiCurve::Linear);
  s.invert = 0;
  s.pickup = 0;
  if (targetKind == MidiTargetKind::Parameter && targetId == kParamOutput) {
    s.minNorm = static_cast<float>(conservativeOutputMinNorm());
    s.maxNorm = static_cast<float>(conservativeOutputMaxNorm());
  } else {
    s.minNorm = 0.0f;
    s.maxNorm = 1.0f;
  }
  s.threshold = 0.5f;
  sanitizeMidiSlot(s);
  p.slots[slotIdx] = s;
  p.profileId = static_cast<uint8_t>(BuiltinMidiProfileId::Custom);
  return slotIdx;
}

/**
 * Exports a `.morsemidi` profile as portable validated JSON.
 */
inline std::string exportMidiProfileJson(const MorseMidiProfileData& in) {
  MorseMidiProfileData p = in;
  sanitizeMidiProfile(p);

  std::string out;
  out.reserve(2048);
  char hdr[320];
  std::snprintf(
      hdr, sizeof(hdr),
      "{\"schema\":\"morse.midi.profile\",\"version\":%d,\"name\":\"%s\","
      "\"midiEnabled\":%s,\"programChangeEnabled\":%s,\"channelFilter\":%u,"
      "\"profileId\":%u,\"slots\":[",
      kMidiProfileFormatVersion,
      p.profileName,
      p.midiEnabled ? "true" : "false",
      p.programChangeEnabled ? "true" : "false",
      static_cast<unsigned>(p.channelFilter),
      static_cast<unsigned>(p.profileId));
  out += hdr;

  bool first = true;
  char row[256];
  for (int32_t i = 0; i < static_cast<int32_t>(p.slotCount) && i < kMaxMidiSlots; ++i) {
    const MorseMidiSlot& s = p.slots[i];
    if (!s.enabled) continue;
    if (!first) out += ",";
    first = false;
    std::snprintf(
        row, sizeof(row),
        "{\"channel\":%u,\"cc\":%u,\"targetKind\":%u,\"targetId\":%u,"
        "\"mode\":%u,\"curve\":%u,\"invert\":%s,\"pickup\":%s,"
        "\"minNorm\":%.6f,\"maxNorm\":%.6f,\"threshold\":%.4f}",
        static_cast<unsigned>(s.channel),
        static_cast<unsigned>(s.cc),
        static_cast<unsigned>(s.targetKind),
        static_cast<unsigned>(s.targetId),
        static_cast<unsigned>(s.mode),
        static_cast<unsigned>(s.curve),
        s.invert ? "true" : "false",
        s.pickup ? "true" : "false",
        static_cast<double>(s.minNorm),
        static_cast<double>(s.maxNorm),
        static_cast<double>(s.threshold));
    out += row;
  }
  out += "]}";
  return out;
}

namespace midi_json {

inline bool findKey(const std::string& src, size_t start, const char* key, size_t& valPos) {
  std::string needle = std::string("\"") + key + "\"";
  const size_t pos = src.find(needle, start);
  if (pos == std::string::npos) return false;
  size_t colon = src.find(':', pos + needle.size());
  if (colon == std::string::npos) return false;
  ++colon;
  while (colon < src.size() && std::isspace(static_cast<unsigned char>(src[colon]))) ++colon;
  valPos = colon;
  return colon < src.size();
}

inline bool readNum(const std::string& src, size_t pos, double& out) {
  if (pos >= src.size()) return false;
  char* end = nullptr;
  out = std::strtod(src.c_str() + pos, &end);
  return end != (src.c_str() + pos) && std::isfinite(out);
}

inline bool readBool(const std::string& src, size_t pos, bool& out) {
  if (src.compare(pos, 4, "true") == 0) { out = true; return true; }
  if (src.compare(pos, 5, "false") == 0) { out = false; return true; }
  return false;
}

inline bool readStr(const std::string& src, size_t pos, std::string& out) {
  if (pos >= src.size() || src[pos] != '"') return false;
  const size_t end = src.find('"', pos + 1);
  if (end == std::string::npos) return false;
  out = src.substr(pos + 1, end - pos - 1);
  return true;
}

} // namespace midi_json

/**
 * Strictly validates and imports a `.morsemidi` JSON profile.
 * On error (corrupt JSON, unsupported version, wrong schema), leaves `out` untouched.
 */
inline bool importMidiProfileJson(const std::string& json, MorseMidiProfileData& out) {
  size_t vp = 0;
  std::string schema;
  double ver = 0.0;
  if (!midi_json::findKey(json, 0, "schema", vp) || !midi_json::readStr(json, vp, schema)) return false;
  if (schema != "morse.midi.profile") return false;
  if (!midi_json::findKey(json, 0, "version", vp) || !midi_json::readNum(json, vp, ver)) return false;
  if (static_cast<int>(std::lround(ver)) != kMidiProfileFormatVersion) return false;

  size_t slotsPos = 0;
  if (!midi_json::findKey(json, 0, "slots", slotsPos) || json[slotsPos] != '[') return false;

  MorseMidiProfileData cand;
  resetMidiProfile(cand);
  cand.profileId = static_cast<uint8_t>(BuiltinMidiProfileId::Custom);
  std::string name;
  if (midi_json::findKey(json, 0, "name", vp) && midi_json::readStr(json, vp, name)) {
    setProfileNameSafe(cand, name.c_str());
  } else {
    setProfileNameSafe(cand, "Imported MIDI Profile");
  }
  bool b = false;
  double num = 0.0;
  if (midi_json::findKey(json, 0, "midiEnabled", vp) && midi_json::readBool(json, vp, b)) {
    cand.midiEnabled = b ? 1 : 0;
  }
  if (midi_json::findKey(json, 0, "programChangeEnabled", vp) && midi_json::readBool(json, vp, b)) {
    cand.programChangeEnabled = b ? 1 : 0;
  }
  if (midi_json::findKey(json, 0, "channelFilter", vp) && midi_json::readNum(json, vp, num)) {
    cand.channelFilter = static_cast<uint8_t>(std::max(0, std::min(16, static_cast<int>(std::lround(num)))));
  }
  if (midi_json::findKey(json, 0, "profileId", vp) && midi_json::readNum(json, vp, num)) {
    cand.profileId = static_cast<uint8_t>(std::max(0, std::min(6, static_cast<int>(std::lround(num)))));
  }

  size_t pos = slotsPos + 1;
  while (pos < json.size() && cand.slotCount < static_cast<uint8_t>(kMaxMidiSlots)) {
    while (pos < json.size() && (std::isspace(static_cast<unsigned char>(json[pos])) || json[pos] == ',')) ++pos;
    if (pos >= json.size() || json[pos] == ']') break;
    if (json[pos] != '{') return false;
    const size_t objEnd = json.find('}', pos);
    if (objEnd == std::string::npos) return false;
    const std::string obj = json.substr(pos, objEnd - pos + 1);

    MorseMidiSlot s{};
    s.enabled = 1;
    if (midi_json::findKey(obj, 0, "channel", vp) && midi_json::readNum(obj, vp, num)) {
      s.channel = static_cast<uint8_t>(std::max(0, std::min(16, static_cast<int>(std::lround(num)))));
    }
    if (!midi_json::findKey(obj, 0, "cc", vp) || !midi_json::readNum(obj, vp, num)) {
      pos = objEnd + 1;
      continue;
    }
    const int ccInt = static_cast<int>(std::lround(num));
    if (!isAssignableMidiCc(ccInt)) {
      // Reject reserved CC 120..127 gracefully
      pos = objEnd + 1;
      continue;
    }
    s.cc = static_cast<uint8_t>(ccInt);

    if (midi_json::findKey(obj, 0, "targetKind", vp) && midi_json::readNum(obj, vp, num)) {
      s.targetKind = static_cast<uint8_t>(std::max(0, std::min(1, static_cast<int>(std::lround(num)))));
    }
    if (midi_json::findKey(obj, 0, "targetId", vp) && midi_json::readNum(obj, vp, num)) {
      s.targetId = static_cast<uint32_t>(std::max(0, static_cast<int>(std::lround(num))));
    }
    if (midi_json::findKey(obj, 0, "mode", vp) && midi_json::readNum(obj, vp, num)) {
      s.mode = static_cast<uint8_t>(std::max(0, std::min(4, static_cast<int>(std::lround(num)))));
    }
    if (midi_json::findKey(obj, 0, "curve", vp) && midi_json::readNum(obj, vp, num)) {
      s.curve = static_cast<uint8_t>(std::max(0, std::min(3, static_cast<int>(std::lround(num)))));
    }
    if (midi_json::findKey(obj, 0, "invert", vp) && midi_json::readBool(obj, vp, b)) s.invert = b ? 1 : 0;
    if (midi_json::findKey(obj, 0, "pickup", vp) && midi_json::readBool(obj, vp, b)) s.pickup = b ? 1 : 0;
    if (midi_json::findKey(obj, 0, "minNorm", vp) && midi_json::readNum(obj, vp, num)) s.minNorm = static_cast<float>(num);
    if (midi_json::findKey(obj, 0, "maxNorm", vp) && midi_json::readNum(obj, vp, num)) s.maxNorm = static_cast<float>(num);
    if (midi_json::findKey(obj, 0, "threshold", vp) && midi_json::readNum(obj, vp, num)) s.threshold = static_cast<float>(num);

    sanitizeMidiSlot(s);
    if (s.enabled) {
      cand.slots[cand.slotCount++] = s;
    }
    pos = objEnd + 1;
  }

  sanitizeMidiProfile(cand);
  out = cand;
  return true;
}

} // namespace morse_plugin

#endif /* MORSE_MIDI_PROFILE_H */
