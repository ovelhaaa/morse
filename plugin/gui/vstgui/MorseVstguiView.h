#ifndef MORSE_VSTGUI_VIEW_H
#define MORSE_VSTGUI_VIEW_H

#include "MorseVstguiRenderer.h"
#include "morse_ui_bridge.h"

#include "vstgui/lib/cview.h"
#include "vstgui/lib/events.h"

#include <memory>

namespace morse_vst3 {

class MorseController;

/**
 * Custom VSTGUI CView hosting GeaStack MORSE UI logic + pure vector
 * MorseVstguiRenderer directly inside the host DAW's native window.
 *
 * Uses VSTGUI4 modern event API (`onMouseDownEvent`, `onMouseMoveEvent`,
 * `onMouseUpEvent`, `onMouseCancelEvent`, `onMouseWheelEvent`, `onMouseExitEvent`)
 * and forwards partial dirty rects directly to `CView::invalidRect(...)`.
 */
class MorseVstguiView : public VSTGUI::CView {
public:
  MorseVstguiView(
      const VSTGUI::CRect& size,
      MorseController* controller,
      morse_exp_ui::MorseMiniUiInstance* uiInstance);
  ~MorseVstguiView() override = default;

  void drawRect(VSTGUI::CDrawContext* ctx, const VSTGUI::CRect& updateRect) override;
  void onMouseDownEvent(VSTGUI::MouseDownEvent& event) override;
  void onMouseMoveEvent(VSTGUI::MouseMoveEvent& event) override;
  void onMouseUpEvent(VSTGUI::MouseUpEvent& event) override;
  void onMouseCancelEvent(VSTGUI::MouseCancelEvent& event) override;
  void onMouseEnterEvent(VSTGUI::MouseEnterEvent& event) override;
  void onMouseExitEvent(VSTGUI::MouseExitEvent& event) override;
  void onMouseWheelEvent(VSTGUI::MouseWheelEvent& event) override;
  void onKeyboardEvent(VSTGUI::KeyboardEvent& event) override;
  void looseFocus() override;

  // Flush dirty region from GeaStack UI state -> VSTGUI partial invalidRect()
  void invalidateFromDirtyRegion();

  // Force complete repaint (e.g. on resize or initial open)
  void invalidateFull();

private:
  void toLogicalCoords(const VSTGUI::CPoint& localPos, double& outX, double& outY) const noexcept;
  void processPostGesture();

  MorseController* controller_ = nullptr;
  morse_exp_ui::MorseMiniUiInstance* ui_ = nullptr; // Owned by MorseVstguiEditor
  MorseVstguiRenderer renderer_{};
  std::unique_ptr<morse_exp_ui::CommandSnapshot> snapshot_{};
  bool hasRenderedOnce_ = false;
};

} // namespace morse_vst3

#endif /* MORSE_VSTGUI_VIEW_H */
