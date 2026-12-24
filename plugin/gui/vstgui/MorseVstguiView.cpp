#include "MorseVstguiView.h"
#include "../common/MorseUiEventDispatcher.h"
#include "../../vst3/MorseController.h"

#include "vstgui/lib/cframe.h"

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
  if (ui_->getOverlay() != 0) {
    if (auto* f = getFrame()) {
      f->setFocusView(this);
    }
  }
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
  ui_->captureLost();
  processPostGesture();
  event.consumed = true;
}

void MorseVstguiView::onMouseEnterEvent(MouseEnterEvent& event) {
  if (!ui_) return;
  double lx = 0.0, ly = 0.0;
  toLogicalCoords(event.mousePosition, lx, ly);
  ui_->pointerEnter(lx, ly);
  processPostGesture();
  event.consumed = true;
}

void MorseVstguiView::onMouseExitEvent(MouseExitEvent& event) {
  if (!ui_) return;
  // P0 Safety Fix (M3.1): explicit pointerLeave() — NEVER inject sentinel (-1000, -1000)!
  // Preserves active drag smoothly without jumping; clears hover when idle with 0 host edits.
  ui_->pointerLeave();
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

void MorseVstguiView::onKeyboardEvent(KeyboardEvent& event) {
  if (!ui_ || event.type != EventType::KeyDown) return;
  // Only capture keyboard events when an interactive overlay (e.g. Direct Numeric Edit) is open!
  // Never steal DAW shortcuts (Space, Ctrl+Z, transport, etc.) during normal use.
  if (ui_->getOverlay() == 0) return;

  int32_t keyCode = 0;
  int32_t charCode = 0;
  switch (event.virt) {
    case VirtualKey::Return:
    case VirtualKey::Enter:
      keyCode = 13;
      break;
    case VirtualKey::Escape:
      keyCode = 27;
      break;
    case VirtualKey::Back:
      keyCode = 8;
      break;
    case VirtualKey::Delete:
      keyCode = 127;
      break;
    default:
      break;
  }
  if (event.character >= 32 && event.character <= 126) {
    charCode = static_cast<int32_t>(event.character);
  }
  if (keyCode == 0 && charCode == 0) return;

  if (ui_->keyDown(keyCode, charCode)) {
    processPostGesture();
    event.consumed = true;
  }
}

void MorseVstguiView::looseFocus() {
  if (ui_) {
    ui_->captureLost();
    processPostGesture();
  }
  CView::looseFocus();
}

} // namespace morse_vst3
