# MORSE M3.2.1 — Native User Presets & Atomic Disk Persistence

**Version**: `0.3.2.1 experimental`  
**Core Module**: [`plugin/common/MorseUserPresetStore.h`](../plugin/common/MorseUserPresetStore.h)  
**Max UI Slots**: `32` (`kMaxUserPresetSlots = 32`)

---

## 1. Architecture Overview

In M3.2, native UI User Preset actions existed only in UI memory inside `MorseMidiModel.ts` and did not persist to disk inside the VST3 plugin. M3.2.1 implements a real, non-RT, atomic disk-backed preset store wired end-to-end across Controller, Processor, Dispatcher, and GeaStack UI:

```text
[GeaStack UI: OVERLAY_USER_PRESETS]
        |  kUiEventUserPresetAction (actionType, slotIdx)
        |  Numeric-only char-code FFI for preset name readback
        v
[MorseUiEventDispatcherCore]
        |  handleUserPresetAction(actionType, slotIdx, uiName)
        v
[MorseController::handleUserPresetAction()]  (Controller / UI thread ONLY)
        |-- Disk CRUD: MorseUserPresetStore (atomic .tmp -> rename)
        |-- Load: merges MorseUserPresetDocument with current state via
        |         applyUserPresetRespectingLocks() -> sends kMsgIdLoadUserPreset
        v
[MorseProcessor::notify(kMsgIdLoadUserPreset)]  (Non-RT message thread)
        |  engine_.loadUserPresetState(state, name, false)
        |  wait-free TripleBuffer publish -> Audio Thread (0 allocs, 0 locks)
        v
[MorseUiEventDispatcherCore::syncUserPresetsToUi()]
        |  Numeric-only FFI: clear -> beginName/pushChar/commitSlot
        v
[GeaStack UI updated immediately]
```

---

## 2. Default Storage Paths

`MorseUserPresetStore::defaultDirectory()` resolves platform-standard user data locations:

- **Windows**: `%APPDATA%\MORSE\Presets\` (fallback: `%USERPROFILE%\AppData\Roaming\MORSE\Presets\`)
- **Linux**: `$XDG_DATA_HOME/MORSE/Presets/` (fallback: `$HOME/.local/share/MORSE/Presets/`)
- **macOS**: `$HOME/Library/Application Support/MORSE/Presets/`

Files are stored individually as UTF-8 JSON documents with the `.morsepreset` extension (`schema: "morse.preset"`, `schemaVersion: 1`, `pluginVersion: "0.3.2.1"`).

---

## 3. Atomic Persistence & Fault Tolerance

- **Atomic Write**: Every Save, Duplicate, Rename, Favorite Toggle, or Overwrite serializes into `<target>.morsepreset.tmp`, flushes & closes the stream, and atomically replaces `<target>.morsepreset` via `std::filesystem::rename()` (with safe cross-platform replacement on Windows). A crash or power loss mid-write never corrupts an existing preset file.
- **Resilient Scan (`refreshFromDisk()`)**:
  - Scans `directory_` for `.morsepreset` files.
  - Corrupt, truncated, or malformed JSON files are **silently skipped** without crashing or discarding valid presets (`E08` verified).
  - Deterministic sorting: **Favorites first** (`meta.favorite == true`), then alphabetical by name (case-insensitive).
- **Strict Real-Time Isolation**: `MorseUserPresetStore` is owned exclusively by `MorseController` (never instantiated or accessed inside `MorseProcessor::process()`).

---

## 4. Performance Lock & MIDI Profile Preservation on Load

When a User Preset is loaded (`kActionLoad`):

1. `MorseUserPresetStore::applyUserPresetRespectingLocks(doc, mergedState)` copies the saved parameters and 4 pattern banks (`bankAL`, `bankAR`, `bankBL`, `bankBR`) into `mergedState` **while skipping any parameter whose bit is set in `mergedState.performanceLockMask`** (`BPM`, `Division`, `Depth`, `Mix`, `Output`, `Sync`, `Bypass`).
2. `mergedState.midiProfile` is **always preserved** when loading a musical User Preset — loading a rhythm never wipes your pedalboard/expression MIDI mappings (`E02` verified).
3. `mergedState.activeUserPresetName` is updated and survives DAW project binary state save/reload (`MRSE` v2, `F05` verified).

---

## 5. Numeric-Only GeaStack FFI Protocol

Because GeaStack (`@geastack/compiler@1.0.101`) exports strictly numeric FFI signatures (`double` / `int32_t`) without `const char*` marshaling, M3.2.1 implements an allocation-safe numeric char-code bridge:

- **Host -> UI**: `morse_ui_clear_user_presets`, `morse_ui_begin_user_preset_name`, `morse_ui_push_user_preset_name_char(code)`, `morse_ui_commit_user_preset_slot(idx, fav, steps, bpm, div, baseFactory)`.
- **UI -> Host**: `morse_ui_get_user_preset_count`, `morse_ui_get_user_preset_name_len(idx)`, `morse_ui_get_user_preset_name_char(idx, pos)`.

---

## 6. Supported Actions (`MorseUserPresetStore::Action`)

| Action ID | Name | Behavior |
|---|---|---|
| `1` | `kActionSaveCurrent` | Saves current engine state to a new atomic `.morsepreset` file |
| `2` | `kActionLoad` | Loads slot into engine respecting Performance Lock & preserving MIDI profile |
| `3` | `kActionDuplicate` | Clones source slot into a new `<Name> COPY` file on disk |
| `4` | `kActionDelete` | Removes slot file from disk and refreshes list |
| `5` | `kActionToggleFavorite` | Toggles `favorite` flag, persists atomically, re-sorts list |
| `6` | `kActionRename` | Updates `meta.name`, persists atomically, refreshes list |
| `7` | `kActionOverwrite` | Overwrites existing slot's musical state while preserving `id`/`name`/`favorite` |

---

## 7. Verification (`M321StabilizationTests` Group E)

All 8 native end-to-end User Preset tests (`E01–E08`) passed locally under both standard builds and **ASan + UBSan (`detect_leaks=1`)**:
- `E01`: UI Save Current -> atomic `.morsepreset` on disk + UI sync (**PASS**)
- `E02`: Load respects Performance Lock (`BPM` locked, `Depth` restored) and preserves custom MIDI profile (**PASS**)
- `E03`: Duplicate clones source slot cleanly (**PASS**)
- `E04`: Rename persists to disk and syncs back to compiled UI (**PASS**)
- `E05`: Favorite toggle persists and re-sorts cleanly (**PASS**)
- `E06`: Delete removes file from disk and updates UI count (**PASS**)
- `E07`: Fresh `MorseUserPresetStore` reloads persisted files from disk (**PASS**)
- `E08`: Corrupt `.morsepreset` file on disk is gracefully skipped while valid presets remain intact (**PASS**)
