#ifndef MORSE_VSTGUI_EDITOR_H
#define MORSE_VSTGUI_EDITOR_H

#include "../../vst3/MorseController.h"
#include "MorseVstguiView.h"
#include "morse_ui_bridge.h"

#include "pluginterfaces/gui/iplugviewcontentscalesupport.h"
#include "public.sdk/source/vst/vstguieditor.h"
#include "vstgui/lib/cvstguitimer.h"

#include <memory>

namespace morse_vst3 {

/**
 * Real host-embedded Steinberg VST3 VSTGUIEditor for MORSE v0.2.7.
 *
 * - Embeds directly into the DAW window via VSTGUI CFrame:
 *     - Linux: X11 Window + Steinberg IRunLoop via vstgui_linux_runloop_support
 *     - Windows: HWND via VSTGUI Win32/Direct2D backend
 * - 30 FPS (33ms) CVSTGUITimer runs ONLY while the editor is open (0% CPU closed).
 * - Supports proportional resize (675x315 .. 1800x840) and DPI scaling
 *   (IPlugViewContentScaleSupport 100%..200%).
 * - Observes MorseController for bidirectional automation, state restore, and
 *   live DSP playhead/effectiveBpm telemetry via non-RT IMessage.
 */
class MorseVstguiEditor
    : public Steinberg::Vst::VSTGUIEditor,
      public Steinberg::IPlugViewContentScaleSupport,
      public IMorseEditorObserver {
public:
  explicit MorseVstguiEditor(MorseController* controller);
  ~MorseVstguiEditor() override;

  // VSTGUIEditor lifecycle
  bool PLUGIN_API open(void* parent, const VSTGUI::PlatformType& platformType) override;
  void PLUGIN_API close() override;

  // Resize & DPI support
  Steinberg::tresult PLUGIN_API canResize() override { return Steinberg::kResultTrue; }
  Steinberg::tresult PLUGIN_API checkSizeConstraint(Steinberg::ViewRect* rect) override;
  Steinberg::tresult PLUGIN_API onSize(Steinberg::ViewRect* newSize) override;
  Steinberg::tresult PLUGIN_API setContentScaleFactor(
      Steinberg::IPlugViewContentScaleSupport::ScaleFactor factor) override;

  DEFINE_INTERFACES
    DEF_INTERFACE(Steinberg::IPlugViewContentScaleSupport)
  END_DEFINE_INTERFACES(Steinberg::Vst::VSTGUIEditor)
  REFCOUNT_METHODS(Steinberg::Vst::VSTGUIEditor)

  // IMorseEditorObserver callbacks (host UI thread)
  void onControllerParamChanged(
      Steinberg::Vst::ParamID id,
      Steinberg::Vst::ParamValue normValue) override;
  void onControllerFullStateSynced(
      const morse_plugin::MorsePluginStateData& state) override;
  void onControllerTelemetryReceived(const MorseTelemetryMsg& telemetry) override;
  void onControllerMidiTelemetryReceived(
      const morse_plugin::MorseMidiTelemetrySnapshot& snap) override;
  void onControllerMidiLearnChanged(
      const morse_plugin::MorseMidiLearnState& learnState) override;
  void onControllerUserPresetsChanged() override;

  // Explicit platform type validation (accepts X11EmbedWindowID on Linux, HWND on Windows)
  Steinberg::tresult PLUGIN_API isPlatformTypeSupported(Steinberg::FIDString type) override;

private:
  void onRefreshTimer();

  MorseController* morseController_ = nullptr;
  std::unique_ptr<morse_exp_ui::MorseMiniUiInstance> ui_{};
  MorseVstguiView* rootView_ = nullptr; // Owned by CFrame while open
  VSTGUI::SharedPointer<VSTGUI::CVSTGUITimer> refreshTimer_{};
  double contentScale_ = 1.0;
  uint32_t lastPerfModeToggleSeq_ = 0;
};

} // namespace morse_vst3

#endif /* MORSE_VSTGUI_EDITOR_H */
