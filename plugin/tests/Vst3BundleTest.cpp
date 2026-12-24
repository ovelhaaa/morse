#include "MorseFactoryPresets.h"
#include "MorseParameterDefinitions.h"
#include "MorsePluginEngine.h"
#include "MorseVersion.h"

#include "pluginterfaces/base/funknown.h"
#include "pluginterfaces/base/ibstream.h"
#include "pluginterfaces/base/ipluginbase.h"
#include "pluginterfaces/base/ustring.h"
#include "pluginterfaces/vst/ivstaudioprocessor.h"
#include "pluginterfaces/vst/ivstcomponent.h"
#include "pluginterfaces/vst/ivsteditcontroller.h"
#include "pluginterfaces/vst/ivstmidilearn.h"
#include "pluginterfaces/vst/ivstparameterchanges.h"
#include "pluginterfaces/vst/ivstprocesscontext.h"
#include "pluginterfaces/vst/ivstunits.h"

#include <cmath>
#include <cstdint>
#include "pluginterfaces/vst/ivstmessage.h"
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <dlfcn.h>
#endif

namespace {

using namespace Steinberg;
using namespace Steinberg::Vst;

// Minimal in-memory IBStream with configurable max chunk size (tests partial reads/writes!)
class TestMemoryStream : public IBStream {
public:
  explicit TestMemoryStream(int32 maxChunk = 4096) : maxChunk_(maxChunk) {}

  tresult PLUGIN_API queryInterface(const TUID _iid, void** obj) override {
    if (FUnknownPrivate::iidEqual(_iid, IBStream::iid) ||
        FUnknownPrivate::iidEqual(_iid, FUnknown::iid)) {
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
    if (!buffer || numBytes < 0) return kInvalidArgument;
    const size_t avail = pos_ < data_.size() ? (data_.size() - pos_) : 0;
    const size_t cap = std::min<size_t>(avail, std::min<size_t>(static_cast<size_t>(numBytes), static_cast<size_t>(maxChunk_)));
    if (cap > 0) {
      std::memcpy(buffer, data_.data() + pos_, cap);
      pos_ += cap;
    }
    if (numBytesRead) *numBytesRead = static_cast<int32>(cap);
    return kResultOk;
  }

  tresult PLUGIN_API write(void* buffer, int32 numBytes, int32* numBytesWritten) override {
    if (!buffer || numBytes < 0) return kInvalidArgument;
    const size_t toWrite = std::min<size_t>(static_cast<size_t>(numBytes), static_cast<size_t>(maxChunk_));
    const auto* bytes = static_cast<const uint8_t*>(buffer);
    if (pos_ + toWrite > data_.size()) {
      data_.resize(pos_ + toWrite);
    }
    std::memcpy(data_.data() + pos_, bytes, toWrite);
    pos_ += toWrite;
    if (numBytesWritten) *numBytesWritten = static_cast<int32>(toWrite);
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
    if (!pos) return kInvalidArgument;
    *pos = static_cast<int64>(pos_);
    return kResultOk;
  }

  void rewind() { pos_ = 0; }
  std::vector<uint8_t>& bytes() { return data_; }

private:
  uint32 refCount_ = 1;
  int32 maxChunk_ = 4096;
  size_t pos_ = 0;
  std::vector<uint8_t> data_{};
};

class SingleParamQueue : public IParamValueQueue {
public:
  struct Point {
    int32 offset;
    ParamValue value;
  };
  explicit SingleParamQueue(ParamID id) : id_(id) {}

  tresult PLUGIN_API queryInterface(const TUID _iid, void** obj) override {
    if (FUnknownPrivate::iidEqual(_iid, IParamValueQueue::iid) ||
        FUnknownPrivate::iidEqual(_iid, FUnknown::iid)) {
      addRef();
      *obj = this;
      return kResultOk;
    }
    *obj = nullptr;
    return kNoInterface;
  }
  uint32 PLUGIN_API addRef() override { return ++refCount_; }
  uint32 PLUGIN_API release() override { return --refCount_; }

  ParamID PLUGIN_API getParameterId() override { return id_; }
  int32 PLUGIN_API getPointCount() override { return static_cast<int32>(points_.size()); }
  tresult PLUGIN_API getPoint(int32 index, int32& sampleOffset, ParamValue& value) override {
    if (index < 0 || index >= static_cast<int32>(points_.size())) return kInvalidArgument;
    sampleOffset = points_[static_cast<size_t>(index)].offset;
    value = points_[static_cast<size_t>(index)].value;
    return kResultOk;
  }
  tresult PLUGIN_API addPoint(int32 sampleOffset, ParamValue value, int32& index) override {
    index = static_cast<int32>(points_.size());
    points_.push_back({ sampleOffset, value });
    return kResultOk;
  }

private:
  uint32 refCount_ = 1;
  ParamID id_ = 0;
  std::vector<Point> points_{};
};

class TestParamChanges : public IParameterChanges {
public:
  tresult PLUGIN_API queryInterface(const TUID _iid, void** obj) override {
    if (FUnknownPrivate::iidEqual(_iid, IParameterChanges::iid) ||
        FUnknownPrivate::iidEqual(_iid, FUnknown::iid)) {
      addRef();
      *obj = this;
      return kResultOk;
    }
    *obj = nullptr;
    return kNoInterface;
  }
  uint32 PLUGIN_API addRef() override { return ++refCount_; }
  uint32 PLUGIN_API release() override { return --refCount_; }

  int32 PLUGIN_API getParameterCount() override { return static_cast<int32>(queues_.size()); }
  IParamValueQueue* PLUGIN_API getParameterData(int32 index) override {
    if (index < 0 || index >= static_cast<int32>(queues_.size())) return nullptr;
    return &queues_[static_cast<size_t>(index)];
  }
  IParamValueQueue* PLUGIN_API addParameterData(const ParamID& id, int32& index) override {
    index = static_cast<int32>(queues_.size());
    queues_.emplace_back(id);
    return &queues_.back();
  }

private:
  uint32 refCount_ = 1;
  std::vector<SingleParamQueue> queues_{};
};

class TestComponentHandler : public IComponentHandler {
public:
  tresult PLUGIN_API queryInterface(const TUID _iid, void** obj) override {
    if (FUnknownPrivate::iidEqual(_iid, IComponentHandler::iid) ||
        FUnknownPrivate::iidEqual(_iid, FUnknown::iid)) {
      addRef();
      *obj = this;
      return kResultOk;
    }
    *obj = nullptr;
    return kNoInterface;
  }
  uint32 PLUGIN_API addRef() override { return ++refCount_; }
  uint32 PLUGIN_API release() override { return --refCount_; }

  tresult PLUGIN_API beginEdit(ParamID id) override {
    ++beginEditCount;
    lastEditId = id;
    return kResultOk;
  }
  tresult PLUGIN_API performEdit(ParamID id, ParamValue) override {
    ++performEditCount;
    lastEditId = id;
    return kResultOk;
  }
  tresult PLUGIN_API endEdit(ParamID id) override {
    ++endEditCount;
    lastEditId = id;
    return kResultOk;
  }
  tresult PLUGIN_API restartComponent(int32 flags) override {
    ++restartCount;
    lastRestartFlags = flags;
    return kResultOk;
  }

  void resetCounts() {
    beginEditCount = 0;
    performEditCount = 0;
    endEditCount = 0;
    restartCount = 0;
    lastRestartFlags = 0;
  }

  int beginEditCount = 0;
  int performEditCount = 0;
  int endEditCount = 0;
  int restartCount = 0;
  int32 lastRestartFlags = 0;
  ParamID lastEditId = 0;

private:
  uint32 refCount_ = 1;
};

#define CHECK(cond, msg)                                                           \
  do {                                                                             \
    if (!(cond)) {                                                                 \
      std::fprintf(stderr, "[Layer E FAIL] %s (line %d)\n", (msg), __LINE__);      \
      return 1;                                                                    \
    }                                                                              \
  } while (0)

} // namespace

int main(int argc, char** argv) {
  if (argc < 2) {
    std::fprintf(stderr, "Usage: %s <path-to-MORSE.so-or-MORSE.vst3-binary>\n", argv[0]);
    return 2;
  }
  const char* modulePath = argv[1];
  std::printf("[Layer E] Loading real VST3 module: %s\n", modulePath);

#if defined(_WIN32)
  HMODULE handle = LoadLibraryA(modulePath);
  CHECK(handle != nullptr, "LoadLibraryA failed");
  using InitFn = bool (*)();
  using ExitFn = bool (*)();
  using GetFactoryFn = Steinberg::IPluginFactory* (PLUGIN_API*)();
  auto initFn = reinterpret_cast<InitFn>(GetProcAddress(handle, "InitDll"));
  auto exitFn = reinterpret_cast<ExitFn>(GetProcAddress(handle, "ExitDll"));
  auto getFactory = reinterpret_cast<GetFactoryFn>(GetProcAddress(handle, "GetPluginFactory"));
  CHECK(initFn && exitFn && initFn(), "InitDll failed");
#else
  void* handle = dlopen(modulePath, RTLD_NOW | RTLD_LOCAL);
  if (!handle) {
    std::fprintf(stderr, "[Layer E FAIL] dlopen error: %s\n", dlerror());
    return 1;
  }
  using ModuleEntryFn = bool (*)(void*);
  using ModuleExitFn = bool (*)();
  using GetFactoryFn = Steinberg::IPluginFactory* (PLUGIN_API*)();
  auto moduleEntry = reinterpret_cast<ModuleEntryFn>(dlsym(handle, "ModuleEntry"));
  auto moduleExit = reinterpret_cast<ModuleExitFn>(dlsym(handle, "ModuleExit"));
  auto getFactory = reinterpret_cast<GetFactoryFn>(dlsym(handle, "GetPluginFactory"));
  CHECK(moduleEntry != nullptr, "Missing ModuleEntry symbol");
  CHECK(moduleExit != nullptr, "Missing ModuleExit symbol");
  CHECK(moduleEntry(handle), "ModuleEntry returned false");
#endif

  CHECK(getFactory != nullptr, "Missing GetPluginFactory symbol");
  IPluginFactory* factory = getFactory();
  CHECK(factory != nullptr, "GetPluginFactory returned null");

  PFactoryInfo fi{};
  CHECK(factory->getFactoryInfo(&fi) == kResultOk, "getFactoryInfo failed");
  CHECK(std::strcmp(fi.vendor, morse_vst3::kPluginVendor) == 0, "Factory vendor mismatch");
  CHECK(std::strcmp(fi.url, morse_vst3::kPluginUrl) == 0, "Factory URL mismatch");
  CHECK(std::strcmp(fi.email, "") == 0, "Factory email must not contain placeholder");
  CHECK(factory->countClasses() >= 2, "Expected Processor + Controller classes");

  // Verify FUIDs and versions via IPluginFactory2
  IPluginFactory2* factory2 = nullptr;
  CHECK(factory->queryInterface(IPluginFactory2::iid, reinterpret_cast<void**>(&factory2)) == kResultOk,
        "IPluginFactory2 unsupported");
  const FUID procFuid(
      morse_vst3::kProcessorUid0, morse_vst3::kProcessorUid1,
      morse_vst3::kProcessorUid2, morse_vst3::kProcessorUid3);
  const FUID ctrlFuid(
      morse_vst3::kControllerUid0, morse_vst3::kControllerUid1,
      morse_vst3::kControllerUid2, morse_vst3::kControllerUid3);

  bool foundProc = false;
  bool foundCtrl = false;
  for (int32 i = 0; i < factory2->countClasses(); ++i) {
    PClassInfo2 ci{};
    CHECK(factory2->getClassInfo2(i, &ci) == kResultOk, "getClassInfo2 failed");
    if (std::memcmp(ci.cid, procFuid.toTUID(), 16) == 0) {
      CHECK(std::strcmp(ci.version, morse_vst3::kPluginVersion) == 0, "Processor version mismatch");
      foundProc = true;
    } else if (std::memcmp(ci.cid, ctrlFuid.toTUID(), 16) == 0) {
      CHECK(std::strcmp(ci.version, morse_vst3::kPluginVersion) == 0, "Controller version mismatch");
      foundCtrl = true;
    }
  }
  CHECK(foundProc && foundCtrl, "Preserved Processor/Controller FUIDs not found");
  factory2->release();

  // Instantiate Processor & Controller
  IComponent* comp = nullptr;
  CHECK(factory->createInstance(procFuid.toTUID(), IComponent::iid, reinterpret_cast<void**>(&comp)) == kResultOk,
        "createInstance(IComponent) failed");
  CHECK(comp->initialize(nullptr) == kResultOk, "IComponent::initialize failed");

  IAudioProcessor* proc = nullptr;
  CHECK(comp->queryInterface(IAudioProcessor::iid, reinterpret_cast<void**>(&proc)) == kResultOk,
        "queryInterface(IAudioProcessor) failed");

  IProcessContextRequirements* pcr = nullptr;
  CHECK(comp->queryInterface(IProcessContextRequirements::iid, reinterpret_cast<void**>(&pcr)) == kResultOk,
        "queryInterface(IProcessContextRequirements) failed");
  const uint32 reqFlags = pcr->getProcessContextRequirements();
  CHECK((reqFlags & IProcessContextRequirements::kNeedProjectTimeMusic) != 0, "Missing kNeedProjectTimeMusic");
  CHECK((reqFlags & IProcessContextRequirements::kNeedTempo) != 0, "Missing kNeedTempo");
  CHECK((reqFlags & IProcessContextRequirements::kNeedTransportState) != 0, "Missing kNeedTransportState");
  CHECK((reqFlags & IProcessContextRequirements::kNeedCycleMusic) != 0, "Missing kNeedCycleMusic");
  pcr->release();

  CHECK(proc->canProcessSampleSize(kSample32) == kResultTrue, "kSample32 must be supported");
  CHECK(proc->canProcessSampleSize(kSample64) == kResultFalse, "kSample64 must be rejected");
  CHECK(proc->getLatencySamples() == 0, "Latency must be 0");
  CHECK(proc->getTailSamples() == kNoTail, "Tail must be kNoTail");

  SpeakerArrangement stereo = SpeakerArr::kStereo;
  SpeakerArrangement mono = SpeakerArr::kMono;
  CHECK(proc->setBusArrangements(&stereo, 1, &stereo, 1) == kResultOk, "Stereo->Stereo rejected");
  CHECK(proc->setBusArrangements(&mono, 1, &mono, 1) == kResultOk, "Mono->Mono rejected");
  CHECK(proc->setBusArrangements(&mono, 1, &stereo, 1) == kResultOk, "Mono->Stereo rejected");
  CHECK(proc->setBusArrangements(&stereo, 1, &mono, 1) == kResultFalse, "Stereo->Mono must be rejected");
  CHECK(proc->setBusArrangements(&stereo, 1, &stereo, 1) == kResultOk, "Restore Stereo->Stereo failed");

  IEditController* ctrl = nullptr;
  CHECK(factory->createInstance(ctrlFuid.toTUID(), IEditController::iid, reinterpret_cast<void**>(&ctrl)) == kResultOk,
        "createInstance(IEditController) failed");
  CHECK(ctrl->initialize(nullptr) == kResultOk, "IEditController::initialize failed");
  IConnectionPoint *procConnection = nullptr, *cc = nullptr;
  CHECK(comp->queryInterface(IConnectionPoint::iid, reinterpret_cast<void**>(&procConnection)) == kResultOk, "Processor connection");
  CHECK(ctrl->queryInterface(IConnectionPoint::iid, reinterpret_cast<void**>(&cc)) == kResultOk, "Controller connection");
  CHECK(procConnection->connect(cc) == kResultOk && cc->connect(procConnection) == kResultOk, "Bidirectional connection");
  // Verify Event Input bus (MIDI In) is declared for host MIDI CC & Program Change routing
  CHECK(comp->getBusCount(kEvent, kInput) == 1, "Expected 1 MIDI Event Input bus");
  BusInfo evBus{};
  CHECK(comp->getBusInfo(kEvent, kInput, 0, evBus) == kResultOk, "getBusInfo(kEvent, kInput, 0) failed");
  CHECK(evBus.channelCount == 16, "MIDI Event Input bus must support 16 channels");

  // Verify 19 canonical visible parameters + 24 hidden MIDI slot parameters
  const int32 expectedTotalParams =
      morse_plugin::kNumPluginParameters + morse_plugin::kMaxMidiSlots;
  CHECK(ctrl->getParameterCount() == expectedTotalParams,
        "Parameter count must be 19 canonical + 24 hidden MIDI slots");
  int32 visibleCount = 0;
  for (int32 p = 0; p < ctrl->getParameterCount(); ++p) {
    ParameterInfo pi{};
    CHECK(ctrl->getParameterInfo(p, pi) == kResultOk, "getParameterInfo failed");
    if ((pi.flags & ParameterInfo::kIsHidden) == 0) ++visibleCount;
  }
  CHECK(visibleCount == morse_plugin::kNumPluginParameters, "Visible parameter count must remain 19");

  // Verify IUnitInfo ProgramList exposes all 16 factory presets AND connects Event Input Bus 0
  IUnitInfo* unitInfo = nullptr;
  CHECK(ctrl->queryInterface(IUnitInfo::iid, reinterpret_cast<void**>(&unitInfo)) == kResultOk,
        "Controller must implement IUnitInfo");
  CHECK(unitInfo->getProgramListCount() >= 1, "ProgramList missing");
  ProgramListInfo pli{};
  CHECK(unitInfo->getProgramListInfo(0, pli) == kResultOk, "getProgramListInfo failed");
  CHECK(pli.programCount == morse_plugin::kMorseFactoryPresetCount, "ProgramList must have 16 presets");
  UnitID busUnitId = -1;
  CHECK(unitInfo->getUnitByBus(kEvent, kInput, 0, 0, busUnitId) == kResultTrue &&
            busUnitId == kRootUnitId,
        "getUnitByBus(kEvent, kInput, 0, 0) must return kRootUnitId for MIDI Program Change");
  unitInfo->release();

  // Verify IMidiMapping exposes MORSE Performance Default CCs and rejects reserved CC 120..127
  IMidiMapping* midiMap = nullptr;
  CHECK(ctrl->queryInterface(IMidiMapping::iid, reinterpret_cast<void**>(&midiMap)) == kResultOk,
        "Controller must implement IMidiMapping");
  ParamID mappedDepthSlot = 0;
  CHECK(midiMap->getMidiControllerAssignment(0, 0, 11, mappedDepthSlot) == kResultTrue &&
            mappedDepthSlot == morse_plugin::midiSlotIndexToParamId(0),
        "IMidiMapping CC11 must map to MIDI slot 0 (1000)");
  ParamID reservedId = 0;
  CHECK(midiMap->getMidiControllerAssignment(0, 0, 120, reservedId) == kResultFalse,
        "IMidiMapping must reject reserved CC 120");
  midiMap->release();

  // Verify IMidiLearn interface is exposed cleanly
  IMidiLearn* midiLearn = nullptr;
  CHECK(ctrl->queryInterface(IMidiLearn::iid, reinterpret_cast<void**>(&midiLearn)) == kResultOk,
        "Controller must implement IMidiLearn");
  CHECK(midiLearn->onLiveMIDIControllerInput(0, 0, 11) == kResultFalse,
        "Unarmed IMidiLearn must return kResultFalse");
  midiLearn->release();

  // Verify string formatting & string-to-value parsing round-trip
  String128 strBuf{};
  CHECK(ctrl->getParamStringByValue(morse_plugin::kParamDivision,
                                    morse_plugin::plainToNormalized(morse_plugin::kParamDivision, 8.0),
                                    strBuf) == kResultOk,
        "getParamStringByValue(Division) failed");
  char ascii[128]{};
  UString(strBuf, 128).toAscii(ascii, sizeof(ascii));
  CHECK(std::strcmp(ascii, "1/8T") == 0, "Expected 1/8T string");

  ParamValue parsedNorm = -1.0;
  CHECK(ctrl->getParamValueByString(morse_plugin::kParamDivision, strBuf, parsedNorm) == kResultOk,
        "getParamValueByString(1/8T) failed");
  CHECK(std::fabs(morse_plugin::normalizedToPlain(morse_plugin::kParamDivision, parsedNorm) - 8.0) < 1e-6,
        "Parsed 1/8T plain mismatch");

  // Audio processing parity: loaded MORSE.vst3 vs direct MorsePluginEngine
  ProcessSetup setup{};
  setup.processMode = kRealtime;
  setup.symbolicSampleSize = kSample32;
  setup.maxSamplesPerBlock = 128;
  setup.sampleRate = 48000.0;
  CHECK(proc->setupProcessing(setup) == kResultOk, "setupProcessing failed");
  CHECK(comp->setActive(true) == kResultOk, "setActive(true) failed");
  CHECK(proc->setProcessing(true) == kResultOk, "setProcessing(true) failed");

  morse_plugin::MorsePluginEngine refEngine;
  CHECK(refEngine.prepare(48000.0, 128), "refEngine.prepare failed");

  constexpr int32 kFrames = 128;
  std::vector<float> inL(kFrames), inR(kFrames), outL(kFrames), outR(kFrames);
  std::vector<float> refL(kFrames), refR(kFrames);
  for (int32 i = 0; i < kFrames; ++i) {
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
  pc.tempo = 128.0;
  pc.projectTimeMusic = 0.0;
  pc.projectTimeSamples = 0;

  morse_plugin::MorseHostContext refCtx{};
  refCtx.valid = true;
  refCtx.isPlaying = true;
  refCtx.hasTempo = true;
  refCtx.tempoBpm = 128.0;
  refCtx.hasPpq = true;
  refCtx.ppqPosition = 0.0;
  refCtx.hasProjectTimeSamples = true;
  refCtx.projectTimeSamples = 0;

  TestParamChanges paramChanges;
  int32 qIdx = 0;
  int32 ptIdx = 0;
  IParamValueQueue* depthQ = paramChanges.addParameterData(morse_plugin::kParamDepth, qIdx);
  depthQ->addPoint(32, 0.375, ptIdx);

  morse_plugin::SampleAccurateAutomationQueue refAuto;
  refAuto.clear();
  refAuto.pushNormalized(32, morse_plugin::kParamDepth, 0.375, kFrames);

  double maxDiff = 0.0;
  for (int blk = 0; blk < 16; ++blk) {
    ProcessData pd{};
    pd.processMode = kRealtime;
    pd.symbolicSampleSize = kSample32;
    pd.numSamples = kFrames;
    pd.numInputs = 1;
    pd.numOutputs = 1;
    pd.inputs = &inBus;
    pd.outputs = &outBus;
    pd.processContext = &pc;
    pd.inputParameterChanges = (blk == 0) ? &paramChanges : nullptr;

    CHECK(proc->process(pd) == kResultOk, "VST3 process() failed");
    refEngine.process(inL.data(), inR.data(), refL.data(), refR.data(), kFrames, refCtx,
                      (blk == 0) ? &refAuto : nullptr);

    for (int32 i = 0; i < kFrames; ++i) {
      maxDiff = std::max(maxDiff, std::fabs(static_cast<double>(outL[i]) - static_cast<double>(refL[i])));
      maxDiff = std::max(maxDiff, std::fabs(static_cast<double>(outR[i]) - static_cast<double>(refR[i])));
    }

    const double beats = (static_cast<double>(kFrames) / 48000.0) * (128.0 / 60.0);
    pc.projectTimeMusic += beats;
    pc.projectTimeSamples += kFrames;
    refCtx.ppqPosition += beats;
    refCtx.projectTimeSamples += kFrames;
  }
  CHECK(maxDiff == 0.0, "Layer E VST3 audio output must be BIT_EXACT with MorsePluginEngine");

  // Verify P0-1 persistence across VST3 getState -> partial-chunk IBStream -> Controller & fresh Component
  auto* stream = new TestMemoryStream(17); // 17-byte partial read/write stress test!
  CHECK(comp->getState(stream) == kResultOk, "IComponent::getState failed");
  CHECK(stream->bytes().size() > 100, "Serialized state unexpectedly small");

  stream->rewind();
  CHECK(ctrl->setComponentState(stream) == kResultOk, "IEditController::setComponentState failed");
  const double ctrlDepth = ctrl->getParamNormalized(morse_plugin::kParamDepth);
  CHECK(std::fabs(ctrlDepth - 0.375) < 1e-9, "Automated Depth (0.375) not persisted into getState/Controller!");

  // Verify zero-frame parameter flush (S12) through real VST3 process()
  TestParamChanges flushChanges;
  IParamValueQueue* gateQ = flushChanges.addParameterData(morse_plugin::kParamGate, qIdx);
  gateQ->addPoint(0, 0.25, ptIdx);
  ProcessData flushPd{};
  flushPd.numSamples = 0;
  flushPd.numInputs = 0;
  flushPd.numOutputs = 0;
  flushPd.inputParameterChanges = &flushChanges;
  CHECK(proc->process(flushPd) == kResultOk, "Zero-frame flush failed");

  auto* flushStream = new TestMemoryStream(64);
  CHECK(comp->getState(flushStream) == kResultOk, "getState after flush failed");
  flushStream->rewind();
  CHECK(ctrl->setComponentState(flushStream) == kResultOk, "setComponentState after flush failed");
  CHECK(std::fabs(ctrl->getParamNormalized(morse_plugin::kParamGate) - 0.25) < 1e-6,
        "Zero-frame flushed Gate (0.25) not persisted!");

  // Verify transactional rejection of corrupt stream
  auto* badStream = new TestMemoryStream(16);
  const uint8_t junk[12] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
  int32 dummy = 0;
  badStream->write(const_cast<uint8_t*>(junk), 12, &dummy);
  badStream->rewind();
  CHECK(comp->setState(badStream) == kResultFalse, "Corrupt stream must be rejected");
  auto* verifyStream = new TestMemoryStream(64);
  CHECK(comp->getState(verifyStream) == kResultOk, "getState after rejected corrupt stream failed");
  CHECK(verifyStream->bytes() == flushStream->bytes(), "Corrupt setState must preserve prior state");

  // M2.6: Verify 16-preset Controller consistency, zero feedback loops, Chain A/B -> Pattern sync,
  // customized setComponentState preservation, and Processor outputParameterChanges propagation.
  {
    TestComponentHandler handler;
    CHECK(ctrl->setComponentHandler(&handler) == kResultOk, "setComponentHandler failed");

    // Set Bypass=1 and Sync=0 first; factory preset selection must preserve Bypass and Sync!
    CHECK(ctrl->setParamNormalized(morse_plugin::kParamBypass, 1.0) == kResultOk, "set Bypass=1 failed");
    CHECK(ctrl->setParamNormalized(morse_plugin::kParamSync, 0.0) == kResultOk, "set Sync=0 failed");

    for (int presetIdx = 0; presetIdx < morse_plugin::kMorseFactoryPresetCount; ++presetIdx) {
      handler.resetCounts();
      const double normPreset =
          morse_plugin::plainToNormalized(morse_plugin::kParamFactoryPreset, static_cast<double>(presetIdx));
      CHECK(ctrl->setParamNormalized(morse_plugin::kParamFactoryPreset, normPreset) == kResultOk,
            "Controller setParamNormalized(FactoryPreset) failed");
      CHECK(handler.beginEditCount == 0 && handler.performEditCount == 0 && handler.endEditCount == 0,
            "Controller preset expansion must NOT trigger beginEdit/performEdit/endEdit feedback loops");
      CHECK(handler.restartCount == 1 && (handler.lastRestartFlags & kParamValuesChanged) != 0,
            "Controller preset expansion must call restartComponent(kParamValuesChanged)");

      morse_plugin::MorsePluginStateData expected{};
      morse_plugin::initDefaultPluginState(expected);
      morse_plugin::loadFactoryPresetIntoState(presetIdx, expected);
      // Controller preset expansion intentionally preserves user Bypass & Sync
      expected.plainParams[morse_plugin::paramIdToIndex(morse_plugin::kParamBypass)] = 1.0;
      expected.plainParams[morse_plugin::paramIdToIndex(morse_plugin::kParamSync)] = 0.0;

      for (int p = 0; p < morse_plugin::kNumPluginParameters; ++p) {
        const uint32_t pid = morse_plugin::paramIndexToId(p);
        const double actualNorm = ctrl->getParamNormalized(static_cast<ParamID>(pid));
        const double expectNorm = morse_plugin::plainToNormalized(pid, expected.plainParams[p]);
        if (std::fabs(actualNorm - expectNorm) > 1e-6) {
          std::fprintf(stderr,
                       "[Layer E FAIL] Preset %d param %u mismatch: ctrl=%.6f expect=%.6f\n",
                       presetIdx, pid, actualNorm, expectNorm);
          return 1;
        }
      }
    }

    // Verify Chain A/B selection updates Pattern in Controller without edit loops
    handler.resetCounts();
    CHECK(ctrl->setParamNormalized(morse_plugin::kParamChain,
                                   morse_plugin::plainToNormalized(morse_plugin::kParamChain, 1.0)) == kResultOk,
          "Controller set Chain=B failed");
    CHECK(std::fabs(morse_plugin::normalizedToPlain(
                        morse_plugin::kParamPattern,
                        ctrl->getParamNormalized(morse_plugin::kParamPattern)) - 1.0) < 1e-6,
          "Controller Chain=B must synchronize Pattern=B");
    CHECK(handler.beginEditCount == 0 && handler.performEditCount == 0 && handler.endEditCount == 0,
          "Controller Chain->Pattern sync must NOT emit edit feedback loops");

    // Verify setComponentState with customized parameters does NOT clobber values with preset defaults
    handler.resetCounts();
    morse_plugin::MorsePluginStateData custom{};
    morse_plugin::initDefaultPluginState(custom);
    morse_plugin::loadFactoryPresetIntoState(3, custom);
    custom.plainParams[morse_plugin::paramIdToIndex(morse_plugin::kParamDepth)] = 0.22;
    custom.plainParams[morse_plugin::paramIdToIndex(morse_plugin::kParamGate)] = 0.77;
    custom.plainParams[morse_plugin::paramIdToIndex(morse_plugin::kParamBypass)] = 1.0;
    const auto customBytes = morse_plugin::serializePluginStateBinary(custom);
    auto* customStream = new TestMemoryStream(29);
    int32 written = 0;
    size_t off = 0;
    while (off < customBytes.size()) {
      const int32 chunk = static_cast<int32>(customBytes.size() - off);
      CHECK(customStream->write(const_cast<uint8_t*>(customBytes.data() + off), chunk, &written) == kResultOk,
            "customStream write failed");
      off += static_cast<size_t>(written);
    }
    customStream->rewind();
    CHECK(ctrl->setComponentState(customStream) == kResultOk, "setComponentState(custom) failed");
    CHECK(std::fabs(morse_plugin::normalizedToPlain(
                        morse_plugin::kParamDepth,
                        ctrl->getParamNormalized(morse_plugin::kParamDepth)) - 0.22) < 1e-6,
          "setComponentState clobbered custom Depth!");
    CHECK(std::fabs(morse_plugin::normalizedToPlain(
                        morse_plugin::kParamGate,
                        ctrl->getParamNormalized(morse_plugin::kParamGate)) - 0.77) < 1e-6,
          "setComponentState clobbered custom Gate!");
    CHECK(handler.restartCount == 0 && handler.performEditCount == 0,
          "setComponentState must NOT trigger restartComponent or performEdit");
    // A changed channel filter requires exactly one MIDI refresh, never a user edit.
    custom.midiProfile.channelFilter = 2;
    auto filteredBytes = morse_plugin::serializePluginStateBinary(custom);
    const int32 size = static_cast<int32>(filteredBytes.size());
    auto* filtered = new TestMemoryStream(size);
    CHECK(filtered->write(filteredBytes.data(), size, &written) == kResultOk && written == size,
          "failed to write MIDI filter state");
    filtered->rewind();
    handler.resetCounts();
    CHECK(ctrl->setComponentState(filtered) == kResultOk, "MIDI filter restore failed");
    CHECK(handler.restartCount == 1 && handler.lastRestartFlags == Steinberg::Vst::RestartFlags::kMidiCCAssignmentChanged &&
              handler.performEditCount == 0 && handler.beginEditCount == 0 && handler.endEditCount == 0,
          "changed MIDI routes must only invalidate MIDI assignments");
    CHECK(ctrl->queryInterface(IMidiMapping::iid, reinterpret_cast<void**>(&midiMap)) == kResultOk,
          "missing restored IMidiMapping");
    CHECK(midiMap->getMidiControllerAssignment(0, 0, 11, mappedDepthSlot) == kResultFalse &&
              midiMap->getMidiControllerAssignment(0, 1, 11, mappedDepthSlot) == kResultTrue &&
              mappedDepthSlot == morse_plugin::midiSlotIndexToParamId(0),
          "restored CC11 must only match channel 2");
    midiMap->release();
    handler.resetCounts();
    filtered->rewind();
    CHECK(ctrl->setComponentState(filtered) == kResultOk && handler.restartCount == 0 &&
              handler.performEditCount == 0, "repeated MIDI restore must be silent");
    filtered->release();
    customStream->rewind();
    CHECK(ctrl->setComponentState(customStream) == kResultOk && handler.restartCount == 1 &&
              handler.lastRestartFlags == Steinberg::Vst::RestartFlags::kMidiCCAssignmentChanged && handler.performEditCount == 0,
          "restoring original MIDI routes must refresh assignments once");
    handler.resetCounts();
    customStream->release();

    // Verify Processor audio-thread preset automation emits dependent parameters in outputParameterChanges
    TestParamChanges inPresetChange;
    TestParamChanges outPresetChanges;
    int32 qIdxOut = 0;
    int32 ptIdxOut = 0;
    IParamValueQueue* presetQ = inPresetChange.addParameterData(morse_plugin::kParamFactoryPreset, qIdxOut);
    presetQ->addPoint(0, morse_plugin::plainToNormalized(morse_plugin::kParamFactoryPreset, 5.0), ptIdxOut);
    ProcessData presetPd{};
    presetPd.processMode = kRealtime;
    presetPd.symbolicSampleSize = kSample32;
    presetPd.numSamples = kFrames;
    presetPd.numInputs = 1;
    presetPd.numOutputs = 1;
    presetPd.inputs = &inBus;
    presetPd.outputs = &outBus;
    presetPd.processContext = &pc;
    presetPd.inputParameterChanges = &inPresetChange;
    presetPd.outputParameterChanges = &outPresetChanges;
    CHECK(proc->process(presetPd) == kResultOk, "Processor preset automation process() failed");
    CHECK(outPresetChanges.getParameterCount() >= 15,
          "Processor must emit dependent parameters into outputParameterChanges when FactoryPreset changes");

    CHECK(ctrl->setComponentHandler(nullptr) == kResultOk, "clear componentHandler failed");
  }

  stream->release();
  flushStream->release();
  badStream->release();
  verifyStream->release();

  CHECK(proc->setProcessing(false) == kResultOk, "setProcessing(false) failed");
  CHECK(comp->setActive(false) == kResultOk, "setActive(false) failed");
  CHECK(procConnection->disconnect(cc) == kResultOk && cc->disconnect(procConnection) == kResultOk, "Disconnect");
  procConnection->release();
  cc->release();
  CHECK(ctrl->terminate() == kResultOk, "ctrl->terminate failed");
  CHECK(comp->terminate() == kResultOk, "comp->terminate failed");
  ctrl->release();
  proc->release();
  comp->release();
  factory->release();

#if defined(_WIN32)
  CHECK(exitFn(), "ExitDll failed");
  CHECK(FreeLibrary(handle), "FreeLibrary failed");
#else
  CHECK(moduleExit(), "ModuleExit returned false");
  dlclose(handle);
#endif

  std::printf("[Layer E PASS] Real MORSE.vst3 v%s passed metadata, FUID, IUnitInfo, IProcessContextRequirements, BIT_EXACT audio (maxDiff=%.12g), partial-chunk IBStream, P0-1 persistence, zero-frame flush, and 16-preset Controller/Processor consistency!\n",
              morse_vst3::kPluginVersion, maxDiff);
  return 0;
}
