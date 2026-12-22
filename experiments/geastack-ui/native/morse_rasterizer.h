#pragma once

#include "morse_ui_bridge.h"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace morse_exp_ui {

struct Framebuffer {
  int width = 0;
  int height = 0;
  std::vector<uint8_t> rgba{}; // width * height * 4 bytes (R, G, B, A)

  void resize(int w, int h) {
    width = w;
    height = h;
    rgba.assign(static_cast<size_t>(w) * static_cast<size_t>(h) * 4u, 0u);
  }
};

// Zero-allocation per-frame anti-aliased RGBA8888 software rasterizer.
// Precondition: fb.rgba must already be sized to fb.width * fb.height * 4.
void rasterizeCommands(const CommandSnapshot& cmds, Framebuffer& fb, double scale) noexcept;

// Self-contained zero-dependency PNG encoder (writes valid RGBA8 PNG directly to disk).
bool writeRgbaPng(const char* filePath, const Framebuffer& fb);

} // namespace morse_exp_ui
