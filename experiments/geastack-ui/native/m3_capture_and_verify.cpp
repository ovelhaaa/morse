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
      "  [PNG] %-38s %dx%d | cmds=%4d | text=%5d | poly=%4d | overflow=%d\n",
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
  for (int i = 0; i < 256; ++i) {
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

} // namespace

int main() {
  namespace fs = std::filesystem;
  const std::string outDir = "experiments/geastack-ui/artifacts/m3_captures";
  fs::create_directories(outDir);

  auto snap = std::make_unique<CommandSnapshot>();
  Framebuffer fb;

  std::printf("[M3.0] Generating 10 real C++20 offscreen rasterized captures...\n");

  // 0. Capture pure untouched default snapshot for Web-vs-Native equivalence (U24)
  {
    MorseMiniUiInstance uiEquiv;
    uiEquiv.renderFrame(*snap);
    saveDefaultSnapshotJson(
        uiEquiv, *snap, "experiments/geastack-ui/artifacts/m3_native_snapshot.json");
    std::printf(
        "  [JSON] m3_native_snapshot.json             cmds=%4d | text=%5d | poly=%4d | overflow=%d\n",
        snap->count,
        snap->textArenaUsed,
        snap->polyUsed,
        snap->overflowCount);
  }

  // 01: Default (Preset 03. MORSE CODE, active transport & live meters)
  {
    MorseMiniUiInstance ui;
    ui.updateTelemetry(4, 0.35, 0.27, 0, -1, false, true, 120.0, 0.78, 0.76);
    renderAndSave(ui, *snap, fb, 1.0, outDir + "/01_Morse_M3_Default.png", "01_Morse_M3_Default.png");
  }

  // 02: Bank B + Chain ABBA + Quantize + live playhead & L/R meters
  {
    MorseMiniUiInstance ui;
    ui.setHostParameter(115, 1.0);          // kParamPattern = Bank B
    ui.setHostParameter(116, 1.0);          // kParamChain = ABBA (index 5/5)
    ui.setHostParameter(117, 1.0);          // kParamQuantize = ON
    ui.setHostParameter(103, 7.0 / 13.0);   // kParamDivision = 1/8T
    ui.setHostParameter(108, 0.85);         // kParamDepth = 85%
    ui.updateTelemetry(9, 0.55, 0.59, 1, 0, false, true, 124.0, 0.88, 0.82);
    renderAndSave(ui, *snap, fb, 1.0, outDir + "/02_Morse_M3_BankB_Chain.png", "02_Morse_M3_BankB_Chain.png");
  }

  // 03: Active Ties, Staccato notches, Ratchet x2/x3/x4, Accent
  {
    MorseMiniUiInstance ui;
    // Configure expressive rhythmic pattern on Bank A Ch L (gateOverride < 0 = global gate)
    ui.syncStep(0, 0, 0, 1, 1, 1, 1.00, -1.0); // Tie 0->1, Accent
    ui.syncStep(0, 0, 1, 1, 0, 1, 0.82, -1.0);
    ui.syncStep(0, 0, 2, 1, 0, 2, 0.78, -1.0); // Ratchet x2
    ui.syncStep(0, 0, 3, 1, 0, 1, 0.70, 0.20); // Staccato
    ui.syncStep(0, 0, 4, 1, 1, 1, 1.00, -1.0); // Tie 4->5->6
    ui.syncStep(0, 0, 5, 1, 1, 1, 0.85, -1.0);
    ui.syncStep(0, 0, 6, 1, 0, 1, 0.80, -1.0);
    ui.syncStep(0, 0, 7, 1, 0, 3, 0.90, -1.0); // Ratchet x3
    ui.syncStep(0, 0, 8, 1, 0, 1, 0.72, 0.20); // Staccato
    ui.syncStep(0, 0, 9, 0, 0, 1, 0.00, -1.0); // Off
    ui.syncStep(0, 0, 10, 1, 0, 4, 0.95, -1.0); // Ratchet x4
    ui.syncStep(0, 0, 11, 1, 1, 1, 0.80, -1.0); // Tie 11->12
    ui.syncStep(0, 0, 12, 1, 0, 1, 0.78, -1.0);
    ui.syncStep(0, 0, 13, 1, 0, 1, 0.65, 0.20); // Staccato
    ui.syncStep(0, 0, 14, 0, 0, 1, 0.00, -1.0);
    ui.syncStep(0, 0, 15, 1, 1, 1, 1.00, -1.0); // Wrap Tie 15->0
    ui.setHostParameter(105, 0.78);             // kParamGate = 78%
    ui.setHostParameter(109, 1.0 / 3.0);        // kParamShape = Smooth
    ui.updateTelemetry(7, 0.40, 0.46, 0, -1, false, true, 128.0, 0.91, 0.89);
    renderAndSave(
        ui,
        *snap,
        fb,
        1.0,
        outDir + "/03_Morse_M3_Ties_Staccato_Ratchet.png",
        "03_Morse_M3_Ties_Staccato_Ratchet.png");
  }

  // 04: Right-click Step Editor Popover open on step 5 (index 5 = step 6)
  {
    MorseMiniUiInstance ui;
    ui.syncStep(0, 0, 5, 1, 1, 3, 0.88, 0.45);
    const double sx = ui.layoutStepX(5) + 27.0;
    ui.pointerDown(sx, 470.0, 8); // POINTER_MOD_RIGHT_OR_CTRL = 8 opens Step Editor popover
    ui.pointerUp();
    ui.updateTelemetry(2, 0.25, 0.14, 0, -1, false, true, 120.0, 0.70, 0.70);
    renderAndSave(
        ui,
        *snap,
        fb,
        1.0,
        outDir + "/04_Morse_M3_StepEditor_Popover.png",
        "04_Morse_M3_StepEditor_Popover.png");
  }

  // 05: Pattern Tools Popover open
  {
    MorseMiniUiInstance ui;
    ui.pointerDown(1003.0, 394.0, 0); // Tools button
    ui.pointerUp();
    ui.updateTelemetry(1, 0.50, 0.09, 0, -1, false, true, 120.0, 0.65, 0.65);
    renderAndSave(
        ui,
        *snap,
        fb,
        1.0,
        outDir + "/05_Morse_M3_PatternTools.png",
        "05_Morse_M3_PatternTools.png");
  }

  // 06: Preset Menu open + Modified `*` indicator + Revert button visible
  {
    MorseMiniUiInstance ui;
    // Drag Depth knob DOWN (from 100% to ~75%) to mark preset modified (`*`)
    const double kx = ui.layoutKnobCx(0);
    const double ky = ui.layoutKnobCy(0);
    ui.pointerDown(kx, ky, 0);
    ui.pointerMove(kx, ky + 48.0, 0);
    ui.pointerUp();
    // Open Preset Dropdown
    ui.pointerDown(436.0, 32.0, 0);
    ui.pointerUp();
    renderAndSave(
        ui,
        *snap,
        fb,
        1.0,
        outDir + "/06_Morse_M3_PresetMenu_Modified.png",
        "06_Morse_M3_PresetMenu_Modified.png");
  }

  // 07: Stereo Independent mode with dual L/R envelope curves + Ch R editing
  {
    MorseMiniUiInstance ui;
    ui.setHostParameter(113, 1.0); // kParamStereoMode = Independent (index 3/3)
    // Distinct R channel pattern so L and R curves visibly separate
    for (int i = 0; i < 16; ++i) {
      ui.syncStep(
          0,
          1,
          i,
          (i % 3 == 0 || i % 5 == 0) ? 1 : 0,
          (i == 0 || i == 6) ? 1 : 0,
          (i == 9) ? 2 : 1,
          (i % 2 == 0) ? 0.95 : 0.72,
          -1.0);
    }
    // Switch active editing channel to R
    ui.pointerDown(475.0, 394.0, 0);
    ui.pointerUp();
    ui.updateTelemetry(6, 0.30, 0.39, 0, -1, false, true, 118.0, 0.84, 0.42);
    renderAndSave(
        ui,
        *snap,
        fb,
        1.0,
        outDir + "/07_Morse_M3_Stereo_Independent.png",
        "07_Morse_M3_Stereo_Independent.png");
  }

  // 08: Bypassed + Host Sync DAW LOCK 128 BPM
  {
    MorseMiniUiInstance ui;
    ui.setHostParameter(101, 1.0); // kParamSync = Host Sync ON
    ui.setHostParameter(100, 1.0); // kParamBypass = BYPASS ON
    ui.updateTelemetry(12, 0.15, 0.76, 0, -1, true, true, 128.0, 0.18, 0.18);
    renderAndSave(
        ui,
        *snap,
        fb,
        1.0,
        outDir + "/08_Morse_M3_Bypassed_HostSync.png",
        "08_Morse_M3_Bypassed_HostSync.png");
  }

  // 09: 150% HiDPI (1620x930) with Stereo Offset +4
  {
    MorseMiniUiInstance ui;
    ui.setHostParameter(113, 1.0 / 3.0);  // kParamStereoMode = Offset (index 1)
    ui.setHostParameter(114, 4.0 / 31.0); // kParamStereoOffset = +4 steps
    ui.updateTelemetry(8, 0.65, 0.54, 0, -1, false, true, 120.0, 0.86, 0.52);
    renderAndSave(ui, *snap, fb, 1.5, outDir + "/09_Morse_M3_150dpi.png", "09_Morse_M3_150dpi.png");
  }

  // 10: 200% HiDPI (2160x1240) with 32 steps on Page 17-32
  {
    MorseMiniUiInstance ui;
    ui.setHostParameter(104, 1.0); // kParamSteps = 32 steps
    ui.pointerDown(383.0, 394.0, 0); // Page 17-32
    ui.pointerUp();
    ui.updateTelemetry(20, 0.45, 0.64, 0, -1, true, true, 132.0, 0.74, 0.71);
    renderAndSave(ui, *snap, fb, 2.0, outDir + "/10_Morse_M3_200dpi.png", "10_Morse_M3_200dpi.png");
  }

  std::printf("[M3.0] All 10 captures & native snapshot generated successfully.\n");
  return 0;
}
