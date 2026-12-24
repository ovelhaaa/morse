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

static void saveDefaultSnapshotJson(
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
  out << "],\n";
  out << "  \"firstCommands\": [\n";
  const int32_t sampleCount = snap.count < 24 ? snap.count : 24;
  for (int32_t i = 0; i < sampleCount; ++i) {
    const auto& c = snap.commands[i];
    out << "    {\"opcode\": " << c.opcode
        << ", \"x\": " << std::setprecision(2) << c.x
        << ", \"y\": " << c.y
        << ", \"w\": " << c.w
        << ", \"h\": " << c.h
        << ", \"color\": " << c.color << "}";
    if (i + 1 < sampleCount) out << ",";
    out << "\n";
  }
  out << "  ]\n";
  out << "}\n";
  out.close();
}

static void assertNative(bool cond, const char* msg) {
  if (!cond) {
    std::fprintf(stderr, "[M3.1 NATIVE ASSERT FAIL] %s\n", msg);
    std::exit(1);
  }
}

static void runM31NativeSafetyChecks() {
  std::printf("[M3.1] Running native GeaStack C++20 pointer/safety/keyboard assertions...\n");

  MorseMiniUiInstance ui;
  UiEvent evs[64]{};

  // 1. P0 PointerLeave during Output Gain drag -> ZERO jump & ZERO sentinel teleport
  ui.setKnob(6, 24.0 / 36.0); // 0.0 dB
  ui.drainEvents(evs, 64);

  const double ox = ui.layoutKnobCx(6);
  const double oy = ui.layoutKnobCy(6);
  ui.pointerDown(ox, oy, 0);
  ui.pointerMove(ox, oy - 16.0, 0);
  const double valBeforeLeave = ui.getKnob(6);
  assertNative(ui.getActiveDragKnob() == 6, "Output drag should be active (knob 6)");

  ui.pointerLeave();
  assertNative(std::fabs(ui.getKnob(6) - valBeforeLeave) < 1e-9, "Output knob jumped on pointerLeave!");

  // Legacy sentinel (-1000, -1000) must also be strictly rejected
  ui.pointerMove(-1000.0, -1000.0, 0);
  assertNative(std::fabs(ui.getKnob(6) - valBeforeLeave) < 1e-9, "Output knob jumped on sentinel (-1000, -1000)!");

  // Re-entry at distant Y recalibrates with 0.0 delta
  ui.pointerEnter(ox, 580.0);
  assertNative(std::fabs(ui.getKnob(6) - valBeforeLeave) < 1e-9, "Output knob jumped on distant pointerEnter!");

  // CaptureLost + redundant pointerUp must emit strictly ONE EndParamEdit
  ui.captureLost();
  ui.pointerUp();
  const int32_t nEv = ui.drainEvents(evs, 64);
  int begins = 0;
  int ends = 0;
  for (int32_t i = 0; i < nEv; ++i) {
    if (evs[i].type == kUiEventBeginParamEdit) ++begins;
    if (evs[i].type == kUiEventEndParamEdit) ++ends;
  }
  assertNative(begins == 1 && ends == 1, "Expected strictly 1 BeginParamEdit and 1 EndParamEdit on captureLost+up");
  assertNative(ui.getActiveDragKnob() == -1, "activeDragKnob should be -1 after captureLost");

  // 2. DAW shortcut safety: keyDown returns false when no overlay is open
  assertNative(!ui.keyDown(0, 32), "Spacebar must NOT be consumed when no overlay is open");
  assertNative(!ui.keyDown(13, 0), "Enter must NOT be consumed when no overlay is open");
  assertNative(ui.drainEvents(evs, 64) == 0, "Idle keyDown emitted spurious events");

  // 3. Direct Numeric Edit via Right-Click Output + keyboard typing "-2.5" + Enter
  ui.pointerDown(ox, oy, 8); // POINTER_MOD_RIGHT_OR_CTRL
  ui.pointerUp();
  assertNative(ui.getOverlay() == 7, "Expected OVERLAY_NUMERIC_EDIT (7)");
  // Backspace 4 chars ("0.0")
  for (int i = 0; i < 6; ++i) ui.keyDown(8, 0);
  assertNative(ui.keyDown(0, '-'), "Expected '-' consumed in numeric edit");
  assertNative(ui.keyDown(0, '2'), "Expected '2' consumed in numeric edit");
  assertNative(ui.keyDown(0, '.'), "Expected '.' consumed in numeric edit");
  assertNative(ui.keyDown(0, '5'), "Expected '5' consumed in numeric edit");
  assertNative(ui.keyDown(13, 0), "Expected Enter consumed in numeric edit");
  assertNative(ui.getOverlay() == 0, "Numeric edit should close on Enter");
  const double expectedNorm = (-2.5 + 24.0) / 36.0;
  assertNative(std::fabs(ui.getKnob(6) - expectedNorm) < 1e-4, "Numeric edit failed to set Output to -2.5 dB");

  // 4. Follow Playback tracks playingBank with 0 outgoing host events
  ui.drainEvents(evs, 64);
  ui.pointerDown(520.0, 394.0, 0); // FOLLOW button
  ui.pointerUp();
  assertNative(ui.getFollowPlayback() == 1, "FOLLOW toggle should be active");
  ui.updateTelemetry(4, 0.25, 0.25, 1, -1, false, true, 120.0, 0.5, 0.5);
  assertNative(ui.getBank() == 1, "FOLLOW should track playingBank=1 locally");
  assertNative(ui.drainEvents(evs, 64) == 0, "FOLLOW emitted unexpected host events");

  std::printf("[M3.1] All native C++20 pointer/safety/keyboard assertions PASSED.\n");
}

} // namespace

int main() {
  namespace fs = std::filesystem;
  const std::string outDir = "experiments/geastack-ui/artifacts/m31_captures";
  fs::create_directories(outDir);

  runM31NativeSafetyChecks();

  auto snap = std::make_unique<CommandSnapshot>();
  Framebuffer fb;

  std::printf("[M3.1] Generating 10 real C++20 offscreen rasterized captures...\n");

  // 0. Capture pure untouched default snapshot for Web-vs-Native equivalence (U24 & M3.1)
  {
    MorseMiniUiInstance uiEquiv;
    uiEquiv.renderFrame(*snap);
    saveDefaultSnapshotJson(
        uiEquiv, *snap, "experiments/geastack-ui/artifacts/m3_native_snapshot.json");
    saveDefaultSnapshotJson(
        uiEquiv, *snap, "experiments/geastack-ui/artifacts/m31_native_snapshot.json");
    std::printf(
        "  [JSON] m31_native_snapshot.json             cmds=%4d | text=%5d | poly=%4d | overflow=%d\n",
        snap->count,
        snap->textArenaUsed,
        snap->polyUsed,
        snap->overflowCount);
  }

  // 01: Default (Preset 03. MORSE CODE, Output 0.0 dB detent visible, live meters)
  {
    MorseMiniUiInstance ui;
    ui.updateTelemetry(4, 0.35, 0.27, 0, -1, false, true, 122.0, 0.78, 0.76);
    renderAndSave(ui, *snap, fb, 1.0, outDir + "/01_Morse_M31_Default.png", "01_Morse_M31_Default.png");
  }

  // 02: Editing Bank B while Playing Bank A + Pending Bank B badge + Chain ABBA
  {
    MorseMiniUiInstance ui;
    ui.setHostParameter(115, 1.0); // Editing Bank B
    ui.setHostParameter(116, 1.0); // Chain ABBA
    ui.setHostParameter(117, 1.0); // Quantize ON
    ui.updateTelemetry(6, 0.45, 0.40, 0, 1, false, true, 124.0, 0.86, 0.82);
    renderAndSave(ui, *snap, fb, 1.0, outDir + "/02_Morse_M31_BankB_PlayA.png", "02_Morse_M31_BankB_PlayA.png");
  }

  // 03: Dedicated top playhead beacon visibly lit on a MUTED step (step 6 / idx 5)
  {
    MorseMiniUiInstance ui;
    ui.syncStep(0, 0, 5, 0, 0, 1, 0.0, -1.0);
    ui.syncStep(0, 0, 6, 0, 0, 1, 0.0, -1.0);
    ui.updateTelemetry(5, 0.30, 5.3 / 16.0, 0, -1, false, true, 120.0, 0.05, 0.05);
    renderAndSave(ui, *snap, fb, 1.0, outDir + "/03_Morse_M31_MutedPlayhead.png", "03_Morse_M31_MutedPlayhead.png");
  }

  // 04: Expressive Articulations (Connected Ties, Staccato, Accent, Ratchets x2/x3/x4)
  {
    MorseMiniUiInstance ui;
    ui.syncStep(0, 0, 0, 1, 1, 1, 1.00, -1.0);
    ui.syncStep(0, 0, 1, 1, 0, 1, 0.82, -1.0);
    ui.syncStep(0, 0, 2, 1, 0, 2, 0.78, -1.0);
    ui.syncStep(0, 0, 3, 1, 0, 1, 0.70, 0.20);
    ui.syncStep(0, 0, 4, 1, 1, 1, 1.00, -1.0);
    ui.syncStep(0, 0, 5, 1, 1, 1, 0.85, -1.0);
    ui.syncStep(0, 0, 6, 1, 0, 1, 0.80, -1.0);
    ui.syncStep(0, 0, 7, 1, 0, 3, 0.90, -1.0);
    ui.syncStep(0, 0, 8, 1, 0, 1, 0.72, 0.20);
    ui.syncStep(0, 0, 9, 0, 0, 1, 0.00, -1.0);
    ui.syncStep(0, 0, 10, 1, 0, 4, 0.95, -1.0);
    ui.syncStep(0, 0, 11, 1, 1, 1, 0.80, -1.0);
    ui.syncStep(0, 0, 12, 1, 0, 1, 0.78, -1.0);
    ui.syncStep(0, 0, 13, 1, 0, 1, 0.65, 0.20);
    ui.syncStep(0, 0, 14, 0, 0, 1, 0.00, -1.0);
    ui.syncStep(0, 0, 15, 1, 1, 1, 1.00, -1.0);
    ui.setHostParameter(105, 0.78);
    ui.updateTelemetry(7, 0.40, 0.46, 0, -1, false, true, 128.0, 0.91, 0.89);
    renderAndSave(ui, *snap, fb, 1.0, outDir + "/04_Morse_M31_Articulations.png", "04_Morse_M31_Articulations.png");
  }

  // 05: Multi-Step Selection range (Steps 5..10) + Selection Actions Popover
  {
    MorseMiniUiInstance ui;
    ui.pointerDown(610.0, 394.0, 0); // SELECT mode ON
    ui.pointerUp();
    ui.pointerDown(ui.layoutStepX(4) + 24.0, 470.0, 0);
    ui.pointerMove(ui.layoutStepX(9) + 24.0, 470.0, 0);
    ui.pointerUp();
    ui.pointerDown(700.0, 394.0, 0); // SEL 6 ACTIONS button
    ui.pointerUp();
    ui.updateTelemetry(2, 0.25, 0.14, 0, -1, false, true, 120.0, 0.72, 0.72);
    renderAndSave(ui, *snap, fb, 1.0, outDir + "/05_Morse_M31_MultiSelect.png", "05_Morse_M31_MultiSelect.png");
  }

  // 06: Configurable Euclidean Popover open with live preview
  {
    MorseMiniUiInstance ui;
    ui.pointerDown(818.0, 394.0, 0); // EUCLID button
    ui.pointerUp();
    ui.updateTelemetry(3, 0.50, 0.22, 0, -1, false, true, 122.0, 0.80, 0.80);
    renderAndSave(ui, *snap, fb, 1.0, outDir + "/06_Morse_M31_Euclidean.png", "06_Morse_M31_Euclidean.png");
  }

  // 07: Controlled Musical Mutate Popover open with live preview
  {
    MorseMiniUiInstance ui;
    ui.pointerDown(905.0, 394.0, 0); // MUTATE button
    ui.pointerUp();
    ui.updateTelemetry(8, 0.40, 0.52, 0, -1, false, true, 122.0, 0.76, 0.74);
    renderAndSave(ui, *snap, fb, 1.0, outDir + "/07_Morse_M31_Mutate.png", "07_Morse_M31_Mutate.png");
  }

  // 08: Direct Numeric Edit Popover open on Output Gain
  {
    MorseMiniUiInstance ui;
    const double ox = ui.layoutKnobCx(6);
    const double oy = ui.layoutKnobCy(6);
    ui.pointerDown(ox, oy, 8); // Right-click Output knob -> Numeric Edit
    ui.pointerUp();
    ui.updateTelemetry(1, 0.35, 0.08, 0, -1, false, true, 122.0, 0.65, 0.65);
    renderAndSave(ui, *snap, fb, 1.0, outDir + "/08_Morse_M31_NumericEdit.png", "08_Morse_M31_NumericEdit.png");
  }

  // 09: Independent L/R Stereo + Narrow Gate (8%) + 32-step 4x Ratchets (512-pt peak-preserving envelope!)
  {
    MorseMiniUiInstance ui;
    ui.setHostParameter(104, 1.0); // 32 steps
    ui.setHostParameter(105, 0.07); // Narrow ~8% gate
    ui.setHostParameter(113, 1.0); // Independent L/R
    for (int i = 0; i < 32; ++i) {
      ui.syncStep(0, 0, i, (i % 4 == 0 || i == 14) ? 1 : 0, 0, (i % 8 == 0) ? 4 : 1, 0.95, -1.0);
      ui.syncStep(0, 1, i, (i % 4 == 2 || i == 10) ? 1 : 0, 0, (i % 8 == 2) ? 3 : 1, 0.88, -1.0);
    }
    ui.updateTelemetry(8, 0.25, 8.25 / 32.0, 0, -1, false, true, 126.0, 0.92, 0.38);
    renderAndSave(ui, *snap, fb, 1.0, outDir + "/09_Morse_M31_NarrowGate_Stereo.png", "09_Morse_M31_NarrowGate_Stereo.png");
  }

  // 10: 200% HiDPI (2160x1240) crisp full render with Page 17-32 + Host Sync
  {
    MorseMiniUiInstance ui;
    ui.setHostParameter(101, 1.0); // Sync ON
    ui.setHostParameter(104, 1.0); // 32 steps
    ui.pointerDown(383.0, 394.0, 0); // Page 17-32
    ui.pointerUp();
    ui.updateTelemetry(20, 0.45, 0.64, 0, -1, true, true, 132.0, 0.74, 0.71);
    renderAndSave(ui, *snap, fb, 2.0, outDir + "/10_Morse_M31_200dpi.png", "10_Morse_M31_200dpi.png");
  }

  std::printf("[M3.1] All 10 captures & native snapshot generated successfully.\n");
  return 0;
}
