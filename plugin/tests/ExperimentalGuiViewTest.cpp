#include "MorseParameterDefinitions.h"
#include "MorsePluginEngine.h"
#include "MorseVersion.h"

#include "pluginterfaces/base/funknown.h"
#include "pluginterfaces/base/ibstream.h"
#include "pluginterfaces/base/ipluginbase.h"
#include "pluginterfaces/gui/iplugview.h"
#include "pluginterfaces/gui/iplugviewcontentscalesupport.h"
#include "pluginterfaces/vst/ivstaudioprocessor.h"
#include "pluginterfaces/vst/ivstcomponent.h"
#include "pluginterfaces/vst/ivsteditcontroller.h"
#include "pluginterfaces/vst/ivstprocesscontext.h"

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>

#if defined(_WIN32)
#include <windows.h>
#else
#include <dlfcn.h>
#endif

namespace {

using namespace Steinberg;
using namespace Steinberg::Vst;

class SimpleMemStream : public IBStream {
public:
  tresult PLUGIN_API queryInterface(const TUID _iid, void** obj) override {
    if (FUnknownPrivate::iidEqual(_iid, IBStream::iid) || FUnknownPrivate::iidEqual(_iid, FUnknown::iid)) {
      addRef();
      *obj = this;
      return kResultOk;
    }
    *obj = nullptr;
    return kNoInterface;
  }
  uint32 PLUGIN_API addRef() override { return ++refCount_; }
  uint32 PLUGIN_API release() override {
    const uint32 r = --refCount_;
    if (r == 0) delete this;
    return r;
  }
  tresult PLUGIN_API read(void* buffer, int32 numBytes, int32* numBytesRead) override {
    const size_t avail = pos_ < data_.size() ? data_.size() - pos_ : 0;
    const size_t n = std::min<size_t>(avail, static_cast<size_t>(numBytes));
    if (n > 0) {
      std::memcpy(buffer, data_.data() + pos_, n);
      pos_ += n;
    }
    if (numBytesRead) *numBytesRead = static_cast<int32>(n);
    return kResultOk;
  }
  tresult PLUGIN_API write(void* buffer, int32 numBytes, int32* numBytesWritten) override {
    const auto* b = static_cast<const uint8_t*>(buffer);
    if (pos_ + static_cast<size_t>(numBytes) > data_.size()) data_.resize(pos_ + static_cast<size_t>(numBytes));
    std::memcpy(data_.data() + pos_, b, static_cast<size_t>(numBytes));
    pos_ += static_cast<size_t>(numBytes);
    if (numBytesWritten) *numBytesWritten = numBytes;
    return kResultOk;
  }
  tresult PLUGIN_API seek(int64 pos, int32 mode, int64* result) override {
    int64 next = static_cast<int64>(pos_);
    if (mode == kIBSeekSet) next = pos;
    else if (mode == kIBSeekCur) next += pos;
    else if (mode == kIBSeekEnd) next = static_cast<int64>(data_.size()) + pos;
    if (next < 0) return kInvalidArgument;
    pos_ = static_cast<size_t>(next);
    if (result) *result = next;
    return kResultOk;
  }
  tresult PLUGIN_API tell(int64* pos) override {
    if (pos) *pos = static_cast<int64>(pos_);
    return kResultOk;
  }
  void rewind() { pos_ = 0; }

private:
  uint32 refCount_ = 1;
  size_t pos_ = 0;
  std::vector<uint8_t> data_{};
};

#define CHECK(cond, msg)                                                              \
  do {                                                                                \
    if (!(cond)) {                                                                    \
      std::fprintf(stderr, "[ExpGUI View FAIL] %s (line %d)\n", (msg), __LINE__);     \
      return 1;                                                                       \
    }                                                                                 \
  } while (0)

} // namespace

int main(int argc, char** argv) {
  if (argc < 2) {
    std::fprintf(stderr, "Usage: %s <path-to-experimental-MORSE.so>\n", argv[0]);
    return 2;
  }

#if defined(_WIN32)
  HMODULE handle = LoadLibraryA(argv[1]);
  CHECK(handle != nullptr, "LoadLibraryA failed");
  auto initFn = reinterpret_cast<bool (*)()>(GetProcAddress(handle, "InitDll"));
  auto exitFn = reinterpret_cast<bool (*)()>(GetProcAddress(handle, "ExitDll"));
  auto getFactory = reinterpret_cast<IPluginFactory* (PLUGIN_API*)()>(GetProcAddress(handle, "GetPluginFactory"));
  if (initFn) CHECK(initFn(), "InitDll failed");
  const FIDString nativeType = kPlatformTypeHWND;
#else
  void* handle = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL);
  CHECK(handle != nullptr, "dlopen failed");
  auto moduleEntry = reinterpret_cast<bool (*)(void*)>(dlsym(handle, "ModuleEntry"));
  auto moduleExit = reinterpret_cast<bool (*)()>(dlsym(handle, "ModuleExit"));
  auto getFactory = reinterpret_cast<IPluginFactory* (PLUGIN_API*)()>(dlsym(handle, "GetPluginFactory"));
  CHECK(moduleEntry && moduleEntry(handle), "ModuleEntry failed");
  const FIDString nativeType = kPlatformTypeX11EmbedWindowID;
#endif

  IPluginFactory* factory = getFactory();
  CHECK(factory != nullptr, "GetPluginFactory returned null");

  const FUID procFuid(morse_vst3::kProcessorUid0, morse_vst3::kProcessorUid1,
                      morse_vst3::kProcessorUid2, morse_vst3::kProcessorUid3);
  const FUID ctrlFuid(morse_vst3::kControllerUid0, morse_vst3::kControllerUid1,
                      morse_vst3::kControllerUid2, morse_vst3::kControllerUid3);

  IComponent* comp = nullptr;
  CHECK(factory->createInstance(procFuid.toTUID(), IComponent::iid, reinterpret_cast<void**>(&comp)) == kResultOk,
        "createInstance(IComponent) failed");
  CHECK(comp->initialize(nullptr) == kResultOk, "comp->initialize failed");
  IAudioProcessor* proc = nullptr;
  CHECK(comp->queryInterface(IAudioProcessor::iid, reinterpret_cast<void**>(&proc)) == kResultOk,
        "queryInterface(IAudioProcessor) failed");

  IEditController* ctrl = nullptr;
  CHECK(factory->createInstance(ctrlFuid.toTUID(), IEditController::iid, reinterpret_cast<void**>(&ctrl)) == kResultOk,
        "createInstance(IEditController) failed");
  CHECK(ctrl->initialize(nullptr) == kResultOk, "ctrl->initialize failed");

  // 1. Repeated open/close lifecycle (25 cycles) + resize + DPI scale + wheel
  for (int cycle = 0; cycle < 25; ++cycle) {
    IPlugView* view = ctrl->createView(ViewType::kEditor);
    CHECK(view != nullptr, "createView(kEditor) returned null");
    CHECK(view->isPlatformTypeSupported(nativeType) == kResultTrue, "native platform type rejected");
    CHECK(view->isPlatformTypeSupported("INVALID_TYPE") == kResultFalse, "invalid platform type accepted");

    ViewRect sz{};
    CHECK(view->getSize(&sz) == kResultOk && sz.getWidth() == 1080 && sz.getHeight() == 620,
          "initial getSize must be 1080x620");
    CHECK(view->canResize() == kResultTrue, "canResize must be true");

    CHECK(view->attached(nullptr, nativeType) == kResultOk, "attached() failed");

    IPlugViewContentScaleSupport* scaleSup = nullptr;
    CHECK(view->queryInterface(IPlugViewContentScaleSupport::iid, reinterpret_cast<void**>(&scaleSup)) == kResultOk,
          "IPlugViewContentScaleSupport missing");
    CHECK(scaleSup->setContentScaleFactor(1.5f) == kResultOk, "setContentScaleFactor(1.5) failed");
    scaleSup->release();

    ViewRect resized{ 0, 0, 1200, 560 };
    CHECK(view->checkSizeConstraint(&resized) == kResultOk, "checkSizeConstraint failed");
    CHECK(view->onSize(&resized) == kResultOk, "onSize failed");
    CHECK(view->onWheel(1.0f) == kResultTrue, "onWheel failed");

    CHECK(view->removed() == kResultOk, "removed() failed");
    view->release();
  }

  // 2. Multi-instance: 4 concurrent IPlugViews attached simultaneously
  std::vector<IPlugView*> multiViews;
  for (int i = 0; i < 4; ++i) {
    IPlugView* v = ctrl->createView(ViewType::kEditor);
    CHECK(v != nullptr, "multi-instance createView failed");
    CHECK(v->attached(nullptr, nativeType) == kResultOk, "multi-instance attach failed");
    IPlugViewContentScaleSupport* sc = nullptr;
    CHECK(v->queryInterface(IPlugViewContentScaleSupport::iid, reinterpret_cast<void**>(&sc)) == kResultOk,
          "multi-instance scale iface failed");
    CHECK(sc->setContentScaleFactor(1.0f + 0.25f * static_cast<float>(i)) == kResultOk,
          "multi-instance scale set failed");
    sc->release();
    multiViews.push_back(v);
  }
  for (int i = 3; i >= 0; --i) {
    CHECK(multiViews[static_cast<size_t>(i)]->removed() == kResultOk, "multi-instance removed failed");
    multiViews[static_cast<size_t>(i)]->release();
  }

  // 3. Audio BIT_EXACT invariance while view opens, scales, resizes, and closes during active playback
  ProcessSetup setup{ kRealtime, kSample32, 128, 48000.0 };
  CHECK(proc->setupProcessing(setup) == kResultOk, "setupProcessing failed");
  CHECK(comp->setActive(true) == kResultOk, "setActive(true) failed");
  CHECK(proc->setProcessing(true) == kResultOk, "setProcessing(true) failed");

  morse_plugin::MorsePluginEngine refEngine;
  CHECK(refEngine.prepare(48000.0, 128), "refEngine.prepare failed");

  std::vector<float> inL(128), inR(128), outL(128), outR(128), refL(128), refR(128);
  for (int i = 0; i < 128; ++i) {
    inL[i] = static_cast<float>(std::sin(2.0 * 3.141592653589793 * 440.0 * i / 48000.0));
    inR[i] = static_cast<float>(std::cos(2.0 * 3.141592653589793 * 330.0 * i / 48000.0));
  }
  float* inPtrs[2] = { inL.data(), inR.data() };
  float* outPtrs[2] = { outL.data(), outR.data() };
  AudioBusBuffers inBus{};
  inBus.numChannels = 2;
  inBus.channelBuffers32 = inPtrs;
  AudioBusBuffers outBus{};
  outBus.numChannels = 2;
  outBus.channelBuffers32 = outPtrs;
  ProcessContext pc{};
  pc.state = ProcessContext::kPlaying | ProcessContext::kTempoValid | ProcessContext::kProjectTimeMusicValid;
  pc.sampleRate = 48000.0;
  pc.tempo = 120.0;
  morse_plugin::MorseHostContext refCtx{};
  refCtx.valid = true;
  refCtx.isPlaying = true;
  refCtx.hasTempo = true;
  refCtx.tempoBpm = 120.0;
  refCtx.hasPpq = true;

  IPlugView* liveView = ctrl->createView(ViewType::kEditor);
  CHECK(liveView && liveView->attached(nullptr, nativeType) == kResultOk, "liveView attach failed");

  double maxDiff = 0.0;
  for (int blk = 0; blk < 16; ++blk) {
    if (blk == 4) {
      ViewRect r{ 0, 0, 1350, 630 };
      CHECK(liveView->onSize(&r) == kResultOk, "liveView onSize during audio failed");
    }
    if (blk == 8) {
      // Destroy view mid-playback!
      CHECK(liveView->removed() == kResultOk, "liveView removed during audio failed");
      liveView->release();
      liveView = nullptr;
    }
    if (blk == 12) {
      // State save/restore + reopen editor mid-playback!
      auto* st = new SimpleMemStream();
      CHECK(comp->getState(st) == kResultOk, "getState during audio failed");
      st->rewind();
      CHECK(ctrl->setComponentState(st) == kResultOk, "setComponentState during audio failed");
      st->release();
      liveView = ctrl->createView(ViewType::kEditor);
      CHECK(liveView && liveView->attached(nullptr, nativeType) == kResultOk, "reopen liveView failed");
    }

    ProcessData pd{};
    pd.processMode = kRealtime;
    pd.symbolicSampleSize = kSample32;
    pd.numSamples = 128;
    pd.numInputs = 1;
    pd.numOutputs = 1;
    pd.inputs = &inBus;
    pd.outputs = &outBus;
    pd.processContext = &pc;
    CHECK(proc->process(pd) == kResultOk, "process() failed");
    refEngine.process(inL.data(), inR.data(), refL.data(), refR.data(), 128, refCtx, nullptr);

    for (int i = 0; i < 128; ++i) {
      maxDiff = std::max(maxDiff, std::fabs(static_cast<double>(outL[i]) - static_cast<double>(refL[i])));
      maxDiff = std::max(maxDiff, std::fabs(static_cast<double>(outR[i]) - static_cast<double>(refR[i])));
    }
    const double beats = (128.0 / 48000.0) * (120.0 / 60.0);
    pc.projectTimeMusic += beats;
    refCtx.ppqPosition += beats;
  }
  if (liveView) {
    CHECK(liveView->removed() == kResultOk, "final liveView removed failed");
    liveView->release();
  }
  CHECK(maxDiff == 0.0, "Audio output must be BIT_EXACT while experimental GUI opens/resizes/closes");

  CHECK(proc->setProcessing(false) == kResultOk, "setProcessing(false) failed");
  CHECK(comp->setActive(false) == kResultOk, "setActive(false) failed");
  CHECK(ctrl->terminate() == kResultOk, "ctrl->terminate failed");
  CHECK(comp->terminate() == kResultOk, "comp->terminate failed");
  ctrl->release();
  proc->release();
  comp->release();
  factory->release();

#if defined(_WIN32)
  if (exitFn) exitFn();
  FreeLibrary(handle);
#else
  CHECK(moduleExit(), "ModuleExit failed");
  dlclose(handle);
#endif

  std::printf("[ExpGUI View PASS] 25 open/close cycles, 4 concurrent multi-instance views, DPI scale, resize, mid-playback destroy/reopen, and BIT_EXACT audio invariance (maxDiff=%.12g) PASSED!\n",
              maxDiff);
  return 0;
}
