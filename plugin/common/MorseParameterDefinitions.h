#ifndef MORSE_PARAMETER_DEFINITIONS_H
#define MORSE_PARAMETER_DEFINITIONS_H

#include "MorseFactoryPresets.h"
#include "MorseParameterIds.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>

namespace morse_plugin {

enum class ParamScale : uint8_t {
  Linear = 0,
  Logarithmic = 1,
  Stepped = 2,
  Boolean = 3
};

struct MorseParameterSpec {
  uint32_t id;
  const char* name;
  const char* shortName;
  const char* units;
  ParamScale scale;
  double minPlain;
  double maxPlain;
  double defaultPlain;
  int32_t stepCount; /* 0 = continuous, >= 1 = discrete steps */
  bool isBypass;
  bool isProgramChange;
};

static constexpr int32_t kDivisionCount = 14;
static constexpr const char* kDivisionNames[kDivisionCount] = {
  "1/1", "1/2", "1/4", "1/8", "1/16", "1/32", "1/64",
  "1/4T", "1/8T", "1/16T", "1/32T",
  "1/4D", "1/8D", "1/16D"
};

static constexpr double kDivisionMultipliers[kDivisionCount] = {
  4.0, 2.0, 1.0, 0.5, 0.25, 0.125, 0.0625,
  1.0 * (2.0 / 3.0), 0.5 * (2.0 / 3.0), 0.25 * (2.0 / 3.0), 0.125 * (2.0 / 3.0),
  1.5, 0.75, 0.375
};

static constexpr int32_t kShapeCount = 4;
static constexpr const char* kShapeNames[kShapeCount] = {
  "Linear", "Smooth", "Exponential", "Optical"
};

static constexpr int32_t kStereoModeCount = 4;
static constexpr const char* kStereoModeNames[kStereoModeCount] = {
  "Linked", "Offset", "Inverse", "Independent"
};

static constexpr int32_t kChainModeCount = 6;
static constexpr const char* kChainModeNames[kChainModeCount] = {
  "A", "B", "AB", "AABB", "AAAB", "ABBA"
};

static constexpr const char* kSyncModeNames[2] = { "Internal", "Host Sync" };
static constexpr const char* kPatternBankNames[2] = { "A", "B" };

static constexpr MorseParameterSpec kParameterSpecs[kNumPluginParameters] = {
  { kParamBypass,        "Bypass",         "Byp",   "",    ParamScale::Boolean,     0.0,   1.0,   0.0,  1,  true,  false },
  { kParamSync,          "Sync Mode",      "Sync",  "",    ParamScale::Boolean,     0.0,   1.0,   1.0,  1,  false, false },
  { kParamBpm,           "BPM",            "BPM",   "BPM", ParamScale::Linear,     30.0, 300.0, 122.0,  0,  false, false },
  { kParamDivision,      "Division",       "Div",   "",    ParamScale::Stepped,     0.0,  13.0,   4.0, 13,  false, false },
  { kParamSteps,         "Steps",          "Len",   "",    ParamScale::Stepped,     1.0,  32.0,  16.0, 31,  false, false },
  { kParamGate,          "Gate",           "Gate",  "%",   ParamScale::Linear,      0.01,  1.0,   0.72, 0,  false, false },
  { kParamAttack,        "Attack",         "Atk",   "ms",  ParamScale::Logarithmic, 0.1, 150.0,   2.0,  0,  false, false },
  { kParamRelease,       "Release",        "Rel",   "ms",  ParamScale::Logarithmic, 0.1, 250.0,   4.5,  0,  false, false },
  { kParamDepth,         "Depth",          "Depth", "%",   ParamScale::Linear,      0.0,   1.0,   1.0,  0,  false, false },
  { kParamShape,         "Shape",          "Shape", "",    ParamScale::Stepped,     0.0,   3.0,   1.0,  3,  false, false },
  { kParamSwing,         "Swing",          "Swing", "%",   ParamScale::Linear,      0.5,   0.75,  0.5,  0,  false, false },
  { kParamMix,           "Mix",            "Mix",   "%",   ParamScale::Linear,      0.0,   1.0,   1.0,  0,  false, false },
  { kParamOutput,        "Output",         "Out",   "dB",  ParamScale::Linear,    -24.0,  12.0,   0.0,  0,  false, false },
  { kParamStereoMode,    "Stereo Mode",    "StMd",  "",    ParamScale::Stepped,     0.0,   3.0,   0.0,  3,  false, false },
  { kParamStereoOffset,  "Stereo Offset",  "StOf",  "",    ParamScale::Stepped,     0.0,  31.0,   0.0, 31,  false, false },
  { kParamPattern,       "Pattern Bank",   "Bank",  "",    ParamScale::Boolean,     0.0,   1.0,   0.0,  1,  false, false },
  { kParamChain,         "Chain Mode",     "Chain", "",    ParamScale::Stepped,     0.0,   5.0,   0.0,  5,  false, false },
  { kParamQuantize,      "Quantize Switch","Quant", "",    ParamScale::Boolean,     0.0,   1.0,   1.0,  1,  false, false },
  { kParamFactoryPreset, "Factory Preset", "Prst",  "",    ParamScale::Stepped,     0.0,  15.0,   2.0, 15,  false, true  }
};

inline double clampDouble(double v, double lo, double hi) {
  if (!std::isfinite(v)) return lo;
  if (v < lo) return lo;
  if (v > hi) return hi;
  return v;
}

inline const MorseParameterSpec* getParameterSpec(uint32_t id) {
  const int32_t idx = paramIdToIndex(id);
  if (idx < 0) return nullptr;
  return &kParameterSpecs[idx];
}

inline double sanitizePlainValue(uint32_t id, double plain) {
  const MorseParameterSpec* spec = getParameterSpec(id);
  if (!spec) return 0.0;
  if (!std::isfinite(plain)) return spec->defaultPlain;
  double clamped = clampDouble(plain, spec->minPlain, spec->maxPlain);
  if (spec->scale == ParamScale::Boolean) {
    return clamped >= 0.5 ? 1.0 : 0.0;
  }
  if (spec->scale == ParamScale::Stepped) {
    return std::round(clamped);
  }
  return clamped;
}

inline double normalizedToPlain(uint32_t id, double norm) {
  const MorseParameterSpec* spec = getParameterSpec(id);
  if (!spec) return 0.0;
  const double n = clampDouble(norm, 0.0, 1.0);
  switch (spec->scale) {
    case ParamScale::Boolean:
      return n >= 0.5 ? 1.0 : 0.0;
    case ParamScale::Stepped: {
      const double raw = spec->minPlain + n * (spec->maxPlain - spec->minPlain);
      return clampDouble(std::round(raw), spec->minPlain, spec->maxPlain);
    }
    case ParamScale::Logarithmic: {
      // Exact match to src/state/parameters.ts logNormalizedToValue()
      const double ratio = spec->maxPlain / spec->minPlain;
      return clampDouble(spec->minPlain * std::pow(ratio, n), spec->minPlain, spec->maxPlain);
    }
    case ParamScale::Linear:
    default:
      return clampDouble(spec->minPlain + n * (spec->maxPlain - spec->minPlain),
                         spec->minPlain, spec->maxPlain);
  }
}

inline double plainToNormalized(uint32_t id, double plain) {
  const MorseParameterSpec* spec = getParameterSpec(id);
  if (!spec) return 0.0;
  const double v = sanitizePlainValue(id, plain);
  const double span = spec->maxPlain - spec->minPlain;
  if (span <= 0.0) return 0.0;
  switch (spec->scale) {
    case ParamScale::Boolean:
      return v >= 0.5 ? 1.0 : 0.0;
    case ParamScale::Logarithmic: {
      // Exact match to src/state/parameters.ts logValueToNormalized()
      const double num = std::log(v / spec->minPlain);
      const double den = std::log(spec->maxPlain / spec->minPlain);
      return clampDouble(den > 0.0 ? (num / den) : 0.0, 0.0, 1.0);
    }
    case ParamScale::Stepped:
    case ParamScale::Linear:
    default:
      return clampDouble((v - spec->minPlain) / span, 0.0, 1.0);
  }
}

inline void formatPlainValue(uint32_t id, double plain, char* buf, size_t bufSize) {
  if (!buf || bufSize == 0) return;
  const double v = sanitizePlainValue(id, plain);
  switch (id) {
    case kParamBypass:
    case kParamQuantize:
      std::snprintf(buf, bufSize, "%s", v >= 0.5 ? "On" : "Off");
      break;
    case kParamSync:
      std::snprintf(buf, bufSize, "%s", kSyncModeNames[v >= 0.5 ? 1 : 0]);
      break;
    case kParamBpm:
      std::snprintf(buf, bufSize, "%.1f BPM", v);
      break;
    case kParamDivision: {
      const int idx = std::max(0, std::min(kDivisionCount - 1, static_cast<int>(std::lround(v))));
      std::snprintf(buf, bufSize, "%s", kDivisionNames[idx]);
      break;
    }
    case kParamSteps:
      std::snprintf(buf, bufSize, "%d", static_cast<int>(std::lround(v)));
      break;
    case kParamGate:
    case kParamDepth:
    case kParamSwing:
    case kParamMix:
      std::snprintf(buf, bufSize, "%.0f%%", v * 100.0);
      break;
    case kParamAttack:
    case kParamRelease:
      std::snprintf(buf, bufSize, "%.1f ms", v);
      break;
    case kParamShape: {
      const int idx = std::max(0, std::min(kShapeCount - 1, static_cast<int>(std::lround(v))));
      std::snprintf(buf, bufSize, "%s", kShapeNames[idx]);
      break;
    }
    case kParamOutput:
      std::snprintf(buf, bufSize, "%+.1f dB", v);
      break;
    case kParamStereoMode: {
      const int idx = std::max(0, std::min(kStereoModeCount - 1, static_cast<int>(std::lround(v))));
      std::snprintf(buf, bufSize, "%s", kStereoModeNames[idx]);
      break;
    }
    case kParamStereoOffset:
      std::snprintf(buf, bufSize, "%d steps", static_cast<int>(std::lround(v)));
      break;
    case kParamPattern:
      std::snprintf(buf, bufSize, "%s", kPatternBankNames[v >= 0.5 ? 1 : 0]);
      break;
    case kParamChain: {
      const int idx = std::max(0, std::min(kChainModeCount - 1, static_cast<int>(std::lround(v))));
      std::snprintf(buf, bufSize, "%s", kChainModeNames[idx]);
      break;
    }
    case kParamFactoryPreset: {
      const int idx = std::max(
          0, std::min(kMorseFactoryPresetCount - 1, static_cast<int>(std::lround(v))));
      std::snprintf(buf, bufSize, "%s", kMorseFactoryPresets[idx].name);
      break;
    }
    default:
      std::snprintf(buf, bufSize, "%.3f", v);
      break;
  }
}

namespace detail {
inline bool equalsIgnoreCaseAscii(const char* a, const char* b) {
  if (!a || !b) return false;
  while (*a && *b) {
    char ca = (*a >= 'A' && *a <= 'Z') ? static_cast<char>(*a - 'A' + 'a') : *a;
    char cb = (*b >= 'A' && *b <= 'Z') ? static_cast<char>(*b - 'A' + 'a') : *b;
    if (ca != cb) return false;
    ++a;
    ++b;
  }
  return *a == '\0' && *b == '\0';
}
} // namespace detail

/**
 * Parses a human-readable string from a generic DAW editor into a plain
 * parameter value. Supports exact/case-insensitive enum labels (divisions,
 * shapes, stereo modes, chain modes, sync, banks, on/off, all 16 factory
 * presets) as well as numeric values (with optional %, dB, ms, BPM suffixes).
 */
inline bool parsePlainValue(uint32_t id, const char* text, double& outPlain) {
  if (!text) return false;
  while (*text == ' ' || *text == '\t') ++text;
  if (*text == '\0') return false;

  // Trim trailing whitespace into a small stack buffer
  char trimmed[128];
  size_t len = 0;
  while (text[len] != '\0' && len + 1 < sizeof(trimmed)) {
    trimmed[len] = text[len];
    ++len;
  }
  while (len > 0 && (trimmed[len - 1] == ' ' || trimmed[len - 1] == '\t')) --len;
  trimmed[len] = '\0';
  if (len == 0) return false;

  switch (id) {
    case kParamBypass:
    case kParamQuantize:
      if (detail::equalsIgnoreCaseAscii(trimmed, "on") || detail::equalsIgnoreCaseAscii(trimmed, "true") ||
          detail::equalsIgnoreCaseAscii(trimmed, "1")) {
        outPlain = 1.0;
        return true;
      }
      if (detail::equalsIgnoreCaseAscii(trimmed, "off") || detail::equalsIgnoreCaseAscii(trimmed, "false") ||
          detail::equalsIgnoreCaseAscii(trimmed, "0")) {
        outPlain = 0.0;
        return true;
      }
      break;
    case kParamSync:
      for (int i = 0; i < 2; ++i) {
        if (detail::equalsIgnoreCaseAscii(trimmed, kSyncModeNames[i])) {
          outPlain = static_cast<double>(i);
          return true;
        }
      }
      break;
    case kParamDivision:
      for (int i = 0; i < kDivisionCount; ++i) {
        if (detail::equalsIgnoreCaseAscii(trimmed, kDivisionNames[i])) {
          outPlain = static_cast<double>(i);
          return true;
        }
      }
      break;
    case kParamShape:
      for (int i = 0; i < kShapeCount; ++i) {
        if (detail::equalsIgnoreCaseAscii(trimmed, kShapeNames[i])) {
          outPlain = static_cast<double>(i);
          return true;
        }
      }
      break;
    case kParamStereoMode:
      for (int i = 0; i < kStereoModeCount; ++i) {
        if (detail::equalsIgnoreCaseAscii(trimmed, kStereoModeNames[i])) {
          outPlain = static_cast<double>(i);
          return true;
        }
      }
      break;
    case kParamPattern:
      for (int i = 0; i < 2; ++i) {
        if (detail::equalsIgnoreCaseAscii(trimmed, kPatternBankNames[i])) {
          outPlain = static_cast<double>(i);
          return true;
        }
      }
      break;
    case kParamChain:
      for (int i = 0; i < kChainModeCount; ++i) {
        if (detail::equalsIgnoreCaseAscii(trimmed, kChainModeNames[i])) {
          outPlain = static_cast<double>(i);
          return true;
        }
      }
      break;
    case kParamFactoryPreset:
      for (int i = 0; i < kMorseFactoryPresetCount; ++i) {
        if (detail::equalsIgnoreCaseAscii(trimmed, kMorseFactoryPresets[i].name)) {
          outPlain = static_cast<double>(i);
          return true;
        }
      }
      break;
    default:
      break;
  }

  // Fallback: numeric parse (e.g. "128 BPM", "75%", "-6.0 dB", "12.5 ms")
  char* endPtr = nullptr;
  const double parsed = std::strtod(trimmed, &endPtr);
  if (endPtr == trimmed || !std::isfinite(parsed)) {
    return false;
  }
  if (id == kParamGate || id == kParamDepth || id == kParamSwing || id == kParamMix) {
    // Percentage-formatted parameters accept either "50%" / "72" (>1.0) or normalized-plain "0.72"
    const bool hasPercent = (endPtr && (*endPtr == '%' || (endPtr[0] == ' ' && endPtr[1] == '%')));
    const double scaled = (hasPercent || parsed > 1.0) ? (parsed * 0.01) : parsed;
    outPlain = sanitizePlainValue(id, scaled);
    return true;
  }
  outPlain = sanitizePlainValue(id, parsed);
  return true;
}

} // namespace morse_plugin

#endif /* MORSE_PARAMETER_DEFINITIONS_H */
