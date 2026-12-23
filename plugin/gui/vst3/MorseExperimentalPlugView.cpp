#if defined(MORSE_HAS_VST3_SDK) && \
    (defined(MORSE_GUI_BACKEND_OFFSCREEN) || defined(MORSE_ENABLE_EXPERIMENTAL_GUI))

#include "MorseExperimentalPlugView.h"

#include "MorseController.h"
#include "MorseParameterDefinitions.h"
#include "MorseUiEventDispatcher.h"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace morse_vst3 {

namespace {

constexpr int kBaseWidth = 1080;
constexpr int kBaseHeight = 620;
constexpr int kMinWidth = 864;
constexpr int kMinHeight = 496;
constexpr int kMaxWidth = 2160;
constexpr int kMaxHeight = 1240;

} // namespace

MorseExperimentalPlugView::MorseExperimentalPlugView(MorseController* controller)
    : controller_(controller) {}

MorseExperimentalPlugView::~MorseExperimentalPlugView() {
  if (attached_) {
    removed();
  }
}

Steinberg::tresult PLUGIN_API MorseExperimentalPlugView::queryInterface(const Steinberg::TUID _iid,
                                                                        void** obj) {
  if (!obj) return Steinberg::kInvalidArgument;
  if (Steinberg::FUnknownPrivate::iidEqual(_iid, Steinberg::IPlugView::iid) ||
      Steinberg::FUnknownPrivate::iidEqual(_iid, Steinberg::FUnknown::iid)) {
    addRef();
    *obj = static_cast<Steinberg::IPlugView*>(this);
    return Steinberg::kResultOk;
  }
  if (Steinberg::FUnknownPrivate::iidEqual(_iid, Steinberg::IPlugViewContentScaleSupport::iid)) {
    addRef();
    *obj = static_cast<Steinberg::IPlugViewContentScaleSupport*>(this);
    return Steinberg::kResultOk;
  }
  *obj = nullptr;
  return Steinberg::kNoInterface;
}

Steinberg::uint32 PLUGIN_API MorseExperimentalPlugView::addRef() {
  return refCount_.fetch_add(1, std::memory_order_relaxed) + 1;
}

Steinberg::uint32 PLUGIN_API MorseExperimentalPlugView::release() {
  const Steinberg::uint32 prev = refCount_.fetch_sub(1, std::memory_order_acq_rel);
  if (prev == 1) {
    delete this;
    return 0;
  }
  return prev - 1;
}

Steinberg::tresult PLUGIN_API MorseExperimentalPlugView::isPlatformTypeSupported(
    Steinberg::FIDString type) {
  if (!type) return Steinberg::kInvalidArgument;
#if defined(_WIN32)
  if (std::strcmp(type, Steinberg::kPlatformTypeHWND) == 0) return Steinberg::kResultTrue;
#elif defined(__APPLE__)
  if (std::strcmp(type, Steinberg::kPlatformTypeNSView) == 0) return Steinberg::kResultTrue;
#else
  if (std::strcmp(type, Steinberg::kPlatformTypeX11EmbedWindowID) == 0) return Steinberg::kResultTrue;
#endif
  return Steinberg::kResultFalse;
}

Steinberg::tresult PLUGIN_API MorseExperimentalPlugView::attached(void* parent,
                                                                  Steinberg::FIDString type) {
  if (isPlatformTypeSupported(type) != Steinberg::kResultTrue) {
    return Steinberg::kNotImplemented;
  }
  if (attached_) {
    removed();
  }
  parentWindow_ = parent;
  attached_ = true;

  ui_ = std::make_unique<morse_exp_ui::MorseMiniUiInstance>();
  cmdSnapshot_ = std::make_unique<morse_exp_ui::CommandSnapshot>();
  const int physW = std::max(1, static_cast<int>(std::lround(logicalWidth_ * dpiScale_)));
  const int physH = std::max(1, static_cast<int>(std::lround(logicalHeight_ * dpiScale_)));
  framebuffer_.resize(physW, physH);

  if (controller_) {
    controller_->registerEditorObserver(this);
    syncParametersFromController();
    controller_->requestFullSyncFromProcessor();
  }
  renderOffscreenFrame();
  return Steinberg::kResultOk;
}

Steinberg::tresult PLUGIN_API MorseExperimentalPlugView::removed() {
  if (controller_) {
    controller_->unregisterEditorObserver(this);
  }
  attached_ = false;
  parentWindow_ = nullptr;
  ui_.reset();
  cmdSnapshot_.reset();
  framebuffer_.rgba.clear();
  framebuffer_.rgba.shrink_to_fit();
  framebuffer_.width = 0;
  framebuffer_.height = 0;
  return Steinberg::kResultOk;
}

Steinberg::tresult PLUGIN_API MorseExperimentalPlugView::onWheel(float distance) {
  if (!attached_ || !ui_) return Steinberg::kResultFalse;
  const bool handled = ui_->wheel(357.0, 146.0, -static_cast<double>(distance));
  if (handled) {
    dispatchOutgoingUiEvents();
    renderOffscreenFrame();
    return Steinberg::kResultTrue;
  }
  return Steinberg::kResultFalse;
}

Steinberg::tresult PLUGIN_API MorseExperimentalPlugView::onKeyDown(Steinberg::char16 /*key*/,
                                                                   Steinberg::int16 /*keyCode*/,
                                                                   Steinberg::int16 /*modifiers*/) {
  return Steinberg::kResultFalse;
}

Steinberg::tresult PLUGIN_API MorseExperimentalPlugView::onKeyUp(Steinberg::char16 /*key*/,
                                                                 Steinberg::int16 /*keyCode*/,
                                                                 Steinberg::int16 /*modifiers*/) {
  return Steinberg::kResultFalse;
}

Steinberg::tresult PLUGIN_API MorseExperimentalPlugView::getSize(Steinberg::ViewRect* size) {
  if (!size) return Steinberg::kInvalidArgument;
  size->left = 0;
  size->top = 0;
  size->right = logicalWidth_;
  size->bottom = logicalHeight_;
  return Steinberg::kResultOk;
}

Steinberg::tresult PLUGIN_API MorseExperimentalPlugView::onSize(Steinberg::ViewRect* newSize) {
  if (!newSize) return Steinberg::kInvalidArgument;
  Steinberg::ViewRect constrained = *newSize;
  checkSizeConstraint(&constrained);
  logicalWidth_ = std::max(kMinWidth, constrained.getWidth());
  logicalHeight_ = std::max(kMinHeight, constrained.getHeight());
  if (attached_ && ui_) {
    const int physW = std::max(1, static_cast<int>(std::lround(logicalWidth_ * dpiScale_)));
    const int physH = std::max(1, static_cast<int>(std::lround(logicalHeight_ * dpiScale_)));
    framebuffer_.resize(physW, physH);
    renderOffscreenFrame();
  }
  return Steinberg::kResultOk;
}

Steinberg::tresult PLUGIN_API MorseExperimentalPlugView::onFocus(Steinberg::TBool /*state*/) {
  return Steinberg::kResultOk;
}

Steinberg::tresult PLUGIN_API MorseExperimentalPlugView::setFrame(Steinberg::IPlugFrame* frame) {
  plugFrame_ = frame;
  return Steinberg::kResultOk;
}

Steinberg::tresult PLUGIN_API MorseExperimentalPlugView::canResize() {
  return Steinberg::kResultTrue;
}

Steinberg::tresult PLUGIN_API MorseExperimentalPlugView::checkSizeConstraint(
    Steinberg::ViewRect* rect) {
  if (!rect) return Steinberg::kInvalidArgument;
  int w = std::clamp(static_cast<int>(rect->getWidth()), kMinWidth, kMaxWidth);
  int h = static_cast<int>(std::lround(static_cast<double>(w) * static_cast<double>(kBaseHeight) /
                                       static_cast<double>(kBaseWidth)));
  h = std::clamp(h, kMinHeight, kMaxHeight);
  rect->right = rect->left + w;
  rect->bottom = rect->top + h;
  return Steinberg::kResultOk;
}

Steinberg::tresult PLUGIN_API MorseExperimentalPlugView::setContentScaleFactor(ScaleFactor factor) {
  dpiScale_ = std::clamp(static_cast<double>(factor), 0.75, 3.0);
  if (attached_ && ui_) {
    const int physW = std::max(1, static_cast<int>(std::lround(logicalWidth_ * dpiScale_)));
    const int physH = std::max(1, static_cast<int>(std::lround(logicalHeight_ * dpiScale_)));
    framebuffer_.resize(physW, physH);
    renderOffscreenFrame();
  }
  return Steinberg::kResultOk;
}

void MorseExperimentalPlugView::onControllerParamChanged(uint32_t paramId, double normalizedValue) {
  if (!attached_ || !ui_ || dispatchingEvents_) return;
  MorseUiEventDispatcher::syncSingleParamToUi(*ui_, paramId, normalizedValue);
}

void MorseExperimentalPlugView::onControllerFullStateSynced() {
  if (!attached_ || !ui_ || !controller_) return;
  MorseUiEventDispatcher::syncFullControllerToUi(*controller_, *ui_, true);
}

void MorseExperimentalPlugView::onControllerTelemetryUpdated(
    const morse_plugin::MorsePluginTelemetry& tel) {
  if (!attached_ || !ui_) return;
  MorseUiEventDispatcher::syncTelemetryToUi(*ui_, tel);
}

void MorseExperimentalPlugView::syncParametersFromController() {
  if (!controller_ || !ui_) return;
  MorseUiEventDispatcher::syncFullControllerToUi(*controller_, *ui_, true);
}

void MorseExperimentalPlugView::renderOffscreenFrame() {
  if (!attached_ || !ui_ || !cmdSnapshot_ || framebuffer_.width <= 0 || framebuffer_.height <= 0) {
    return;
  }
  ui_->renderFrame(*cmdSnapshot_);
  const double effectiveScale =
      static_cast<double>(framebuffer_.width) / static_cast<double>(kBaseWidth);
  morse_exp_ui::rasterizeCommands(*cmdSnapshot_, framebuffer_, effectiveScale);
}

bool MorseExperimentalPlugView::dispatchPointerDown(double logicalX, double logicalY, int button) {
  if (!attached_ || !ui_) return false;
  const bool handled = ui_->pointerDown(logicalX, logicalY, button);
  if (handled) {
    dispatchOutgoingUiEvents();
    renderOffscreenFrame();
  }
  return handled;
}

bool MorseExperimentalPlugView::dispatchPointerMove(double logicalX, double logicalY) {
  if (!attached_ || !ui_) return false;
  const bool handled = ui_->pointerMove(logicalX, logicalY);
  if (handled) {
    dispatchOutgoingUiEvents();
    renderOffscreenFrame();
  }
  return handled;
}

bool MorseExperimentalPlugView::dispatchPointerUp() {
  if (!attached_ || !ui_) return false;
  const bool handled = ui_->pointerUp();
  dispatchOutgoingUiEvents();
  if (handled) renderOffscreenFrame();
  return handled;
}

void MorseExperimentalPlugView::dispatchOutgoingUiEvents() {
  if (!controller_ || !ui_) return;
  dispatchingEvents_ = true;
  MorseUiEventDispatcher::dispatchEvents(*controller_, *ui_);
  dispatchingEvents_ = false;
}

} // namespace morse_vst3

#endif
