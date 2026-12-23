#pragma once

#if defined(MORSE_HAS_VST3_SDK) && \
    (defined(MORSE_GUI_BACKEND_OFFSCREEN) || defined(MORSE_ENABLE_EXPERIMENTAL_GUI))

#include "MorseController.h"
#include "pluginterfaces/base/funknown.h"
#include "pluginterfaces/gui/iplugview.h"
#include "pluginterfaces/gui/iplugviewcontentscalesupport.h"

#include "morse_rasterizer.h"
#include "morse_ui_bridge.h"

#include <atomic>
#include <memory>

namespace morse_vst3 {

/**
 * Headless/Offscreen VST3 IPlugView backend (`MORSE_GUI_BACKEND=OFFSCREEN`) backed by
 * GeaStack-compiled canonical TypeScript UI Core + deterministic C++20 RGBA8888 rasterizer.
 *
 * Used for automated headless verification, pixel regressions, and deterministic offscreen
 * benchmarks without requiring a display server. Shares the exact same `MorseUiEventDispatcher`
 * and `MorseController` protocol as the real VSTGUI desktop backend.
 */
class MorseExperimentalPlugView final : public Steinberg::IPlugView,
                                        public Steinberg::IPlugViewContentScaleSupport,
                                        public IMorseEditorObserver {
public:
  explicit MorseExperimentalPlugView(MorseController* controller);
  ~MorseExperimentalPlugView() override;

  // FUnknown
  Steinberg::tresult PLUGIN_API queryInterface(const Steinberg::TUID _iid, void** obj) override;
  Steinberg::uint32 PLUGIN_API addRef() override;
  Steinberg::uint32 PLUGIN_API release() override;

  // IPlugView
  Steinberg::tresult PLUGIN_API isPlatformTypeSupported(Steinberg::FIDString type) override;
  Steinberg::tresult PLUGIN_API attached(void* parent, Steinberg::FIDString type) override;
  Steinberg::tresult PLUGIN_API removed() override;
  Steinberg::tresult PLUGIN_API onWheel(float distance) override;
  Steinberg::tresult PLUGIN_API onKeyDown(Steinberg::char16 key,
                                          Steinberg::int16 keyCode,
                                          Steinberg::int16 modifiers) override;
  Steinberg::tresult PLUGIN_API onKeyUp(Steinberg::char16 key,
                                        Steinberg::int16 keyCode,
                                        Steinberg::int16 modifiers) override;
  Steinberg::tresult PLUGIN_API getSize(Steinberg::ViewRect* size) override;
  Steinberg::tresult PLUGIN_API onSize(Steinberg::ViewRect* newSize) override;
  Steinberg::tresult PLUGIN_API onFocus(Steinberg::TBool state) override;
  Steinberg::tresult PLUGIN_API setFrame(Steinberg::IPlugFrame* frame) override;
  Steinberg::tresult PLUGIN_API canResize() override;
  Steinberg::tresult PLUGIN_API checkSizeConstraint(Steinberg::ViewRect* rect) override;

  // IPlugViewContentScaleSupport
  Steinberg::tresult PLUGIN_API setContentScaleFactor(ScaleFactor factor) override;

  // IMorseEditorObserver
  void onControllerParamChanged(uint32_t paramId, double normalizedValue) override;
  void onControllerFullStateSynced() override;
  void onControllerTelemetryUpdated(const morse_plugin::MorsePluginTelemetry& tel) override;

  // Host-safe UI-thread sync & pointer dispatch
  void syncParametersFromController();
  void renderOffscreenFrame();
  bool dispatchPointerDown(double logicalX, double logicalY, int button = 0);
  bool dispatchPointerMove(double logicalX, double logicalY);
  bool dispatchPointerUp();

private:
  void dispatchOutgoingUiEvents();

  std::atomic<Steinberg::uint32> refCount_{1};
  MorseController* controller_ = nullptr;
  Steinberg::IPlugFrame* plugFrame_ = nullptr;
  void* parentWindow_ = nullptr;
  bool attached_ = false;
  bool dispatchingEvents_ = false;

  int logicalWidth_ = 1080;
  int logicalHeight_ = 620;
  double dpiScale_ = 1.0;

  std::unique_ptr<morse_exp_ui::MorseMiniUiInstance> ui_;
  std::unique_ptr<morse_exp_ui::CommandSnapshot> cmdSnapshot_;
  morse_exp_ui::Framebuffer framebuffer_{};
};

} // namespace morse_vst3

#endif
