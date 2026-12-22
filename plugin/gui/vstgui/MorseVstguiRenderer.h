#ifndef MORSE_VSTGUI_RENDERER_H
#define MORSE_VSTGUI_RENDERER_H

#include "morse_ui_bridge.h"

#include "vstgui/lib/cdrawcontext.h"
#include "vstgui/lib/cfont.h"
#include "vstgui/lib/crect.h"

#include <unordered_map>

namespace morse_vst3 {

/**
 * Pure vector VSTGUI CDrawContext renderer for GeaPanel RenderCommandBuffer.
 *
 * Translates all 11 vector opcodes directly to native VSTGUI vector primitives
 * (fillRect, drawRect, createRoundRectGraphicsPath, drawEllipse, drawArc,
 * drawLine, drawString) with:
 *  - ZERO full-frame software bitmap blitting
 *  - Cached CFontDesc instances per (scaledSize, bold)
 *  - Coarse bounding-box culling against VSTGUI's `updateRect` so partial
 *    invalidations skip untouched panels cleanly.
 */
class MorseVstguiRenderer {
public:
  MorseVstguiRenderer() = default;
  ~MorseVstguiRenderer();

  MorseVstguiRenderer(const MorseVstguiRenderer&) = delete;
  MorseVstguiRenderer& operator=(const MorseVstguiRenderer&) = delete;

  void render(
      VSTGUI::CDrawContext* ctx,
      const morse_exp_ui::CommandSnapshot& snap,
      const VSTGUI::CRect& viewRect,
      const VSTGUI::CRect& updateRect);

  uint64_t lastDrawnCommands() const noexcept { return lastDrawnCommands_; }
  uint64_t lastCulledCommands() const noexcept { return lastCulledCommands_; }

private:
  VSTGUI::CFontRef getCachedFont(double scaledPx, bool bold);
  static VSTGUI::CColor unpackColor(uint32_t rgba) noexcept;

  std::unordered_map<uint32_t, VSTGUI::CFontDesc*> fontCache_{};
  uint64_t lastDrawnCommands_ = 0;
  uint64_t lastCulledCommands_ = 0;
};

} // namespace morse_vst3

#endif /* MORSE_VSTGUI_RENDERER_H */
