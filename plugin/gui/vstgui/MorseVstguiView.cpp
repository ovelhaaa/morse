#include "MorseVstguiView.h"
#include "../common/MorseUiEventDispatcher.h"
#include "../../vst3/MorseController.h"

#include <algorithm>
#include <chrono>
#include <cmath>

namespace morse_vst3 {

using namespace VSTGUI;

MorseVstguiView::MorseVstguiView(
    const CRect& size,
    MorseController* controller,
    morse_exp_ui::MorseMiniUiInstance* uiInstance)
    : CView(size),
      controller_(controller),
      ui_(uiInstance),
      snapshot_(std::make_unique<morse_exp_ui::CommandSnapshot>()) {
  setWantsFocus(true);
}

void MorseVstguiView::toLogicalCoords(const CPoint& localPos, double& outX, double& outY) const noexcept {
  const CRect vs = getViewSize();
  const double w = std::max(1.0, static_cast<double>(vs.getWidth()));
  const double h = std::max(1.0, static_cast<double>(vs.getHeight()));
  outX = ((localPos.x - vs.left) / w) * static_cast<double>(morse_exp_ui::kBaseWidth);
  outY = ((localPos.y - vs.top) / h) * static_cast<double>(morse_exp_ui::kBaseHeight);
}

void MorseVstguiView::invalidateFromDirtyRegion() {
  if (!ui_) return;
  const auto dr = ui_->dirtyRect();
  if (!dr.dirty) return;
  if (dr.full || !hasRenderedOnce_) {
    invalid();
    return;
  }
  const CRect vs = getViewSize();
  const double sx = static_cast<double>(vs.getWidth()) / static_cast<double>(morse_exp_ui::kBaseWidth);
  const double sy = static_cast<double>(vs.getHeight()) / static_cast<double>(morse_exp_ui::kBaseHeight);
  CRect r(
      static_cast<CCoord>(vs.left + std::floor(dr.x * sx) - 2.0),
      static_cast<CCoord>(vs.top + std::floor(dr.y * sy) - 2.0),
      static_cast<CCoord>(vs.left + std::ceil((dr.x + dr.w) * sx) + 2.0),
      static_cast<CCoord>(vs.top + std::ceil((dr.y + dr.h) * sy) + 2.0));
  r.bound(vs);
  invalidRect(r);
}

void MorseVstguiView::invalidateFull() {
  hasRenderedOnce_ = false;
  invalid();
}

void MorseVstguiView::drawRect(CDrawContext* ctx, const CRect& updateRect) {
  if (!ctx || !ui_ || !snapshot_) return;
  if (!hasRenderedOnce_ || ui_->isDirty()) {
    ui_->renderFrame(*snapshot_);
    hasRenderedOnce_ = true;
  }
  renderer_.render(ctx, *snapshot_, getViewSize(), updateRect);
  setDirty(false);
}

void MorseVstguiView::processPostGesture() {
  if (!ui_) return;
  MorseUiEventDispatcher::dispatchPendingEvents(*ui_, controller_);
  invalidateFromDirtyRegion();
}

void MorseVstguiView::onMouseDownEvent(MouseDownEvent& event) {
  if (!ui_) return;
  const bool isLeft = event.buttonState.isLeft();
  const bool isRight = event.buttonState.isRight();
  if (!isLeft && !isRight) return;
  double lx = 0.0, ly = 0.0;
  toLogicalCoords(event.mousePosition, lx, ly);
  int32_t mods = 0;
  if (event.modifiers.has(ModifierKey::Shift)) mods |= 1;
  if (event.modifiers.has(ModifierKey::Alt)) mods |= 2;
  if (isLeft && event.clickCount >= 2) mods |= 4;
  if (isRight || event.modifiers.has(ModifierKey::Control) || event.modifiers.has(ModifierKey::Super)) {
    mods |= 8;
  }
  const auto nowMs = std::chrono::duration<double, std::milli>(
      std::chrono::steady_clock::now().time_since_epoch()).count();
  ui_->setTimeMs(nowMs);
  ui_->pointerDown(lx, ly, mods);
  processPostGesture();
  event.consumed = true;
}

void MorseVstguiView::onMouseMoveEvent(MouseMoveEvent& event) {
  if (!ui_) return;
  double lx = 0.0, ly = 0.0;
  toLogicalCoords(event.mousePosition, lx, ly);
  int32_t mods = 0;
  if (event.modifiers.has(ModifierKey::Shift)) mods |= 1;
  if (event.modifiers.has(ModifierKey::Alt)) mods |= 2;
  ui_->pointerMove(lx, ly, mods);
  processPostGesture();
  event.consumed = true;
}

void MorseVstguiView::onMouseUpEvent(MouseUpEvent& event) {
  if (!ui_) return;
  ui_->pointerUp();
  processPostGesture();
  event.consumed = true;
}

void MorseVstguiView::onMouseCancelEvent(MouseCancelEvent& event) {
  if (!ui_) return;
  ui_->cancelInteraction();
  processPostGesture();
  event.consumed = true;
}

void MorseVstguiView::onMouseExitEvent(MouseExitEvent& event) {
  if (!ui_) return;
  // Clear hover highlight only; if not dragging, zero host edits emitted
  ui_->pointerMove(-1000.0, -1000.0);
  processPostGesture();
  event.consumed = true;
}

void MorseVstguiView::onMouseWheelEvent(MouseWheelEvent& event) {
  if (!ui_) return;
  double lx = 0.0, ly = 0.0;
  toLogicalCoords(event.mousePosition, lx, ly);
  // VSTGUI deltaY > 0 means scroll UP; MorseMiniController expects deltaY < 0 for UP
  ui_->wheel(lx, ly, -event.deltaY);
  processPostGesture();
  event.consumed = true;
}

} // namespace morse_vst3
