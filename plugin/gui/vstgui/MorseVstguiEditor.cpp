#include "MorseVstguiEditor.h"
#include "../common/MorseUiEventDispatcher.h"

#include "pluginterfaces/gui/iplugview.h"
#include "vstgui/lib/cframe.h"
#include "vstgui/lib/platform/platformfactory.h"

#if defined(__linux__)
#include "public.sdk/source/vst/vstgui_linux_runloop_support.h"
#include "vstgui/lib/platform/linux/cairographicscontext.h"
#include "vstgui/lib/platform/linux/linuxfactory.h"
#include "vstgui/lib/platform/linux/x11platform.h"
#endif

#include <algorithm>
#include <cmath>
#include <cstring>

namespace morse_vst3 {

using namespace Steinberg;
using namespace Steinberg::Vst;
using namespace VSTGUI;

namespace {
static constexpr int32_t kMinEditorW = 864;
static constexpr int32_t kMinEditorH = 496;
static constexpr int32_t kMaxEditorW = 2160;
static constexpr int32_t kMaxEditorH = 1240;
static constexpr double kAspectRatio =
    static_cast<double>(morse_exp_ui::kBaseWidth) / static_cast<double>(morse_exp_ui::kBaseHeight);
static constexpr uint32_t kRefreshIntervalMs = 33; // ~30 FPS open-only timer
} // namespace

MorseVstguiEditor::MorseVstguiEditor(MorseController* controller)
    : VSTGUIEditor(controller),
      morseController_(controller) {
  ViewRect defaultRect(0, 0, morse_exp_ui::kBaseWidth, morse_exp_ui::kBaseHeight);
  setRect(defaultRect);
}

MorseVstguiEditor::~MorseVstguiEditor() {
  if (refreshTimer_) {
    refreshTimer_->stop();
    refreshTimer_ = nullptr;
  }
  if (morseController_) {
    morseController_->removeEditorObserver(this);
  }
}

tresult PLUGIN_API MorseVstguiEditor::isPlatformTypeSupported(FIDString type) {
  if (!type) return kInvalidArgument;
#if defined(_WIN32)
  if (std::strcmp(type, kPlatformTypeHWND) == 0) return kResultTrue;
#elif defined(__linux__)
  if (std::strcmp(type, kPlatformTypeX11EmbedWindowID) == 0) return kResultTrue;
#elif defined(__APPLE__)
  if (std::strcmp(type, kPlatformTypeNSView) == 0) return kResultTrue;
#endif
  return kResultFalse;
}

#if defined(__linux__)
namespace {
int g_openLinuxEditors = 0;
}
#endif

bool PLUGIN_API MorseVstguiEditor::open(void* parent, const PlatformType& platformType) {
  if (!parent) return false;

  const ViewRect curRect = getRect();
  const CCoord w = static_cast<CCoord>(std::max<int32>(kMinEditorW, curRect.getWidth()));
  const CCoord h = static_cast<CCoord>(std::max<int32>(kMinEditorH, curRect.getHeight()));
  CRect frameSize(0, 0, w, h);

  auto* newFrame = new CFrame(frameSize, this);
  if (!newFrame) return false;

  IPlatformFrameConfig* config = nullptr;
#if defined(__linux__)
  X11::FrameConfig x11Config{};
  if (auto* linuxFactory = VSTGUI::getPlatformFactory().asLinuxFactory()) {
    if (plugFrame && (!linuxFactory->getRunLoop() || g_openLinuxEditors == 0)) {
      Steinberg::Linux::setupVSTGUIRunloop(plugFrame);
    }
    if (const auto& runLoop = linuxFactory->getRunLoop()) {
      x11Config.runLoop = runLoop;
      config = &x11Config;
    }
  }
#endif

  if (!newFrame->open(parent, platformType, config)) {
    newFrame->forget();
    return false;
  }
#if defined(__linux__)
  ++g_openLinuxEditors;
#endif

  frame = newFrame;
  ui_ = std::make_unique<morse_exp_ui::MorseMiniUiInstance>();
  if (morseController_) {
    lastPerfModeToggleSeq_ = morseController_->cachedMidiTelemetry().perfModeToggleSeq;
    MorseUiEventDispatcher::syncFullStateToUi(*ui_, morseController_->cachedState(), morseController_);
    MorseUiEventDispatcher::syncUserPresetsToUi(*ui_, morseController_->userPresetStore());
    MorseUiEventDispatcher::syncTelemetryToUi(*ui_, morseController_->cachedTelemetry());
    MorseUiEventDispatcher::syncMidiLearnToUi(*ui_, morseController_->midiLearnState());
    morseController_->addEditorObserver(this);
    morseController_->requestFullSyncFromProcessor();
    morseController_->requestTelemetryFromProcessor();
    morseController_->requestMidiTelemetryFromProcessor();
  }

  rootView_ = new MorseVstguiView(frameSize, morseController_, ui_.get());
  frame->addView(rootView_);
  rootView_->invalidateFull();

  // Start ~30 FPS telemetry polling timer ONLY while editor is open (0% CPU closed)
  refreshTimer_ = makeOwned<CVSTGUITimer>(
      [this](CVSTGUITimer*) { this->onRefreshTimer(); },
      kRefreshIntervalMs,
      true);

  return true;
}

void PLUGIN_API MorseVstguiEditor::close() {
  if (refreshTimer_) {
    refreshTimer_->stop();
    refreshTimer_ = nullptr;
  }
  if (morseController_) {
    // M3.2.1: Never leave MIDI Learn armed after closing the editor window.
    if (morseController_->midiLearnState().status ==
        static_cast<uint8_t>(morse_plugin::MidiLearnStatus::Armed)) {
      morseController_->cancelMidiLearn();
    }
    morseController_->removeEditorObserver(this);
  }
  if (ui_) {
    ui_->cancelInteraction();
    MorseUiEventDispatcher::dispatchPendingEvents(*ui_, morseController_);
  }
  rootView_ = nullptr; // Released by CFrame::close()
  if (frame) {
#if defined(__linux__)
    // Workaround for upstream VSTGUI4 x11platform.cpp omitting cairo_device_finish()
    // prior to xcb_disconnect() when the last X11 frame closes (otherwise reopening
    // an editor reuses the same xcb_connection_t* heap address and aborts inside
    // cairo-xcb-screen.c:_get_screen_index).
    if (g_openLinuxEditors == 1) {
      if (auto* linuxFactory = VSTGUI::getPlatformFactory().asLinuxFactory()) {
        auto dev = std::dynamic_pointer_cast<VSTGUI::CairoGraphicsDevice>(
            linuxFactory->getCairoGraphicsDeviceFactory().getDeviceForScreen(0));
        if (dev && dev->get()) {
          cairo_device_finish(dev->get());
        }
      }
    }
#endif
    auto* f = frame;
    frame = nullptr;
    f->close();
  }
  ui_.reset();
#if defined(__linux__)
  if (g_openLinuxEditors > 0) {
    --g_openLinuxEditors;
  }
  if (g_openLinuxEditors == 0) {
    if (auto* linuxFactory = VSTGUI::getPlatformFactory().asLinuxFactory()) {
      linuxFactory->setRunLoop(nullptr);
    }
  }
#endif
}

void MorseVstguiEditor::onRefreshTimer() {
  if (!frame || !rootView_ || !ui_) return;
  if (morseController_) {
    morseController_->requestTelemetryFromProcessor();
    morseController_->requestMidiTelemetryFromProcessor();
  }
  rootView_->invalidateFromDirtyRegion();
}

tresult PLUGIN_API MorseVstguiEditor::checkSizeConstraint(ViewRect* rect) {
  if (!rect) return kInvalidArgument;
  int32 w = std::clamp<int32>(rect->getWidth(), kMinEditorW, kMaxEditorW);
  int32 h = static_cast<int32>(std::lround(static_cast<double>(w) / kAspectRatio));
  if (h < kMinEditorH) {
    h = kMinEditorH;
    w = static_cast<int32>(std::lround(static_cast<double>(h) * kAspectRatio));
  } else if (h > kMaxEditorH) {
    h = kMaxEditorH;
    w = static_cast<int32>(std::lround(static_cast<double>(h) * kAspectRatio));
  }
  rect->right = rect->left + w;
  rect->bottom = rect->top + h;
  return kResultTrue;
}

tresult PLUGIN_API MorseVstguiEditor::onSize(ViewRect* newSize) {
  if (!newSize) return kInvalidArgument;
  ViewRect constrained = *newSize;
  checkSizeConstraint(&constrained);
  const tresult res = VSTGUIEditor::onSize(&constrained);
  if (frame && rootView_) {
    CRect vr(0, 0, constrained.getWidth(), constrained.getHeight());
    frame->setSize(vr.getWidth(), vr.getHeight());
    rootView_->setViewSize(vr);
    rootView_->setMouseableArea(vr);
    rootView_->invalidateFull();
  }
  return res;
}

tresult PLUGIN_API MorseVstguiEditor::setContentScaleFactor(
    Steinberg::IPlugViewContentScaleSupport::ScaleFactor factor) {
  const double safe = std::clamp(static_cast<double>(factor), 0.8, 2.0);
  contentScale_ = safe;
  const int32 newW = std::clamp<int32>(
      static_cast<int32>(std::lround(static_cast<double>(morse_exp_ui::kBaseWidth) * contentScale_)),
      kMinEditorW, kMaxEditorW);
  const int32 newH = std::clamp<int32>(
      static_cast<int32>(std::lround(static_cast<double>(morse_exp_ui::kBaseHeight) * contentScale_)),
      kMinEditorH, kMaxEditorH);
  ViewRect scaledRect(0, 0, newW, newH);
  if (plugFrame) {
    plugFrame->resizeView(this, &scaledRect);
  } else {
    rect = scaledRect;
  }
  if (frame) {
    CRect vr(0, 0, newW, newH);
    frame->setSize(vr.getWidth(), vr.getHeight());
    if (rootView_) {
      rootView_->setViewSize(vr);
      rootView_->setMouseableArea(vr);
      rootView_->invalidateFull();
    }
  }
  return kResultTrue;
}

void MorseVstguiEditor::onControllerParamChanged(ParamID id, ParamValue normValue) {
  if (!ui_ || !rootView_) return;
  ui_->setHostParameter(static_cast<int32_t>(id), normValue);
  rootView_->invalidateFromDirtyRegion();
}

void MorseVstguiEditor::onControllerFullStateSynced(const morse_plugin::MorsePluginStateData& state) {
  if (!ui_ || !rootView_) return;
  MorseUiEventDispatcher::syncFullStateToUi(*ui_, state, morseController_);
  rootView_->invalidateFromDirtyRegion();
}

void MorseVstguiEditor::onControllerTelemetryReceived(const MorseTelemetryMsg& telemetry) {
  if (!ui_ || !rootView_) return;
  MorseUiEventDispatcher::syncTelemetryToUi(*ui_, telemetry);
  rootView_->invalidateFromDirtyRegion();
}

void MorseVstguiEditor::onControllerMidiTelemetryReceived(
    const morse_plugin::MorseMidiTelemetrySnapshot& snap) {
  if (!ui_ || !rootView_) return;
  MorseUiEventDispatcher::syncMidiTelemetryToUi(*ui_, snap, lastPerfModeToggleSeq_, morseController_);
  rootView_->invalidateFromDirtyRegion();
}

void MorseVstguiEditor::onControllerMidiLearnChanged(
    const morse_plugin::MorseMidiLearnState& learnState) {
  if (!ui_ || !rootView_) return;
  MorseUiEventDispatcher::syncMidiLearnToUi(*ui_, learnState);
  rootView_->invalidateFromDirtyRegion();
}

void MorseVstguiEditor::onControllerUserPresetsChanged() {
  if (!ui_ || !rootView_ || !morseController_) return;
  MorseUiEventDispatcher::syncUserPresetsToUi(*ui_, morseController_->userPresetStore());
  rootView_->invalidateFromDirtyRegion();
}

} // namespace morse_vst3
