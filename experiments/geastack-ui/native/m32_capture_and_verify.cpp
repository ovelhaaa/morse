#include "morse_rasterizer.h"
#include "morse_ui_bridge.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <memory>
#include <string>

namespace {

using namespace morse_exp_ui;

static void writeJsonEscaped(std::ofstream& out, const char* data, int32_t len) {
  out << '"';
  for (int32_t i = 0; i < len; ++i) {
    unsigned char c = static_cast<unsigned char>(data[i]);
    if (c == '"') {
      out << "\\\"";
    } else if (c == '\\') {
      out << "\\\\";
    } else if (c == '\n') {
      out << "\\n";
    } else if (c == '\r') {
      out << "\\r";
    } else if (c == '\t') {
      out << "\\t";
    } else if (c < 0x20 || c >= 0x7f) {
      char buf[8];
      std::snprintf(buf, sizeof(buf), "\\u%04x", static_cast<unsigned>(c));
      out << buf;
    } else {
      out << static_cast<char>(c);
    }
  }
  out << '"';
}

static void renderAndSave(
    MorseMiniUiInstance& ui,
    CommandSnapshot& snap,
    Framebuffer& fb,
    double scale,
    const std::string& path,
    const char* label) {
  const int w = static_cast<int>(std::lround(static_cast<double>(kBaseWidth) * scale));
  const int h = static_cast<int>(std::lround(static_cast<double>(kBaseHeight) * scale));
  fb.resize(w, h);
  ui.renderFrame(snap);
  rasterizeCommands(snap, fb, scale);
  if (!writeRgbaPng(path.c_str(), fb)) {
    std::fprintf(stderr, "[ERROR] Failed to write PNG: %s\n", path.c_str());
    std::exit(1);
  }
  std::printf(
      "  [PNG] %-40s %dx%d | cmds=%4d | text=%5d | poly=%4d | overflow=%d\n",
      label,
      w,
      h,
      snap.count,
      snap.textArenaUsed,
      snap.polyUsed,
      snap.overflowCount);
  if (snap.overflowCount != 0) {
    std::fprintf(stderr, "[ERROR] Non-zero overflowCount (%d) on %s!\n", snap.overflowCount, label);
    std::exit(1);
  }
}

static void saveSnapshotJson(
    MorseMiniUiInstance& ui,
    const CommandSnapshot& snap,
    const std::string& jsonPath) {
  int32_t opHist[16]{};
  for (int32_t i = 0; i < snap.count; ++i) {
    const int32_t op = snap.commands[i].opcode;
    if (op >= 0 && op < 16) opHist[op]++;
  }

  std::ofstream out(jsonPath);
  out << "{\n";
  out << "  \"width\": " << kBaseWidth << ",\n";
  out << "  \"height\": " << kBaseHeight << ",\n";
  out << "  \"cmdCount\": " << snap.count << ",\n";
  out << "  \"textArenaUsed\": " << snap.textArenaUsed << ",\n";
  out << "  \"polyUsed\": " << snap.polyUsed << ",\n";
  out << "  \"overflowCount\": " << snap.overflowCount << ",\n";
  out << "  \"opcodeHistogram\": [";
  for (int i = 0; i < 16; ++i) {
    if (i > 0) out << ", ";
    out << opHist[i];
  }
  out << "],\n";
  out << "  \"textArena\": ";
  writeJsonEscaped(out, snap.textArena, snap.textArenaUsed);
  out << ",\n";
  out << "  \"envCurveL\": [";
  out << std::fixed << std::setprecision(6);
  for (int i = 0; i < 512; ++i) {
    if (i > 0) out << ", ";
    out << ui.getEnvCurveL(i);
  }
  out << "]\n";
  out << "}\n";
  out.close();
}

static void assertNative(bool cond, const char* msg) {
  if (!cond) {
    std::fprintf(stderr, "[M3.2 NATIVE UI ASSERT FAIL] %s\n", msg);
    std::exit(1);
  }
}

static void click(MorseMiniUiInstance& ui, double x, double y, int32_t mods = 0) {
  ui.pointerDown(x, y, mods);
  ui.pointerUp();
}

static void runM32NativeUiAssertions() {
  std::printf("[M3.2] Running native GeaStack C++20 UI assertions...\n");
  MorseMiniUiInstance ui;
  UiEvent evs[64]{};
  ui.drainEvents(evs, 64);

  // 1. EDIT <-> PERFORM must emit ONLY kUiEventUiFlagsChanged (ZERO param/bank/step/preset events!)
  assertNative(ui.getPerformanceMode() == 0, "Expected EDIT mode initially");
  click(ui, 193.0, 32.0); // PERF button in header (x=166..220, y=16..48)
  assertNative(ui.getPerformanceMode() == 1, "Expected PERFORM mode after clicking PERF");
  int32_t nEv = ui.drainEvents(evs, 64);
  assertNative(nEv == 1 && evs[0].type == kUiEventUiFlagsChanged,
               "EDIT->PERFORM must emit ONLY kUiEventUiFlagsChanged");

  // 2. LOCK GRID is ON by default in Performance Mode -> clicking step in stage overview does NOT edit step
  const int32_t step0Before = ui.getStepEnabled(0);
  click(ui, 48.0, 437.0); // Step 1 in PERF_STEPS strip
  assertNative(ui.getStepEnabled(0) == step0Before, "LOCK GRID failed to protect step in Performance Mode");
  assertNative(ui.drainEvents(evs, 64) == 0, "Locked step click must emit 0 events");

  // Return to EDIT mode
  click(ui, 1003.0, 36.0); // PERF_EDIT button (x=942..1064, y=12..60)
  assertNative(ui.getPerformanceMode() == 0, "Expected return to EDIT mode");
  nEv = ui.drainEvents(evs, 64);
  assertNative(nEv == 1 && evs[0].type == kUiEventUiFlagsChanged,
               "PERFORM->EDIT must emit ONLY kUiEventUiFlagsChanged");

  // 3. Performance Lock modal toggle -> emits kUiEventPerfLockChanged
  click(ui, 341.0, 598.0); // LOCK button in footer (x=312..370, y=587..609)
  assertNative(ui.getOverlay() == 11, "Expected OVERLAY_PERF_LOCK (11)");
  click(ui, 300.0, 210.0); // Lock item 0 (BPM)
  assertNative((ui.getPerfLockMask() & 1u) != 0, "Expected BPM lock bit set");
  nEv = ui.drainEvents(evs, 64);
  assertNative(nEv == 1 && evs[0].type == kUiEventPerfLockChanged, "Expected kUiEventPerfLockChanged");
  click(ui, 810.0, 146.0); // Close Performance Lock modal
  assertNative(ui.getOverlay() == 0, "Expected OVERLAY_NONE after closing Lock modal");

  // 4. MIDI Settings modal + MIDI Learn arm/cancel
  click(ui, 252.0, 32.0); // MIDI button in header (x=224..280, y=16..48)
  assertNative(ui.getOverlay() == 9, "Expected OVERLAY_MIDI_SETTINGS (9)");
  ui.drainEvents(evs, 64);

  // Arm MIDI Learn via LEARN button in slot inspector (x=496..672, y=362..394)
  click(ui, 584.0, 378.0);
  nEv = ui.drainEvents(evs, 64);
  bool sawLearnCmd = false;
  for (int32_t i = 0; i < nEv; ++i) {
    if (evs[i].type == kUiEventMidiLearnCmd) sawLearnCmd = true;
  }
  assertNative(sawLearnCmd, "Expected kUiEventMidiLearnCmd when arming MIDI Learn");

  std::printf("[M3.2] All native C++20 UI assertions PASSED.\n");
}

} // namespace

int main() {
  namespace fs = std::filesystem;
  const std::string outDir = "experiments/geastack-ui/artifacts/m32_captures";
  fs::create_directories(outDir);

  runM32NativeUiAssertions();

  auto snap = std::make_unique<CommandSnapshot>();
  Framebuffer fb;

  std::printf("[M3.2] Generating 10 real C++20 offscreen rasterized captures...\n");

  // 0. Pure untouched default snapshot for Web-vs-Native equivalence
  {
    MorseMiniUiInstance uiEquiv;
    uiEquiv.renderFrame(*snap);
    saveSnapshotJson(uiEquiv, *snap, "experiments/geastack-ui/artifacts/m32_native_snapshot.json");
    std::printf(
        "  [JSON] m32_native_snapshot.json             cmds=%4d | text=%5d | poly=%4d | overflow=%d\n",
        snap->count, snap->textArenaUsed, snap->polyUsed, snap->overflowCount);
  }

  // 01: M3.2 Edit Mode (with PERF, MIDI, LOCK, USER controls & CC/Activity badges)
  {
    MorseMiniUiInstance ui;
    ui.syncPerfLockAndFlags(0x01u | 0x20u, 0x02u); // BPM + OUTPUT locked
    ui.pushMidiMonitor(1, 1, 11, 96, 1, 108, 96.0 / 127.0, false);
    ui.updateTelemetry(4, 0.35, 0.27, 0, -1, false, true, 122.0, 0.80, 0.78);
    renderAndSave(ui, *snap, fb, 1.0, outDir + "/01_Morse_M32_Edit.png", "01_Morse_M32_Edit.png");
  }

  // 02: M3.2 Performance Mode (stage layout: 4 oversized knobs, CC badges, envelope, LOCK GRID, 4 giant footswitches)
  {
    MorseMiniUiInstance ui;
    ui.syncPerfLockAndFlags(0x01u | 0x20u, 0x01u | 0x02u); // PERFORMANCE_MODE + LOCK_GRID
    ui.pushMidiMonitor(1, 1, 11, 104, 1, 108, 104.0 / 127.0, false);
    ui.updateTelemetry(6, 0.40, 0.41, 0, 1, false, true, 124.0, 0.86, 0.82);
    renderAndSave(ui, *snap, fb, 1.0, outDir + "/02_Morse_M32_PerformanceMode.png", "02_Morse_M32_PerformanceMode.png");
  }

  // 03: M3.2 MIDI Settings (Tab 0: ASSIGN — 12 slot rows + inspector + Enable/Channel/Profile)
  {
    MorseMiniUiInstance ui;
    click(ui, 252.0, 32.0); // Open MIDI modal
    ui.updateTelemetry(2, 0.20, 0.14, 0, -1, false, true, 122.0, 0.74, 0.74);
    renderAndSave(ui, *snap, fb, 1.0, outDir + "/03_Morse_M32_MidiSettings.png", "03_Morse_M32_MidiSettings.png");
  }

  // 04: M3.2 MIDI Learn Active (Live Learn Armed on DEPTH + amber status banner)
  {
    MorseMiniUiInstance ui;
    click(ui, 252.0, 32.0); // Open MIDI modal
    ui.syncMidiLearn(1, 1, 108, 0, 1, 11, true); // ARMED for DEPTH (hostLiveSeen=true)
    ui.updateTelemetry(3, 0.45, 0.22, 0, -1, false, true, 122.0, 0.68, 0.68);
    renderAndSave(ui, *snap, fb, 1.0, outDir + "/04_Morse_M32_MidiLearn.png", "04_Morse_M32_MidiLearn.png");
  }

  // 05: M3.2 Expression Pedal Config (Tab 1: EXPR — S-Curve transfer graph, Min/Max, Invert, Pickup)
  {
    MorseMiniUiInstance ui;
    ui.syncMidiSlot(0, true, 0, 11, 1, 108, 0, 3, false, true, 0.15, 0.92); // CC 11 DEPTH S-Curve + Pickup
    click(ui, 252.0, 32.0); // Open MIDI modal
    click(ui, 90.0 + 14.0 + 1 * 146.0 + 60.0, 56.0 + 62.0); // Tab 1 (EXPRESSION)
    ui.updateTelemetry(5, 0.30, 0.33, 0, -1, false, true, 122.0, 0.82, 0.80);
    renderAndSave(ui, *snap, fb, 1.0, outDir + "/05_Morse_M32_ExpressionConfig.png", "05_Morse_M32_ExpressionConfig.png");
  }

  // 06: M3.2 Footswitch Config (Tab 2: FOOTSWITCHES — select Slot 12 CC80 TGL BYPASS in TOGGLE mode)
  {
    MorseMiniUiInstance ui;
    click(ui, 252.0, 32.0); // Open MIDI modal
    click(ui, 90.0 + 14.0 + 2 * 146.0 + 60.0, 56.0 + 62.0); // Tab 2 (FOOTSWITCHES)
    click(ui, 90.0 + 14.0 + 100.0, 56.0 + 88.0 + 24.0 + 11 * 30.0 + 13.0); // Select Slot 12 (CC80 TGL BYPASS)
    ui.updateTelemetry(7, 0.50, 0.47, 0, -1, false, true, 122.0, 0.72, 0.72);
    renderAndSave(ui, *snap, fb, 1.0, outDir + "/06_Morse_M32_FootswitchConfig.png", "06_Morse_M32_FootswitchConfig.png");
  }

  // 07: M3.2 User Presets Modal (Saved user presets, favorites, duplicate, rename, 2-step delete confirm)
  {
    MorseMiniUiInstance ui;
    click(ui, 402.0, 598.0); // Open USER PRESETS modal (x=374..430, y=587..609)
    ui.updateTelemetry(1, 0.25, 0.08, 0, -1, false, true, 122.0, 0.66, 0.66);
    renderAndSave(ui, *snap, fb, 1.0, outDir + "/07_Morse_M32_UserPresets.png", "07_Morse_M32_UserPresets.png");
  }

  // 08: M3.2 Performance Lock Modal (BPM, SYNC, OUTPUT, MIDI PROFILE locked)
  {
    MorseMiniUiInstance ui;
    ui.syncPerfLockAndFlags(0x01u | 0x02u | 0x20u | 0x80u, 0x02u);
    click(ui, 341.0, 598.0); // Open PERFORMANCE LOCK modal
    ui.updateTelemetry(9, 0.35, 0.58, 0, -1, false, true, 122.0, 0.75, 0.75);
    renderAndSave(ui, *snap, fb, 1.0, outDir + "/08_Morse_M32_PerformanceLock.png", "08_Morse_M32_PerformanceLock.png");
  }

  // 09: M3.2 Mutate Keep Tie Groups Fix (4 tied pairs 1->2, 5->6, 9->10, 13->14 + Mutate Popover open with Keep Ties & Keep Density ON)
  {
    MorseMiniUiInstance ui;
    for (int i = 0; i < 16; ++i) {
      const bool on = (i == 0 || i == 1 || i == 4 || i == 5 || i == 8 || i == 9 || i == 12 || i == 13);
      const bool tie = (i == 0 || i == 4 || i == 8 || i == 12);
      ui.syncStep(0, 0, i, on ? 1 : 0, tie ? 1 : 0, 1, on ? 0.90 : 0.0, -1.0);
    }
    click(ui, 905.0, 394.0); // Open MUTATE popover
    click(ui, 540.0, 266.0); // Toggle KEEP TIE GROUPS ON
    click(ui, 680.0, 266.0); // Toggle KEEP DENSITY ON
    ui.updateTelemetry(4, 0.25, 0.27, 0, -1, false, true, 122.0, 0.88, 0.88);
    renderAndSave(ui, *snap, fb, 1.0, outDir + "/09_Morse_M32_MutateKeepTies.png", "09_Morse_M32_MutateKeepTies.png");
  }

  // 10: M3.2 Honest MIDI Monitor (Tab 4: MONITOR — real MIDI CC, Program Change, Pickup WAIT, and honest HOST PRM with CH=-- CC=--)
  {
    MorseMiniUiInstance ui;
    ui.pushMidiMonitor(2, -1, -1, -1, 1, 111, 0.65, false);            // Honest HOST PRM (no invented CH/CC!)
    ui.pushMidiMonitor(5, 1, -1, 4, 1, 118, 4.0 / 15.0, false);        // Program Change #4
    ui.pushMidiMonitor(1, 1, 25, 64, 1, 112, 0.35, true);              // CC 25 Output (Pickup WAIT)
    ui.pushMidiMonitor(1, 1, 80, 127, 2, 1, 1.0, false);               // CC 80 Footswitch Toggle Bypass
    ui.pushMidiMonitor(1, 1, 11, 102, 1, 108, 102.0 / 127.0, false);   // CC 11 Expression Depth
    click(ui, 252.0, 32.0); // Open MIDI modal
    click(ui, 90.0 + 14.0 + 4 * 146.0 + 60.0, 56.0 + 62.0); // Tab 4 (MONITOR)
    ui.updateTelemetry(10, 0.40, 0.65, 0, -1, false, true, 122.0, 0.79, 0.77);
    renderAndSave(ui, *snap, fb, 1.0, outDir + "/10_Morse_M32_MidiMonitor.png", "10_Morse_M32_MidiMonitor.png");
  }

  std::printf("[M3.2] All 10 captures & native snapshot generated successfully.\n");
  return 0;
}
