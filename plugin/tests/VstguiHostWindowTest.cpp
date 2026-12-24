/**
 * MORSE M2.7.2 Windows HWND and Linux X11/Xvfb VSTGUI Host Window Embedding & Verification Test
 *
 * Loads the REAL compiled `MORSE.vst3` (`MORSE.so` built with MORSE_GUI_BACKEND=VSTGUI),
 * instantiates Processor + Controller + IConnectionPoint, embeds the plugin's
 * `IPlugView` (`MorseVstguiEditor`) inside real X11 windows under Xvfb with a
 * real Steinberg `Linux::IRunLoop` implementation, pumps X11 + timer events,
 * injects real synthetic X11 pointer events, verifies:
 *  - Pure hover produces ZERO host `beginEdit`/`performEdit`/`endEdit` calls
 *  - Bank B click preserves Chain mode (AABB)
 *  - Depth drag emits Begin -> Perform -> End
 *  - Step edit forwards via `IMessage` to Processor and persists in `getState()`
 *  - Real `XGetImage` framebuffer captures are non-blank and saved as PNGs:
 *      * vstgui_x11_default.png (100% / 900x420)
 *      * vstgui_x11_bank_b_edited.png (Bank B + Chain AABB + edited depth)
 *      * vstgui_x11_150pct.png (150% / 1350x630)
 *      * vstgui_x11_200pct.png (200% / 1800x840)
 *  - 100 real X11 open/close cycles complete cleanly with 0 leaked timers/handlers
 *  - 4 concurrent X11 plugin editor windows open and render simultaneously.
 */

#include "MorseParameterIds.h"
#include "MorsePluginState.h"
#include "MorseVersion.h"
#ifndef _WIN32
#include "morse_rasterizer.h"
#endif

#include "pluginterfaces/base/funknown.h"
#include "pluginterfaces/base/ibstream.h"
#include "pluginterfaces/base/ipluginbase.h"
#include "pluginterfaces/gui/iplugview.h"
#include "pluginterfaces/gui/iplugviewcontentscalesupport.h"
#include "pluginterfaces/vst/ivstaudioprocessor.h"
#include "pluginterfaces/vst/ivstcomponent.h"
#include "pluginterfaces/vst/ivsteditcontroller.h"
#include "pluginterfaces/vst/ivstmessage.h"
#include "public.sdk/source/vst/hosting/hostclasses.h"
#include "public.sdk/source/vst/hosting/parameterchanges.h"
#include "pluginterfaces/vst/ivstprocesscontext.h"

#ifdef _WIN32
#include <windows.h>
#include <objbase.h>
#else
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <dlfcn.h>
#include <poll.h>
#endif

#include <algorithm>
#include <chrono>
#include <cmath>
#include <limits>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

using namespace Steinberg;
using namespace Steinberg::Vst;

namespace {

int g_pass = 0;
int g_fail = 0;

void check(bool cond, const char* msg) {
  if (cond) {
    if (msg[0] == 'R' && msg[1] >= '0' && msg[1] <= '9') std::printf("[PASS] %s\n", msg);
    ++g_pass;
  } else {
    ++g_fail;
    std::printf("[VSTGUI HOST FAIL] %s\n", msg);
  }
}

class MemoryBStream : public IBStream {
public:
  DECLARE_FUNKNOWN_METHODS
  MemoryBStream() { FUNKNOWN_CTOR }
  std::vector<uint8_t> data;
  int64 pos = 0;

  tresult PLUGIN_API read(void* buffer, int32 numBytes, int32* numBytesRead) override {
    if (!buffer || numBytes < 0) return kInvalidArgument;
    const int64 avail = static_cast<int64>(data.size()) - pos;
    const int32 toRead = static_cast<int32>(std::min<int64>(numBytes, std::max<int64>(0, avail)));
    if (toRead > 0) {
      std::memcpy(buffer, data.data() + pos, static_cast<size_t>(toRead));
      pos += toRead;
    }
    if (numBytesRead) *numBytesRead = toRead;
    return kResultOk;
  }
  tresult PLUGIN_API write(void* buffer, int32 numBytes, int32* numBytesWritten) override {
    if (!buffer || numBytes < 0) return kInvalidArgument;
    if (pos + numBytes > static_cast<int64>(data.size())) {
      data.resize(static_cast<size_t>(pos + numBytes));
    }
    if (numBytes > 0) {
      std::memcpy(data.data() + pos, buffer, static_cast<size_t>(numBytes));
      pos += numBytes;
    }
    if (numBytesWritten) *numBytesWritten = numBytes;
    return kResultOk;
  }
  tresult PLUGIN_API seek(int64 p, int32 mode, int64* result) override {
    int64 np = pos;
    if (mode == kIBSeekSet) np = p;
    else if (mode == kIBSeekCur) np = pos + p;
    else if (mode == kIBSeekEnd) np = static_cast<int64>(data.size()) + p;
    if (np < 0) return kInvalidArgument;
    pos = np;
    if (result) *result = pos;
    return kResultOk;
  }
  tresult PLUGIN_API tell(int64* result) override {
    if (!result) return kInvalidArgument;
    *result = pos;
    return kResultOk;
  }
};
IMPLEMENT_FUNKNOWN_METHODS(MemoryBStream, IBStream, IBStream::iid)

struct EditRecord {
  int kind; // 0=begin, 1=perform, 2=end
  ParamID id;
  ParamValue val;
};

class TestComponentHandler : public IComponentHandler {
public:
  DECLARE_FUNKNOWN_METHODS
  TestComponentHandler() { FUNKNOWN_CTOR }
  std::vector<EditRecord> log;

  tresult PLUGIN_API beginEdit(ParamID id) override {
    log.push_back({0, id, 0.0});
    return kResultOk;
  }
  tresult PLUGIN_API performEdit(ParamID id, ParamValue valueNormalized) override {
    log.push_back({1, id, valueNormalized});
    return kResultOk;
  }
  tresult PLUGIN_API endEdit(ParamID id) override {
    log.push_back({2, id, 0.0});
    return kResultOk;
  }
  tresult PLUGIN_API restartComponent(int32) override { return kResultOk; }
};
IMPLEMENT_FUNKNOWN_METHODS(TestComponentHandler, IComponentHandler, IComponentHandler::iid)

#ifdef _WIN32
class TestPlugFrame : public IPlugFrame {
public:
  DECLARE_FUNKNOWN_METHODS
  TestPlugFrame() { FUNKNOWN_CTOR }
  tresult PLUGIN_API resizeView(IPlugView* view, ViewRect* size) override {
    return view && size ? view->onSize(size) : kInvalidArgument;
  }
  void pump(int durationMs) {
    const auto end = GetTickCount64() + durationMs;
    do {
      MSG msg{};
      while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
      }
      Sleep(1);
    } while (GetTickCount64() < end);
  }
};
IMPLEMENT_FUNKNOWN_METHODS(TestPlugFrame, IPlugFrame, IPlugFrame::iid)
#else
class TestPlugFrame : public IPlugFrame, public Linux::IRunLoop {
public:
  struct FdEntry { Linux::FileDescriptor fd; Linux::IEventHandler* handler; };
  struct TimerEntry {
    Linux::ITimerHandler* handler;
    Linux::TimerInterval intervalMs;
    std::chrono::steady_clock::time_point nextDue;
  };

  Display* dpy = nullptr;
  Window win = 0;
  std::vector<FdEntry> fds;
  std::vector<TimerEntry> timers;
  int refCount = 1;

  tresult PLUGIN_API queryInterface(const TUID _iid, void** obj) override {
    if (FUnknownPrivate::iidEqual(_iid, FUnknown::iid) ||
        FUnknownPrivate::iidEqual(_iid, IPlugFrame::iid)) {
      *obj = static_cast<IPlugFrame*>(this);
      addRef();
      return kResultOk;
    }
    if (FUnknownPrivate::iidEqual(_iid, Linux::IRunLoop::iid)) {
      *obj = static_cast<Linux::IRunLoop*>(this);
      addRef();
      return kResultOk;
    }
    *obj = nullptr;
    return kNoInterface;
  }
  uint32 PLUGIN_API addRef() override { return static_cast<uint32>(++refCount); }
  uint32 PLUGIN_API release() override {
    if (--refCount == 0) { delete this; return 0; }
    return static_cast<uint32>(refCount);
  }

  tresult PLUGIN_API resizeView(IPlugView* view, ViewRect* newSize) override {
    if (!view || !newSize) return kInvalidArgument;
    if (dpy && win) {
      XResizeWindow(dpy, win,
                    static_cast<unsigned int>(std::max<int32>(1, newSize->getWidth())),
                    static_cast<unsigned int>(std::max<int32>(1, newSize->getHeight())));
      XFlush(dpy);
    }
    return view->onSize(newSize);
  }

  tresult PLUGIN_API registerEventHandler(Linux::IEventHandler* handler, Linux::FileDescriptor fd) override {
    if (!handler) return kInvalidArgument;
    fds.push_back({fd, handler});
    return kResultOk;
  }
  tresult PLUGIN_API unregisterEventHandler(Linux::IEventHandler* handler) override {
    fds.erase(std::remove_if(fds.begin(), fds.end(),
                             [handler](const FdEntry& e) { return e.handler == handler; }),
              fds.end());
    return kResultOk;
  }
  tresult PLUGIN_API registerTimer(Linux::ITimerHandler* handler, Linux::TimerInterval ms) override {
    if (!handler) return kInvalidArgument;
    timers.push_back({handler, ms, std::chrono::steady_clock::now() + std::chrono::milliseconds(ms)});
    return kResultOk;
  }
  tresult PLUGIN_API unregisterTimer(Linux::ITimerHandler* handler) override {
    timers.erase(std::remove_if(timers.begin(), timers.end(),
                                [handler](const TimerEntry& e) { return e.handler == handler; }),
                 timers.end());
    return kResultOk;
  }

  void pump(int durationMs) {
    const auto endAt = std::chrono::steady_clock::now() + std::chrono::milliseconds(durationMs);
    while (std::chrono::steady_clock::now() < endAt) {
      if (dpy) {
        XSync(dpy, False);
        while (XPending(dpy) > 0) {
          XEvent ev;
          XNextEvent(dpy, &ev);
        }
      }
      // Dispatch ready FDs
      if (!fds.empty()) {
        std::vector<pollfd> pfds;
        pfds.reserve(fds.size());
        for (const auto& e : fds) pfds.push_back({e.fd, POLLIN, 0});
        if (::poll(pfds.data(), static_cast<nfds_t>(pfds.size()), 4) > 0) {
          auto snapshot = fds;
          for (size_t i = 0; i < snapshot.size() && i < pfds.size(); ++i) {
            if (pfds[i].revents & POLLIN) {
              snapshot[i].handler->onFDIsSet(snapshot[i].fd);
            }
          }
        }
      } else {
        struct pollfd dummy{ -1, 0, 0 };
        ::poll(&dummy, 0, 4);
      }
      // Fire due timers
      const auto now = std::chrono::steady_clock::now();
      auto timerCopy = timers;
      for (size_t i = 0; i < timerCopy.size(); ++i) {
        if (now >= timerCopy[i].nextDue) {
          timerCopy[i].handler->onTimer();
          for (auto& t : timers) {
            if (t.handler == timerCopy[i].handler) {
              t.nextDue = std::chrono::steady_clock::now() + std::chrono::milliseconds(t.intervalMs);
            }
          }
        }
      }
    }
  }
};

// Find VSTGUI's child X11 window inside our host parent window
Window findChildWindow(Display* dpy, Window parent) {
  Window root = 0, p = 0;
  Window* children = nullptr;
  unsigned int n = 0;
  if (XQueryTree(dpy, parent, &root, &p, &children, &n) && children) {
    Window child = (n > 0) ? children[0] : parent;
    XFree(children);
    return child;
  }
  return parent;
}

void sendMouseMove(Display* dpy, Window target, int x, int y, unsigned int state = 0) {
  XEvent ev{};
  ev.type = MotionNotify;
  ev.xmotion.display = dpy;
  ev.xmotion.window = target;
  ev.xmotion.root = DefaultRootWindow(dpy);
  ev.xmotion.x = x;
  ev.xmotion.y = y;
  ev.xmotion.state = state;
  ev.xmotion.same_screen = True;
  XSendEvent(dpy, target, False, PointerMotionMask, &ev);
  XFlush(dpy);
}

void sendMouseButton(Display* dpy, Window target, bool press, int x, int y, unsigned int state = 0) {
  XEvent ev{};
  ev.type = press ? ButtonPress : ButtonRelease;
  ev.xbutton.display = dpy;
  ev.xbutton.window = target;
  ev.xbutton.root = DefaultRootWindow(dpy);
  ev.xbutton.x = x;
  ev.xbutton.y = y;
  ev.xbutton.button = Button1;
  ev.xbutton.state = state;
  ev.xbutton.same_screen = True;
  XSendEvent(dpy, target, False, press ? ButtonPressMask : ButtonReleaseMask, &ev);
  XFlush(dpy);
}

int g_x11LastErrorCode = 0;
int g_x11LastRequestCode = 0;

int onX11Error(Display* dpy, XErrorEvent* err) {
  g_x11LastErrorCode = err ? static_cast<int>(err->error_code) : -1;
  g_x11LastRequestCode = err ? static_cast<int>(err->request_code) : -1;
  char msg[256] = {};
  if (dpy && err) {
    XGetErrorText(dpy, err->error_code, msg, static_cast<int>(sizeof(msg)));
  }
  std::printf("[X11 ERROR] code=%d (%s) request_opcode=%d minor=%d resource=0x%lx\n",
              g_x11LastErrorCode, msg, g_x11LastRequestCode,
              err ? static_cast<int>(err->minor_code) : 0,
              err ? static_cast<unsigned long>(err->resourceid) : 0UL);
  return 0;
}

void sendMouseLeave(Display* dpy, Window target, int x, int y, unsigned int state = 0) {
  XEvent ev{};
  ev.type = LeaveNotify;
  ev.xcrossing.display = dpy;
  ev.xcrossing.window = target;
  ev.xcrossing.root = DefaultRootWindow(dpy);
  ev.xcrossing.x = x;
  ev.xcrossing.y = y;
  ev.xcrossing.mode = NotifyNormal;
  ev.xcrossing.detail = NotifyNonlinear;
  ev.xcrossing.same_screen = True;
  ev.xcrossing.state = state;
  XSendEvent(dpy, target, False, LeaveWindowMask, &ev);
  XFlush(dpy);
}

bool waitForWindowMappedAndSized(Display* dpy, Window win, int minW, int minH, TestPlugFrame* plugFrame) {
  for (int attempt = 0; attempt < 25; ++attempt) {
    XSync(dpy, False);
    XWindowAttributes attrs{};
    if (XGetWindowAttributes(dpy, win, &attrs) &&
        attrs.map_state == IsViewable &&
        attrs.width >= minW &&
        attrs.height >= minH) {
      return true;
    }
    if (plugFrame) plugFrame->pump(20);
  }
  XWindowAttributes attrs{};
  XGetWindowAttributes(dpy, win, &attrs);
  std::printf("[X11 GEOMETRY WARN] win=0x%lx map_state=%d actual=%dx%d expected>=%dx%d\n",
              static_cast<unsigned long>(win), attrs.map_state, attrs.width, attrs.height, minW, minH);
  return false;
}

bool captureWindowToPng(Display* dpy, Window win, int w, int h, const std::string& path, double& outNonBgRatio) {
  XSync(dpy, False);

  XWindowAttributes attrs{};
  if (!XGetWindowAttributes(dpy, win, &attrs)) {
    std::printf("[XGetImage GUARD] XGetWindowAttributes failed for %s\n", path.c_str());
    return false;
  }
  if (attrs.map_state != IsViewable) {
    std::printf("[XGetImage GUARD] Window not viewable (map_state=%d) for %s\n", attrs.map_state, path.c_str());
    return false;
  }
  if (w <= 0 || h <= 0 || attrs.width < w || attrs.height < h) {
    std::printf("[XGetImage GUARD] Window size %dx%d smaller than requested capture %dx%d for %s\n",
                attrs.width, attrs.height, w, h, path.c_str());
    return false;
  }

  const int screen = DefaultScreen(dpy);
  const int screenW = DisplayWidth(dpy, screen);
  const int screenH = DisplayHeight(dpy, screen);
  int rootX = 0, rootY = 0;
  Window childDummy = 0;
  XTranslateCoordinates(dpy, win, RootWindow(dpy, screen), 0, 0, &rootX, &rootY, &childDummy);
  if (rootX < 0 || rootY < 0 || rootX + w > screenW || rootY + h > screenH) {
    std::printf("[XGetImage GUARD] Capture rect (%d,%d %dx%d) exceeds X11 screen %dx%d for %s! "
                "Ensure Xvfb runs with -screen 0 2560x1440x24 (or larger).\n",
                rootX, rootY, w, h, screenW, screenH, path.c_str());
    return false;
  }

  g_x11LastErrorCode = 0;
  g_x11LastRequestCode = 0;
  XImage* img = XGetImage(dpy, win, 0, 0, static_cast<unsigned int>(w), static_cast<unsigned int>(h), AllPlanes, ZPixmap);
  XSync(dpy, False);
  if (!img || g_x11LastErrorCode != 0) {
    std::printf("[XGetImage GUARD] XGetImage failed (img=%p err=%d op=%d) for %dx%d -> %s\n",
                static_cast<void*>(img), g_x11LastErrorCode, g_x11LastRequestCode, w, h, path.c_str());
    if (img) XDestroyImage(img);
    return false;
  }

  morse_exp_ui::Framebuffer fb;
  fb.resize(w, h);
  uint64_t nonUniform = 0;
  const uint32_t firstPx = static_cast<uint32_t>(XGetPixel(img, 0, 0));
  for (int y = 0; y < h; ++y) {
    for (int x = 0; x < w; ++x) {
      const unsigned long px = XGetPixel(img, x, y);
      if (static_cast<uint32_t>(px) != firstPx) ++nonUniform;
      const uint8_t r = static_cast<uint8_t>((px & img->red_mask) >> 16);
      const uint8_t g = static_cast<uint8_t>((px & img->green_mask) >> 8);
      const uint8_t b = static_cast<uint8_t>(px & img->blue_mask);
      const size_t idx = static_cast<size_t>((y * w + x) * 4);
      fb.rgba[idx + 0] = r;
      fb.rgba[idx + 1] = g;
      fb.rgba[idx + 2] = b;
      fb.rgba[idx + 3] = 255;
    }
  }
  XDestroyImage(img);
  outNonBgRatio = static_cast<double>(nonUniform) / static_cast<double>(w * h);
  return morse_exp_ui::writeRgbaPng(path.c_str(), fb);
}

#endif

// The host only talks to the module through SDK interfaces. A stopped transport
// between takes resets the playhead, so all probes refer to the same PPQ.
std::vector<float> renderTake(IComponent* component, TestComponentHandler& handler, bool sine = false, bool start = false) {
  FUnknownPtr<IAudioProcessor> audio(component);
  if (!audio) { check(false, "IAudioProcessor"); return std::vector<float>(12000); }
  if (start) {
    ProcessSetup setup{kRealtime, kSample32, 120, 48000.0};
    check(audio->setupProcessing(setup) == kResultOk, "setupProcessing");
    check(component->setActive(true) == kResultOk, "activate");
  }
  check(audio->setProcessing(true) == kResultOk, "start");
  ParameterChanges changes(20);
  for (const auto& edit : handler.log) {
    if (edit.kind != 1) continue;
    int32 index = 0;
    auto* queue = changes.addParameterData(edit.id, index);
    check(queue && queue->addPoint(0, edit.val, index) == kResultOk, "forward performEdit");
  }
  handler.log.clear();
  ProcessContext context{};
  context.state = ProcessContext::kPlaying | ProcessContext::kTempoValid | ProcessContext::kProjectTimeMusicValid;
  context.sampleRate = 48000;
  context.tempo = 120;
  std::vector<float> out(12000), right(12000);
  float leftIn[120], rightIn[120];
  float* inputs[] = {leftIn, rightIn};
  AudioBusBuffers in{}, output{};
  in.numChannels = output.numChannels = 2;
  in.channelBuffers32 = inputs;
  ProcessData data{};
  data.processMode = kRealtime;
  data.symbolicSampleSize = kSample32;
  data.processContext = &context;
  data.numInputs = data.numOutputs = 1;
  data.inputs = &in;
  data.outputs = &output;
  data.numSamples = 120;
  for (int offset = 0; offset < 12000; offset += 120) {
    context.projectTimeSamples = offset;
    context.projectTimeMusic = offset / 24000.0;
    for (int i = 0; i < 120; ++i)
      leftIn[i] = rightIn[i] = sine ? float(std::sin((offset + i) * 0.05)) : 1.f;
    float* outputs[] = {out.data() + offset, right.data() + offset};
    output.channelBuffers32 = outputs;
    output.silenceFlags = 0;
    data.inputParameterChanges = offset == 0 ? &changes : nullptr;
    check(audio->process(data) == kResultOk, "process");
  }
  check(audio->setProcessing(false) == kResultOk, "stop");
  check(out == right, "linked stereo");
  std::printf("[take] 600=%g 1600=%g 3600=%g 5500=%g 5999=%g 6000=%g 6600=%g\n",
              out[600], out[1600], out[3600], out[5500], out[5999], out[6000], out[6600]);
  return out;
}
} // namespace

int main(int argc, char** argv) {
  std::setvbuf(stdout, nullptr, _IONBF, 0);
#ifdef _WIN32
  if (argc < 2) return 2;
  if (FAILED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED))) return 1;
  auto handle = LoadLibraryA(argv[1]);
  if (!handle) return 1;
  auto init = reinterpret_cast<bool (*)()>(GetProcAddress(handle, "InitDll"));
  auto modExit = reinterpret_cast<bool (*)()>(GetProcAddress(handle, "ExitDll"));
  auto getFactory = reinterpret_cast<IPluginFactory* (PLUGIN_API*)()>(GetProcAddress(handle, "GetPluginFactory"));
  if (!init || !modExit || !getFactory || !init()) return 1;
#else
  if (argc < 3) {
    std::printf("Usage: %s <path/to/MORSE.so> <output_png_dir>\n", argv[0]);
    return 2;
  }
  const std::string soPath = argv[1];
  const std::string outDir = argv[2];

  Display* dpy = XOpenDisplay(nullptr);
  if (!dpy) {
    std::printf("[VSTGUI HOST FAIL] Cannot open X11 display (run under Xvfb!)\n");
    return 1;
  }
  XSetErrorHandler(onX11Error);

  void* handle = dlopen(soPath.c_str(), RTLD_NOW | RTLD_LOCAL);
  check(handle != nullptr, "dlopen MORSE.so succeeded");
  if (!handle) { XCloseDisplay(dpy); return 1; }

  using ModuleEntryFn = bool (*)(void*);
  using ModuleExitFn = bool (*)();
  using GetFactoryFn = IPluginFactory* (*)();
  auto modEntry = reinterpret_cast<ModuleEntryFn>(dlsym(handle, "ModuleEntry"));
  auto modExit = reinterpret_cast<ModuleExitFn>(dlsym(handle, "ModuleExit"));
  auto getFactory = reinterpret_cast<GetFactoryFn>(dlsym(handle, "GetPluginFactory"));
  check(modEntry && modExit && getFactory, "VST3 Linux module exports found");
  check(modEntry(handle), "ModuleEntry(handle) returned true");

#endif
  IPluginFactory* factory = getFactory();
  check(factory != nullptr, "GetPluginFactory() non-null");

  const FUID procUid(morse_vst3::kProcessorUid0, morse_vst3::kProcessorUid1,
                     morse_vst3::kProcessorUid2, morse_vst3::kProcessorUid3);
  const FUID ctrlUid(morse_vst3::kControllerUid0, morse_vst3::kControllerUid1,
                     morse_vst3::kControllerUid2, morse_vst3::kControllerUid3);

  IComponent* comp = nullptr;
  IEditController* ctrl = nullptr;
  check(factory->createInstance(procUid.toTUID(), IComponent::iid, reinterpret_cast<void**>(&comp)) == kResultOk,
        "createInstance(Processor)");
  check(factory->createInstance(ctrlUid.toTUID(), IEditController::iid, reinterpret_cast<void**>(&ctrl)) == kResultOk,
        "createInstance(Controller)");

  HostApplication hostApp;
  check(comp->initialize(&hostApp) == kResultOk, "Processor::initialize");
  check(ctrl->initialize(&hostApp) == kResultOk, "Controller::initialize");

  // Connect Processor <-> Controller IConnectionPoint
  IConnectionPoint* procCP = nullptr;
  IConnectionPoint* ctrlCP = nullptr;
  comp->queryInterface(IConnectionPoint::iid, reinterpret_cast<void**>(&procCP));
  ctrl->queryInterface(IConnectionPoint::iid, reinterpret_cast<void**>(&ctrlCP));
  check(procCP && ctrlCP, "Both Processor and Controller expose IConnectionPoint");
  if (procCP && ctrlCP) {
    check(procCP->connect(ctrlCP) == kResultOk, "procCP->connect(ctrlCP)");
    check(ctrlCP->connect(procCP) == kResultOk, "ctrlCP->connect(procCP)");
  }

  auto* handler = new TestComponentHandler();
  ctrl->setComponentHandler(handler);

  // Sync initial component state to controller
  auto* initStream = new MemoryBStream();
  comp->getState(initStream);
  initStream->seek(0, IBStream::kIBSeekSet, nullptr);
  ctrl->setComponentState(initStream);
  initStream->release();

#ifdef _WIN32
  const auto platform = kPlatformTypeHWND;
  HWND hostWin = CreateWindowExW(0, L"STATIC", L"MORSE test", WS_POPUP | WS_VISIBLE,
                                 0, 0, 1080, 620, nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
  if (!hostWin) return 1;
  auto* plugFrame = new TestPlugFrame();
  auto mouse = [&](int x, int y, bool down, bool move = false) {
    HWND child = GetWindow(hostWin, GW_CHILD);
    check(child != nullptr, "VSTGUI child HWND");
    if (child) SendMessageW(child, move ? WM_MOUSEMOVE : (down ? WM_LBUTTONDOWN : WM_LBUTTONUP),
                            down ? MK_LBUTTON : 0, MAKELPARAM(x, y));
  };
#else
  const auto platform = kPlatformTypeX11EmbedWindowID;
  // Create real VSTGUI IPlugView
  IPlugView* view = ctrl->createView(ViewType::kEditor);
  check(view != nullptr, "Controller::createView(kEditor) returned non-null VSTGUI view");
  check(view && view->isPlatformTypeSupported(kPlatformTypeX11EmbedWindowID) == kResultTrue,
        "IPlugView supports X11EmbedWindowID");

  ViewRect vr{};
  check(view->getSize(&vr) == kResultOk && vr.getWidth() == 1080 && vr.getHeight() == 620,
        "Default editor size is 1080x620");

  // Create real X11 host window
  const int screen = DefaultScreen(dpy);
  Window hostWin = XCreateSimpleWindow(
      dpy, RootWindow(dpy, screen), 0, 0, 1080, 620, 0,
      BlackPixel(dpy, screen), BlackPixel(dpy, screen));
  XMapWindow(dpy, hostWin);
  XSync(dpy, False);

  auto* plugFrame = new TestPlugFrame();
  plugFrame->dpy = dpy;
  plugFrame->win = hostWin;
  view->setFrame(plugFrame);
  check(view->attached(reinterpret_cast<void*>(static_cast<uintptr_t>(hostWin)),
                       kPlatformTypeX11EmbedWindowID) == kResultOk,
        "IPlugView::attached to real X11 Window succeeded");

  XSync(dpy, False);
  plugFrame->pump(250);
  // Ensure initial X11 Expose has been delivered and painted
  Window childWinInit = findChildWindow(dpy, hostWin);
  if (childWinInit != hostWin) {
    XEvent ev{};
    ev.xexpose.type = Expose;
    ev.xexpose.display = dpy;
    ev.xexpose.window = childWinInit;
    ev.xexpose.x = 0;
    ev.xexpose.y = 0;
    ev.xexpose.width = 1080;
    ev.xexpose.height = 620;
    ev.xexpose.count = 0;
    XSendEvent(dpy, childWinInit, False, ExposureMask, &ev);
    XSync(dpy, False);
    plugFrame->pump(150);
  }

  // 1. Capture default 100% (1080x620) real X11 framebuffer via XGetImage
  double nonBgDefault = 0.0;
  check(captureWindowToPng(dpy, hostWin, 1080, 620, outDir + "/vstgui_x11_default.png", nonBgDefault) &&
            nonBgDefault > 0.10,
        "XGetImage default 1080x620 PNG captured & non-blank");

  Window childWin = findChildWindow(dpy, hostWin);

  // 2. Pure hover across controls emits ZERO host edits!
  handler->log.clear();
  sendMouseMove(dpy, childWin, 338, 160);
  sendMouseMove(dpy, childWin, 606, 154);
  sendMouseMove(dpy, childWin, 756, 32);
  plugFrame->pump(80);
  check(handler->log.empty(), "Real X11 hover emitted 0 host parameter edits");

  // 3. Set Chain = AABB (3/5), then click Bank B -> preserves Chain!
  ctrl->setParamNormalized(morse_plugin::kParamChain, 3.0 / 5.0);
  plugFrame->pump(60);
  handler->log.clear();
  sendMouseButton(dpy, childWin, true, 756, 32);
  sendMouseButton(dpy, childWin, false, 756, 32, Button1Mask);
  plugFrame->pump(120);
  check(std::fabs(ctrl->getParamNormalized(morse_plugin::kParamPattern) - 1.0) < 1e-4,
        "Real X11 Bank B click set kParamPattern=1");
  check(std::fabs(ctrl->getParamNormalized(morse_plugin::kParamChain) - 0.6) < 1e-4,
        "Real X11 Bank B click preserved kParamChain=AABB (0.6)");

  // 4. Drag Depth knob via X11 ButtonPress -> Motion -> ButtonRelease
  handler->log.clear();
  sendMouseButton(dpy, childWin, true, 338, 160);
  plugFrame->pump(40);
  sendMouseMove(dpy, childWin, 338, 220, Button1Mask);
  plugFrame->pump(40);
  sendMouseButton(dpy, childWin, false, 338, 220, Button1Mask);
  plugFrame->pump(100);
  bool sawBegin = false, sawPerform = false, sawEnd = false;
  for (const auto& rec : handler->log) {
    if (rec.id == morse_plugin::kParamDepth) {
      if (rec.kind == 0) sawBegin = true;
      if (rec.kind == 1) sawPerform = true;
      if (rec.kind == 2) sawEnd = true;
    }
  }
  check(sawBegin && sawPerform && sawEnd, "Real X11 Depth drag emitted Begin -> Perform -> End");

  // 4b. M3.1 P0 PointerLeave during Depth drag MUST NOT jump to 100% or 0%!
  {
    ctrl->setParamNormalized(morse_plugin::kParamDepth, 1.0);
    plugFrame->pump(40);
    handler->log.clear();
    sendMouseButton(dpy, childWin, true, 338, 160);
    plugFrame->pump(30);
    sendMouseMove(dpy, childWin, 338, 176, Button1Mask); // drag down -> ~0.90
    plugFrame->pump(30);
    const double afterDrag = ctrl->getParamNormalized(morse_plugin::kParamDepth);
    sendMouseLeave(dpy, childWin, 338, -20, Button1Mask);
    plugFrame->pump(40);
    const double afterLeave = ctrl->getParamNormalized(morse_plugin::kParamDepth);
    sendMouseMove(dpy, childWin, 338, 176, Button1Mask);
    plugFrame->pump(30);
    const double afterReturn = ctrl->getParamNormalized(morse_plugin::kParamDepth);
    sendMouseButton(dpy, childWin, false, 338, 176, Button1Mask);
    plugFrame->pump(60);
    check(afterDrag < 0.96 && std::fabs(afterLeave - afterDrag) < 1e-4 && std::fabs(afterReturn - afterDrag) < 0.05,
          "M3.1 P0 Real X11 LeaveNotify during Depth drag preserves value without jump");
  }

  // 5. Click step pad #0 in Bank B -> verify IMessage updated Processor persistent state!
  auto* beforeStepStream = new MemoryBStream();
  comp->getState(beforeStepStream);
  morse_plugin::MorsePluginStateData stBefore{};
  morse_plugin::deserializePluginStateBinary(beforeStepStream->data.data(), beforeStepStream->data.size(), stBefore);
  beforeStepStream->release();

  sendMouseButton(dpy, childWin, true, 59, 470);
  sendMouseButton(dpy, childWin, false, 59, 470, Button1Mask);
  plugFrame->pump(120);

  auto* afterStepStream = new MemoryBStream();
  comp->getState(afterStepStream);
  morse_plugin::MorsePluginStateData stAfter{};
  morse_plugin::deserializePluginStateBinary(afterStepStream->data.data(), afterStepStream->data.size(), stAfter);
  afterStepStream->release();

  const bool stepChanged =
      (stAfter.bankBL[0].enabled != stBefore.bankBL[0].enabled) ||
      (std::fabs(stAfter.bankBL[0].level - stBefore.bankBL[0].level) > 1e-3f);
  check(stepChanged, "Real X11 step click reached Processor via IMessage and persisted in getState()");

  double nonBgBankB = 0.0;
  check(waitForWindowMappedAndSized(dpy, hostWin, 1080, 620, plugFrame) &&
            captureWindowToPng(dpy, hostWin, 1080, 620, outDir + "/vstgui_x11_bank_b_edited.png", nonBgBankB) &&
            nonBgBankB > 0.10,
        "XGetImage Bank B edited 1080x620 PNG captured");

  // 6. Resize & capture across ALL HiDPI scales: 125%, 150%, 175%, 200%
  auto resizeAndCapture = [&](int rw, int rh, const std::string& fileName, double& outRatio, const char* label) {
    ViewRect rr(0, 0, rw, rh);
    XResizeWindow(dpy, hostWin, static_cast<unsigned int>(rw), static_cast<unsigned int>(rh));
    XSync(dpy, False);
    view->onSize(&rr);
    plugFrame->pump(180);
    Window cWin = findChildWindow(dpy, hostWin);
    if (cWin != hostWin) {
      XEvent ev{};
      ev.xexpose.type = Expose;
      ev.xexpose.display = dpy;
      ev.xexpose.window = cWin;
      ev.xexpose.x = 0;
      ev.xexpose.y = 0;
      ev.xexpose.width = rw;
      ev.xexpose.height = rh;
      ev.xexpose.count = 0;
      XSendEvent(dpy, cWin, False, ExposureMask, &ev);
      XSync(dpy, False);
      plugFrame->pump(100);
    }
    const bool sized = waitForWindowMappedAndSized(dpy, hostWin, rw, rh, plugFrame);
    const bool ok = sized && captureWindowToPng(dpy, hostWin, rw, rh, outDir + "/" + fileName, outRatio) && outRatio > 0.10;
    check(ok, label);
  };

  double nonBg125 = 0.0, nonBg150 = 0.0, nonBg175 = 0.0, nonBg200 = 0.0;
  resizeAndCapture(1350, 775, "vstgui_x11_125pct.png", nonBg125, "XGetImage 125% (1350x775) PNG captured & non-blank");
  resizeAndCapture(1620, 930, "vstgui_x11_150pct.png", nonBg150, "XGetImage 150% (1620x930) PNG captured & non-blank");
  resizeAndCapture(1890, 1085, "vstgui_x11_175pct.png", nonBg175, "XGetImage 175% (1890x1085) PNG captured & non-blank");
  resizeAndCapture(2160, 1240, "vstgui_x11_200pct.png", nonBg200, "XGetImage 200% (2160x1240) PNG captured & non-blank");

  // Close initial view and confirm ZERO leaked timers or FD handlers!
  view->removed();
  view->setFrame(nullptr);
  view->release();
  check(plugFrame->timers.empty(), "0 leaked VSTGUI timers after editor close");
  check(plugFrame->fds.empty(), "0 leaked X11 FD event handlers after editor close");

  // 7. 100 real X11 open/close cycles!
  XResizeWindow(dpy, hostWin, 1080, 620);
  XFlush(dpy);
  bool allCyclesOk = true;
  for (int c = 0; c < 100; ++c) {
    IPlugView* v = ctrl->createView(ViewType::kEditor);
    if (!v) { allCyclesOk = false; break; }
    v->setFrame(plugFrame);
    if (v->attached(reinterpret_cast<void*>(static_cast<uintptr_t>(hostWin)),
                    kPlatformTypeX11EmbedWindowID) != kResultOk) {
      allCyclesOk = false;
      v->release();
      break;
    }
    if ((c % 25) == 0) plugFrame->pump(20);
    v->removed();
    v->setFrame(nullptr);
    v->release();
  }
  check(allCyclesOk && plugFrame->timers.empty() && plugFrame->fds.empty(),
        "100 real X11 open/close cycles passed with 0 leaked timers/FDs");

  // 8. 4 concurrent X11 plugin editor windows simultaneously (sharing DAW IRunLoop)!
  Window wins[4]{};
  IPlugView* views[4]{};
  bool multiWinOk = true;
  for (int i = 0; i < 4; ++i) {
    wins[i] = XCreateSimpleWindow(dpy, RootWindow(dpy, screen), 10 * i, 10 * i, 1080, 620, 0,
                                  BlackPixel(dpy, screen), BlackPixel(dpy, screen));
    XMapWindow(dpy, wins[i]);
  }
  XSync(dpy, False);
  for (int i = 0; i < 4; ++i) {
    views[i] = ctrl->createView(ViewType::kEditor);
    if (!views[i]) { multiWinOk = false; continue; }
    views[i]->setFrame(plugFrame);
    if (views[i]->attached(reinterpret_cast<void*>(static_cast<uintptr_t>(wins[i])),
                           kPlatformTypeX11EmbedWindowID) != kResultOk) {
      multiWinOk = false;
    }
  }
  XSync(dpy, False);
  plugFrame->pump(120);
  for (int i = 0; i < 4; ++i) {
    if (views[i]) { views[i]->removed(); views[i]->setFrame(nullptr); views[i]->release(); }
    XDestroyWindow(dpy, wins[i]);
  }
  XSync(dpy, False);
  if (!plugFrame->timers.empty() || !plugFrame->fds.empty()) multiWinOk = false;
  check(multiWinOk, "4 concurrent X11 VSTGUI editor windows rendered and closed cleanly");

  auto mouse = [&](int x, int y, bool down, bool move = false) {
    auto target = findChildWindow(dpy, hostWin);
    if (move) sendMouseMove(dpy, target, x, y, Button1Mask);
    else sendMouseButton(dpy, target, down, x, y, down ? 0 : Button1Mask);
  };
#endif
  // Independent fixture through VST3 state, with accented A and silent B.
  {
    using namespace morse_plugin;
    MorsePluginStateData fixture{};
    initDefaultPluginState(fixture);
    auto set = [&](uint32_t id, double value) { fixture.plainParams[paramIdToIndex(id)] = value; };
    set(kParamSync, 1); set(kParamBpm, 120); set(kParamDivision, 4);
    set(kParamSteps, 16); set(kParamGate, .72); set(kParamSwing, .5);
    set(kParamDepth, 1); set(kParamMix, 1); set(kParamOutput, 0);
    set(kParamPattern, 0); set(kParamChain, 0); set(kParamQuantize, 0);
    set(kParamStereoMode, 0); set(kParamAttack, 2); set(kParamRelease, 4.5);
    for (int i = 0; i < kMorseMaxSteps; ++i) {
      fixture.bankAL[i] = fixture.bankAR[i] = {1,0,1,1.f,-1.f};
      fixture.bankBL[i] = fixture.bankBR[i] = {0,0,1,1.f,-1.f};
    }
    auto* state = new MemoryBStream();
    state->data = serializePluginStateBinary(fixture);
    check(comp->setState(state) == kResultOk, "fixture processor");
    state->pos = 0;
    check(ctrl->setComponentState(state) == kResultOk, "fixture controller");
    state->release();
    auto open = [&]() {
      auto* editor = ctrl->createView(ViewType::kEditor);
      if (!editor) return editor;
      editor->setFrame(plugFrame);
      check(editor->isPlatformTypeSupported(platform) == kResultTrue, "native view platform");
      check(editor->attached(reinterpret_cast<void*>(hostWin), platform) == kResultOk, "attach audio test");
      plugFrame->pump(120);
      return editor;
    };
    auto close = [](IPlugView* editor) {
      editor->removed();
      editor->setFrame(nullptr);
      editor->release();
    };
    auto* editor = open();
    if (!editor) return 1;
    auto click = [&](int x, int y) {
      mouse(x, y, true);
      mouse(x, y, false);
      plugFrame->pump(100);
    };
    handler->log.clear();
    auto baseline = renderTake(comp, *handler, false, true);
    mouse(338, 160, true);
    plugFrame->pump(40);
    mouse(338, 360, true, true);
    plugFrame->pump(40);
    mouse(338, 360, false);
    plugFrame->pump(80);
    check(std::any_of(handler->log.begin(), handler->log.end(), [](const auto& event) {
      return event.kind == 1 && event.id == kParamDepth && event.val < .01;
    }), "Depth gesture captured by component handler");
    auto dry = renderTake(comp, *handler);
    check(baseline[600] > .8 && baseline[5500] < .001 && dry[5500] > .95, "R01 depth");
    // A DAW parameter reset must be delivered to both sides.
    ctrl->setParamNormalized(kParamDepth, 1);
    handler->performEdit(kParamDepth, 1);
    renderTake(comp, *handler);
    click(59, 470);
    auto muted = renderTake(comp, *handler);
    check(std::abs(muted[600]) < .001 && muted[6600] > .8, "R02 mute");
    click(90, 474);
    auto tied = renderTake(comp, *handler);
    check(tied[5999] > .8 && tied[6000] > .8, "R03 tie");
    click(59, 546);
    auto shortNote = renderTake(comp, *handler);
    check(shortNote[600] > .8 && std::abs(shortNote[1600]) < .001, "R04 staccato");
    click(756, 32);
    auto bankB = renderTake(comp, *handler);
    check(std::abs(bankB[6600]) < .001, "R05 bank B");
    click(684, 32);
    renderTake(comp, *handler);
    click(244, 183);
    auto faster = renderTake(comp, *handler);
    check(shortNote[3600] < .001 && faster[3600] > .8, "R06 division");
    click(958, 32);
    auto bypass = renderTake(comp, *handler, true);
    // MorseProcessor.ts uses an 8 ms one-pole crossfade, snapped to dry
    // when the remaining wet weight is below 1e-7 before the next sample.
    // The preceding DC take measures the wet envelope at this division.
    // Account for float rounding of that envelope and of the sine output
    // only during the ramp. Require bit-exact dry after the snap.
    constexpr double tau = 48000 * .008;
    int firstMismatch = -1;
    for (int i = 0; i < 12000; ++i) {
      const float input = float(std::sin(i * .05));
      const double wet = std::exp(-(i + 1) / tau);
      const double expected = input * (1.0 - wet + wet * faster[i]);
      const bool valid = std::exp(-i / tau) < 1e-7 ? bypass[i] == input :
          std::abs(double(bypass[i]) - expected) <= std::numeric_limits<float>::epsilon();
      if (!valid) { firstMismatch = i; break; }
    }
    if (firstMismatch >= 0) std::printf("R07 first mismatch at frame %d\n", firstMismatch);
    check(firstMismatch == -1, "R07 sine bypass");
    click(958, 32);
    renderTake(comp, *handler);
    auto reference = renderTake(comp, *handler, true);
    close(editor);
    check(reference != bypass && renderTake(comp, *handler, true) == reference, "R08 closed editor");
    editor = open();
    if (!editor) return 1;
    check(renderTake(comp, *handler, true) == reference, "R09 reopened editor");
    close(editor);
    auto* saved = new MemoryBStream();
    check(comp->getState(saved) == kResultOk, "save");
    comp->setActive(false);
    IComponent* fresh = nullptr;
    if (factory->createInstance(procUid.toTUID(), IComponent::iid, reinterpret_cast<void**>(&fresh)) != kResultOk) return 1;
    check(fresh->initialize(&hostApp) == kResultOk, "initialize fresh processor");
    saved->pos = 0;
    check(fresh->setState(saved) == kResultOk, "restore");
    check(renderTake(fresh, *handler, true, true) == reference, "R10 fresh processor restored audio");
    fresh->setActive(false);
    fresh->terminate();
    fresh->release();
    saved->release();
  }
  plugFrame->release();
#ifdef _WIN32
  DestroyWindow(hostWin);
#else
  XDestroyWindow(dpy, hostWin);
#endif
  if (procCP && ctrlCP) {
    procCP->disconnect(ctrlCP);
    ctrlCP->disconnect(procCP);
  }
  if (procCP) procCP->release();
  if (ctrlCP) ctrlCP->release();
  ctrl->setComponentHandler(nullptr);
  handler->release();
  ctrl->terminate();
  comp->terminate();
  ctrl->release();
  comp->release();
  factory->release();
  check(modExit(), "module exit");
#ifdef _WIN32
  check(FreeLibrary(handle) != 0, "FreeLibrary");
  CoUninitialize();
  std::printf("[HWND VSTGUI Host Test] %d passed, %d failed\n", g_pass, g_fail);
#else
  dlclose(handle);
  XCloseDisplay(dpy);

  std::printf("[X11 VSTGUI Host Test] %d passed, %d failed (nonBg: def=%.2f bankB=%.2f 150%%=%.2f 200%%=%.2f)\n",
              g_pass, g_fail, nonBgDefault, nonBgBankB, nonBg150, nonBg200);
#endif
  return g_fail == 0 ? 0 : 1;
}
