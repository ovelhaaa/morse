#pragma once

#if defined(MORSE_HAS_VST3_SDK) && defined(MORSE_ENABLE_EXPERIMENTAL_GUI)

#include "pluginterfaces/base/funknown.h"
#include "pluginterfaces/gui/iplugview.h"
#include "pluginterfaces/gui/iplugviewcontentscalesupport.h"

#include "morse_rasterizer.h"
#include "morse_ui_bridge.h"

#include <atomic>
#include <memory>

namespace morse_vst3 {

class MorseController;

/**
 * Isolated M2.6 Experimental VST3 IPlugView adapter backed by the GeaStack-compiled
 * canonical TypeScript MORSE Mini Editor (`experiments/geastack-ui/`).
 *
 * Strictly compiled ONLY when `-DMORSE_ENABLE_EXPERIMENTAL_GUI=ON` (default OFF).
 * Architectural guarantees:
 *   - Per-view instance ownership (zero global singletons; multi-instance safe).
 *   - Zero standalone event loop / blocking message pump.
 *   - Zero audio-thread interaction (all host edits flow strictly via UI-thread EditController).
 *   - Closed-editor CPU cost is identically zero (resources allocated on attach, freed on remove).
 */
class MorseExperimentalPlugView final : public Steinberg::IPlugView,
                                        public Steinberg::IPlugViewContentScaleSupport {
public:
  explicit MorseExperimentalPlugView(MorseController* controller);
  ~MorseExperimentalPlugView();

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

  // Host-safe UI-thread sync & pointer dispatch
  void syncParametersFromController();
  void renderOffscreenFrame();
  bool dispatchPointerDown(double logicalX, double logicalY, int button = 0);
  bool dispatchPointerMove(double logicalX, double logicalY);
  bool dispatchPointerUp();

private:
  void pushUiEditToController();

  std::atomic<Steinberg::uint32> refCount_{1};
  MorseController* controller_ = nullptr;
  Steinberg::IPlugFrame* plugFrame_ = nullptr;
  void* parentWindow_ = nullptr;
  bool attached_ = false;

  int logicalWidth_ = 900;
  int logicalHeight_ = 420;
  double dpiScale_ = 1.0;

  std::unique_ptr<morse_exp_ui::MorseMiniUiInstance> ui_;
  std::unique_ptr<morse_exp_ui::CommandSnapshot> cmdSnapshot_;
  morse_exp_ui::Framebuffer framebuffer_{};
};

} // namespace morse_vst3

#endif
