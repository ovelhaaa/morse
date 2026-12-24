#ifndef MORSE_USER_PRESET_STORE_H
#define MORSE_USER_PRESET_STORE_H

#include "MorseUserPreset.h"
#include "midi/MorseMidiContract.generated.h"

#include <algorithm>
#include <cstdio>
#include <ctime>
#include <filesystem>
#include <string>
#include <vector>

namespace morse_plugin {

/**
 * Non-RT User Preset Store for MORSE (v0.3.2.1).
 *
 * Strictly executes ONLY on UI / host message threads (NEVER on the audio thread).
 * Persists `.morsepreset` documents atomically into an OS user-data directory
 * (or an injected directory during automated tests) and maintains an in-memory
 * sorted mirror (favorites first, then alphabetical) capped at `kMaxUserPresetSlots`.
 *
 * Loading a user preset applies musical parameters + 4 pattern banks while:
 *  - respecting the active `performanceLockMask`, and
 *  - NEVER overwriting or mutating the active `MorseMidiProfileData`.
 */
class MorseUserPresetStore {
public:
  enum ActionType : int32_t {
    kActionSaveCurrent = 1,
    kActionLoad = 2,
    kActionDuplicate = 3,
    kActionDelete = 4,
    kActionToggleFavorite = 5,
    kActionRename = 6,
    kActionOverwrite = 7
  };

  explicit MorseUserPresetStore(std::filesystem::path dir = resolveUserPresetDirectory())
      : directory_(std::move(dir)) {}

  void setDirectory(const std::filesystem::path& dir) {
    directory_ = dir;
    refreshFromDisk();
  }

  const std::filesystem::path& directory() const noexcept { return directory_; }

  void refreshFromDisk() {
    entries_ = listUserPresetsInDirectory(directory_);
    if (entries_.size() > static_cast<size_t>(kMaxUserPresetSlots)) {
      entries_.resize(static_cast<size_t>(kMaxUserPresetSlots));
    }
  }

  int32_t count() const noexcept {
    return static_cast<int32_t>(entries_.size());
  }

  const MorseUserPresetDocument* at(int32_t idx) const noexcept {
    if (idx < 0 || idx >= static_cast<int32_t>(entries_.size())) return nullptr;
    return &entries_[static_cast<size_t>(idx)];
  }

  /**
   * Saves the current musical state as a new `.morsepreset` file atomically.
   * Returns the resulting index in `entries_` after reload, or -1 on failure.
   */
  int32_t saveCurrent(const MorsePluginStateData& currentState, const char* requestedName = nullptr) {
    refreshFromDisk();
    if (static_cast<int32_t>(entries_.size()) >= kMaxUserPresetSlots) {
      return -1;
    }

    std::string baseName = (requestedName && requestedName[0] != '\0')
                               ? std::string(requestedName)
                               : makeDefaultPresetName();
    std::string uniqueId = makeUniqueSlug(baseName);

    MorseUserPresetDocument doc{};
    doc.meta.id = uniqueId;
    doc.meta.name = baseName;
    doc.meta.category = "User";
    doc.meta.favorite = false;
    doc.meta.createdAt = nowIsoUtc();
    doc.meta.updatedAt = doc.meta.createdAt;
    doc.state = currentState;

    std::filesystem::path savedPath;
    if (!saveUserPresetAtomic(directory_, doc, &savedPath)) {
      return -1;
    }

    refreshFromDisk();
    return findIndexById(uniqueId);
  }

  /**
   * Overwrites an existing user preset slot's musical state atomically while
   * keeping its metadata (`id`, `name`, `favorite`, `createdAt`).
   */
  bool overwriteSlot(int32_t slotIdx, const MorsePluginStateData& currentState) {
    refreshFromDisk();
    if (slotIdx < 0 || slotIdx >= static_cast<int32_t>(entries_.size())) return false;
    MorseUserPresetDocument doc = entries_[static_cast<size_t>(slotIdx)];
    doc.state = currentState;
    doc.meta.updatedAt = nowIsoUtc();
    if (!saveUserPresetAtomic(directory_, doc)) {
      return false;
    }
    refreshFromDisk();
    return true;
  }

  /**
   * Loads a user preset by index (re-reads from disk if available) and returns
   * a validated `MorseUserPresetDocument`. Leaves `outDoc` untouched on failure.
   */
  bool loadSlot(int32_t slotIdx, MorseUserPresetDocument& outDoc) {
    if (entries_.empty()) refreshFromDisk();
    if (slotIdx < 0 || slotIdx >= static_cast<int32_t>(entries_.size())) return false;
    const auto& entry = entries_[static_cast<size_t>(slotIdx)];
    if (!entry.meta.filePath.empty()) {
      MorseUserPresetDocument fresh{};
      if (loadUserPresetFromFile(entry.meta.filePath, fresh)) {
        outDoc = fresh;
        return true;
      }
    }
    outDoc = entry;
    return true;
  }

  /**
   * Duplicates an existing user preset slot with a unique slug & "COPY" suffix.
   */
  int32_t duplicateSlot(int32_t slotIdx) {
    refreshFromDisk();
    if (slotIdx < 0 || slotIdx >= static_cast<int32_t>(entries_.size())) return -1;
    if (static_cast<int32_t>(entries_.size()) >= kMaxUserPresetSlots) return -1;

    MorseUserPresetDocument copy = entries_[static_cast<size_t>(slotIdx)];
    const std::string base = copy.meta.name.size() > 24 ? copy.meta.name.substr(0, 24) : copy.meta.name;
    copy.meta.name = base + " COPY";
    copy.meta.id = makeUniqueSlug(copy.meta.name);
    copy.meta.favorite = false;
    copy.meta.createdAt = nowIsoUtc();
    copy.meta.updatedAt = copy.meta.createdAt;
    copy.meta.filePath.clear();

    if (!saveUserPresetAtomic(directory_, copy)) {
      return -1;
    }
    refreshFromDisk();
    return findIndexById(copy.meta.id);
  }

  /**
   * Renames an existing user preset slot atomically on disk (cleanly removing
   * the previous file if the slug changes).
   */
  int32_t renameSlot(int32_t slotIdx, const char* requestedName) {
    refreshFromDisk();
    if (slotIdx < 0 || slotIdx >= static_cast<int32_t>(entries_.size())) return -1;

    MorseUserPresetDocument doc = entries_[static_cast<size_t>(slotIdx)];
    const std::string oldPath = doc.meta.filePath;
    std::string nextName;
    if (requestedName && requestedName[0] != '\0') {
      nextName = requestedName;
    } else {
      if (doc.meta.name.find("LIVE") != std::string::npos) {
        nextName = "STAGE PRESET " + std::to_string(slotIdx + 1);
      } else {
        const std::string trimmed = doc.meta.name.size() > 14 ? doc.meta.name.substr(0, 14) : doc.meta.name;
        nextName = trimmed + " LIVE";
      }
    }

    const std::string oldId = doc.meta.id;
    doc.meta.name = nextName;
    const std::string candidateSlug = sanitizePresetFileSlug(nextName);
    if (candidateSlug != oldId) {
      doc.meta.id = makeUniqueSlug(nextName);
    }
    doc.meta.updatedAt = nowIsoUtc();

    std::filesystem::path newPath;
    if (!saveUserPresetAtomic(directory_, doc, &newPath)) {
      return -1;
    }
    if (!oldPath.empty() && std::filesystem::path(oldPath) != newPath) {
      deleteUserPresetFile(oldPath);
    }
    refreshFromDisk();
    return findIndexById(doc.meta.id);
  }

  /**
   * Toggles the favorite flag on an existing user preset slot and persists atomically.
   */
  int32_t toggleFavoriteSlot(int32_t slotIdx) {
    refreshFromDisk();
    if (slotIdx < 0 || slotIdx >= static_cast<int32_t>(entries_.size())) return -1;
    MorseUserPresetDocument doc = entries_[static_cast<size_t>(slotIdx)];
    doc.meta.favorite = !doc.meta.favorite;
    doc.meta.updatedAt = nowIsoUtc();
    if (!saveUserPresetAtomic(directory_, doc)) {
      return -1;
    }
    const std::string id = doc.meta.id;
    refreshFromDisk();
    return findIndexById(id);
  }

  /**
   * Deletes an existing user preset slot's `.morsepreset` file from disk.
   */
  bool deleteSlot(int32_t slotIdx) {
    refreshFromDisk();
    if (slotIdx < 0 || slotIdx >= static_cast<int32_t>(entries_.size())) return false;
    const std::string fp = entries_[static_cast<size_t>(slotIdx)].meta.filePath;
    if (fp.empty()) return false;
    const bool ok = deleteUserPresetFile(fp);
    refreshFromDisk();
    return ok;
  }

  /**
   * Applies a loaded user preset onto `targetState` respecting `performanceLockMask`
   * and strictly preserving `targetState.midiProfile`, `performanceLockMask`, and `uiFlags`.
   */
  static void applyUserPresetRespectingLocks(
      const MorseUserPresetDocument& doc,
      MorsePluginStateData& targetState) noexcept {
    const uint32_t lockMask = targetState.performanceLockMask;
    for (int32_t i = 0; i < kNumPluginParameters; ++i) {
      const uint32_t pid = paramIndexToId(i);
      if (pid == kParamBypass || pid == kParamSync || pid == kParamFactoryPreset) {
        continue;
      }
      if (isParamLockedByPerfMask(pid, lockMask)) {
        continue;
      }
      targetState.plainParams[i] = sanitizePlainValue(pid, doc.state.plainParams[i]);
    }
    targetState.monoToStereo = doc.state.monoToStereo ? 1 : 0;
    std::memcpy(targetState.bankAL, doc.state.bankAL, sizeof(targetState.bankAL));
    std::memcpy(targetState.bankAR, doc.state.bankAR, sizeof(targetState.bankAR));
    std::memcpy(targetState.bankBL, doc.state.bankBL, sizeof(targetState.bankBL));
    std::memcpy(targetState.bankBR, doc.state.bankBR, sizeof(targetState.bankBR));
    for (int32_t s = 0; s < kMorseMaxSteps; ++s) {
      sanitizeStep(targetState.bankAL[s]);
      sanitizeStep(targetState.bankAR[s]);
      sanitizeStep(targetState.bankBL[s]);
      sanitizeStep(targetState.bankBR[s]);
    }
    setActiveUserPresetNameSafe(targetState, doc.meta.name.c_str());
  }

private:
  std::string makeDefaultPresetName() const {
    for (int32_t n = 1; n <= 99; ++n) {
      const std::string cand = "USER PATTERN " + std::to_string(n);
      const std::string slug = sanitizePresetFileSlug(cand);
      if (findIndexById(slug) < 0) return cand;
    }
    return "USER PATTERN";
  }

  std::string makeUniqueSlug(const std::string& name) const {
    const std::string base = sanitizePresetFileSlug(name);
    if (findIndexById(base) < 0 && !std::filesystem::exists(directory_ / (base + ".morsepreset"))) {
      return base;
    }
    for (int32_t n = 2; n <= 99; ++n) {
      const std::string cand = base + "-" + std::to_string(n);
      if (findIndexById(cand) < 0 && !std::filesystem::exists(directory_ / (cand + ".morsepreset"))) {
        return cand;
      }
    }
    return base + "-copy";
  }

  int32_t findIndexById(const std::string& id) const noexcept {
    for (size_t i = 0; i < entries_.size(); ++i) {
      if (entries_[i].meta.id == id) return static_cast<int32_t>(i);
    }
    return -1;
  }

  static std::string nowIsoUtc() {
    std::time_t t = std::time(nullptr);
    std::tm tmBuf{};
#if defined(_WIN32)
    gmtime_s(&tmBuf, &t);
#else
    gmtime_r(&t, &tmBuf);
#endif
    char buf[64];
    std::snprintf(
        buf, sizeof(buf), "%04d-%02d-%02dT%02d:%02d:%02dZ",
        tmBuf.tm_year + 1900, tmBuf.tm_mon + 1, tmBuf.tm_mday,
        tmBuf.tm_hour, tmBuf.tm_min, tmBuf.tm_sec);
    return std::string(buf);
  }

  std::filesystem::path directory_;
  std::vector<MorseUserPresetDocument> entries_{};
};

} // namespace morse_plugin

#endif /* MORSE_USER_PRESET_STORE_H */
