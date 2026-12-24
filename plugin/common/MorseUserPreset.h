#ifndef MORSE_USER_PRESET_H
#define MORSE_USER_PRESET_H

#include "MorsePluginState.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace morse_plugin {

static constexpr int32_t kUserPresetFormatVersion = 1;

struct MorseUserPresetMeta {
  std::string id;
  std::string name;
  std::string category = "User";
  bool favorite = false;
  std::string createdAt;
  std::string updatedAt;
  std::string filePath;
};

struct MorseUserPresetDocument {
  MorseUserPresetMeta meta{};
  MorsePluginStateData state{};
};

inline std::string sanitizePresetFileSlug(const std::string& name) {
  std::string slug;
  slug.reserve(name.size());
  for (char c : name) {
    const unsigned char uc = static_cast<unsigned char>(c);
    if (std::isalnum(uc)) {
      slug.push_back(static_cast<char>(std::tolower(uc)));
    } else if (c == ' ' || c == '-' || c == '_') {
      if (!slug.empty() && slug.back() != '-') slug.push_back('-');
    }
  }
  while (!slug.empty() && slug.back() == '-') slug.pop_back();
  if (slug.empty()) slug = "user-preset";
  if (slug.size() > 48) slug.resize(48);
  return slug;
}

inline std::string escapeJsonString(const std::string& s) {
  std::string out;
  out.reserve(s.size() + 8);
  for (char c : s) {
    if (c == '"') out += "\\\"";
    else if (c == '\\') out += "\\\\";
    else if (static_cast<unsigned char>(c) >= 0x20) out.push_back(c);
  }
  return out;
}

/**
 * Resolves the safe OS user data directory for `.morsepreset` files.
 * NEVER writes into the VST3 plugin bundle/install directory!
 * NON-RT ONLY (never call from audio thread).
 */
inline std::filesystem::path resolveUserPresetDirectory() {
#if defined(_WIN32)
  const char* appData = std::getenv("APPDATA");
  if (appData && appData[0] != '\0') {
    return std::filesystem::path(appData) / "MORSE" / "Presets";
  }
  return std::filesystem::temp_directory_path() / "MORSE" / "Presets";
#elif defined(__APPLE__)
  const char* home = std::getenv("HOME");
  if (home && home[0] != '\0') {
    return std::filesystem::path(home) / "Library" / "Application Support" / "MORSE" / "Presets";
  }
  return std::filesystem::temp_directory_path() / "MORSE" / "Presets";
#else
  const char* xdg = std::getenv("XDG_DATA_HOME");
  if (xdg && xdg[0] != '\0') {
    return std::filesystem::path(xdg) / "morse" / "presets";
  }
  const char* home = std::getenv("HOME");
  if (home && home[0] != '\0') {
    return std::filesystem::path(home) / ".local" / "share" / "morse" / "presets";
  }
  return std::filesystem::temp_directory_path() / "morse" / "presets";
#endif
}

/**
 * Exports a self-contained `.morsepreset` JSON document (musical state only;
 * deliberately independent of MIDI profiles so switching presets never destroys
 * a guitarist's pedalboard setup!).
 */
inline std::string exportUserPresetJson(const MorseUserPresetDocument& doc) {
  const std::string safeName = doc.meta.name.empty() ? "Untitled Preset" : doc.meta.name;
  const std::string safeId = doc.meta.id.empty() ? sanitizePresetFileSlug(safeName) : doc.meta.id;
  const std::string safeCat = doc.meta.category.empty() ? "User" : doc.meta.category;
  const std::string webCore = exportPluginStateToWebJson(doc.state, safeName.c_str());

  // Extract from `"params":` onward so `.morsepreset` stays 100% compatible with Web JSON
  const size_t paramsIdx = webCore.find("\"params\":");
  const std::string body = (paramsIdx != std::string::npos) ? webCore.substr(paramsIdx) : "}";

  std::string out;
  out.reserve(webCore.size() + 256);
  out += "{\"schema\":\"morse.preset\",\"formatVersion\":";
  out += std::to_string(kUserPresetFormatVersion);
  out += ",\"id\":\"";
  out += escapeJsonString(safeId);
  out += "\",\"name\":\"";
  out += escapeJsonString(safeName);
  out += "\",\"category\":\"";
  out += escapeJsonString(safeCat);
  out += "\",\"favorite\":";
  out += doc.meta.favorite ? "true" : "false";
  out += ",\"createdAt\":\"";
  out += escapeJsonString(doc.meta.createdAt);
  out += "\",\"updatedAt\":\"";
  out += escapeJsonString(doc.meta.updatedAt);
  out += "\",";
  out += body;
  return out;
}

/**
 * Validates and imports a `.morsepreset` (or Web MORSE JSON) document.
 * On any corruption, invalid schema, or unsupported future formatVersion,
 * returns `false` and leaves `outDoc` completely untouched.
 */
inline bool importUserPresetJson(const std::string& json, MorseUserPresetDocument& outDoc) {
  if (json.empty() || json.size() > 512 * 1024) return false;

  size_t vp = 0;
  std::string schema;
  if (json_parse::findKeyAfter(json, 0, "schema", vp) && json_parse::readStringAt(json, vp, schema)) {
    if (schema != "morse.preset") return false;
  }

  double fmtVer = 0.0;
  if (json_parse::findKeyAfter(json, 0, "formatVersion", vp) &&
      json_parse::readNumberAt(json, vp, fmtVer)) {
    const int v = static_cast<int>(std::lround(fmtVer));
    if (v < 1 || v > kUserPresetFormatVersion) return false;
  }

  MorsePluginStateData parsedState{};
  if (!importPluginStateFromWebJson(json, parsedState)) {
    return false;
  }

  MorseUserPresetDocument cand{};
  cand.state = parsedState;
  std::string str;
  bool fav = false;
  if (json_parse::findKeyAfter(json, 0, "id", vp) && json_parse::readStringAt(json, vp, str)) {
    cand.meta.id = str;
  }
  if (json_parse::findKeyAfter(json, 0, "name", vp) && json_parse::readStringAt(json, vp, str)) {
    cand.meta.name = str;
  }
  if (cand.meta.name.empty()) cand.meta.name = "Imported Preset";
  if (cand.meta.id.empty()) cand.meta.id = sanitizePresetFileSlug(cand.meta.name);

  if (json_parse::findKeyAfter(json, 0, "category", vp) && json_parse::readStringAt(json, vp, str)) {
    cand.meta.category = str;
  }
  if (json_parse::findKeyAfter(json, 0, "favorite", vp) && json_parse::readBoolAt(json, vp, fav)) {
    cand.meta.favorite = fav;
  }
  if (json_parse::findKeyAfter(json, 0, "createdAt", vp) && json_parse::readStringAt(json, vp, str)) {
    cand.meta.createdAt = str;
  }
  if (json_parse::findKeyAfter(json, 0, "updatedAt", vp) && json_parse::readStringAt(json, vp, str)) {
    cand.meta.updatedAt = str;
  }

  outDoc = cand;
  return true;
}

/**
 * Atomic file save (write temp file + rename) for `.morsepreset` documents.
 * NON-RT ONLY — never invoke on the audio thread!
 */
inline bool saveUserPresetAtomic(
    const std::filesystem::path& directory,
    const MorseUserPresetDocument& doc,
    std::filesystem::path* outSavedPath = nullptr) {
  std::error_code ec;
  std::filesystem::create_directories(directory, ec);
  if (ec) return false;

  const std::string slug = sanitizePresetFileSlug(doc.meta.id.empty() ? doc.meta.name : doc.meta.id);
  const std::filesystem::path finalPath = directory / (slug + ".morsepreset");
  const std::filesystem::path tmpPath = directory / (slug + ".morsepreset.tmp");

  const std::string payload = exportUserPresetJson(doc);
  {
    std::ofstream ofs(tmpPath, std::ios::binary | std::ios::trunc);
    if (!ofs.is_open()) return false;
    ofs.write(payload.data(), static_cast<std::streamsize>(payload.size()));
    ofs.flush();
    if (!ofs.good()) return false;
  }

  std::filesystem::rename(tmpPath, finalPath, ec);
  if (ec) {
    // Windows fallback when destination already exists
    std::filesystem::remove(finalPath, ec);
    ec.clear();
    std::filesystem::rename(tmpPath, finalPath, ec);
    if (ec) {
      std::filesystem::remove(tmpPath, ec);
      return false;
    }
  }
  if (outSavedPath) *outSavedPath = finalPath;
  return true;
}

inline bool loadUserPresetFromFile(
    const std::filesystem::path& filePath,
    MorseUserPresetDocument& outDoc) {
  std::ifstream ifs(filePath, std::ios::binary);
  if (!ifs.is_open()) return false;
  std::ostringstream ss;
  ss << ifs.rdbuf();
  if (!importUserPresetJson(ss.str(), outDoc)) return false;
  outDoc.meta.filePath = filePath.string();
  return true;
}

inline std::vector<MorseUserPresetDocument> listUserPresetsInDirectory(
    const std::filesystem::path& directory) {
  std::vector<MorseUserPresetDocument> list;
  std::error_code ec;
  if (!std::filesystem::exists(directory, ec)) return list;

  for (const auto& entry : std::filesystem::directory_iterator(directory, ec)) {
    if (ec) break;
    if (!entry.is_regular_file()) continue;
    if (entry.path().extension() != ".morsepreset") continue;
    MorseUserPresetDocument doc{};
    if (loadUserPresetFromFile(entry.path(), doc)) {
      list.push_back(std::move(doc));
    }
  }

  std::sort(list.begin(), list.end(), [](const MorseUserPresetDocument& a, const MorseUserPresetDocument& b) {
    if (a.meta.favorite != b.meta.favorite) return a.meta.favorite > b.meta.favorite;
    return a.meta.name < b.meta.name;
  });
  return list;
}

inline bool deleteUserPresetFile(const std::filesystem::path& filePath) {
  std::error_code ec;
  return std::filesystem::remove(filePath, ec) && !ec;
}

} // namespace morse_plugin

#endif /* MORSE_USER_PRESET_H */
