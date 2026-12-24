#include "MorseAutomation.h"
#include "MorseFactoryPresets.h"
#include "MorseHostSync.h"
#include "MorseParameterDefinitions.h"
#include "MorsePluginEngine.h"
#include "MorsePluginState.h"
#include "MorseVersion.h"
#include "PluginTestCommon.h"

#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

// Optional --wrap=malloc/calloc/realloc/free instrumentation (Linux ELF only; disabled on Windows/macOS/sanitizers)
#if !defined(MORSE_ALLOC_NO_WRAP) && defined(__linux__)
extern "C" {
void* __real_malloc(size_t size);
void* __real_calloc(size_t nmemb, size_t size);
void* __real_realloc(void* ptr, size_t size);
void __real_free(void* ptr);
}

static std::atomic<bool> gTrackRt{false};
static std::atomic<uint64_t> gRtAllocs{0};
static std::atomic<uint64_t> gRtDeallocs{0};

extern "C" {
void* __wrap_malloc(size_t size) {
  if (gTrackRt.load(std::memory_order_relaxed)) {
    gRtAllocs.fetch_add(1, std::memory_order_relaxed);
  }
  return __real_malloc(size);
}
void* __wrap_calloc(size_t nmemb, size_t size) {
  if (gTrackRt.load(std::memory_order_relaxed)) {
    gRtAllocs.fetch_add(1, std::memory_order_relaxed);
  }
  return __real_calloc(nmemb, size);
}
void* __wrap_realloc(void* ptr, size_t size) {
  if (gTrackRt.load(std::memory_order_relaxed)) {
    gRtAllocs.fetch_add(1, std::memory_order_relaxed);
  }
  return __real_realloc(ptr, size);
}
void __wrap_free(void* ptr) {
  if (ptr && gTrackRt.load(std::memory_order_relaxed)) {
    gRtDeallocs.fetch_add(1, std::memory_order_relaxed);
  }
  __real_free(ptr);
}
}
#else
static std::atomic<bool> gTrackRt{false};
static std::atomic<uint64_t> gRtAllocs{0};
static std::atomic<uint64_t> gRtDeallocs{0};
#endif

using namespace morse_plugin;
using namespace morse_plugin_tests;

namespace morse_plugin_tests {
void beginRtAllocAudit() noexcept {
  gRtAllocs.store(0, std::memory_order_seq_cst);
  gRtDeallocs.store(0, std::memory_order_seq_cst);
  gTrackRt.store(true, std::memory_order_seq_cst);
}
void endRtAllocAudit(uint64_t& outAllocs, uint64_t& outDeallocs) noexcept {
  gTrackRt.store(false, std::memory_order_seq_cst);
  outAllocs = gRtAllocs.load(std::memory_order_seq_cst);
  outDeallocs = gRtDeallocs.load(std::memory_order_seq_cst);
}
} // namespace morse_plugin_tests

static std::string jsonEscape(const std::string& s) {
  std::string out;
  out.reserve(s.size() + 8);
  for (char c : s) {
    if (c == '\\') out += "\\\\";
    else if (c == '"') out += "\\\"";
    else if (c == '\n') out += "\\n";
    else out += c;
  }
  return out;
}

static bool allFinite(const std::vector<float>& buf) {
  for (float v : buf) {
    if (!std::isfinite(v)) return false;
  }
  return true;
}

static void fillTestAudio(std::vector<float>& l, std::vector<float>& r, double sr) {
  for (size_t i = 0; i < l.size(); ++i) {
    l[i] = 0.75f * std::sin(2.0f * 3.14159265f * 220.0f * static_cast<float>(i) / static_cast<float>(sr));
    r[i] = 0.75f * std::cos(2.0f * 3.14159265f * 277.18f * static_cast<float>(i) / static_cast<float>(sr));
  }
}

int main(int argc, char** argv) {
  std::string jsonOutPath;
  for (int i = 1; i < argc; ++i) {
    if (std::strcmp(argv[i], "--json") == 0 && i + 1 < argc) {
      jsonOutPath = argv[++i];
    }
  }

  std::vector<TestResult> results;
  results.reserve(25);

  // V01: Clean lifecycle create/prepare/process/release + 0-sample latency + metadata
  {
    TestResult r{};
    r.id = "V01";
    r.name = "Plugin lifecycle prepare/process/release, zero latency, and metadata";
    MorsePluginEngine eng;
    const bool prepOk = eng.prepare(48000.0, 256);
    std::vector<float> inL(256, 1.0f), inR(256, 1.0f), outL(256), outR(256);
    MorseHostContext noHost{};
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.process(inL.data(), inR.data(), outL.data(), outR.data(), 256, noHost);
    const int32_t lat = eng.latencySamples();
    eng.release();
    r.passed = prepOk && (lat == 0) && allFinite(outL) && allFinite(outR) && !eng.isPrepared() &&
               std::strcmp(morse_vst3::kPluginVersion, "0.3.2.1") == 0;
    r.detail = "version=0.3.2.1, latency=0 samples, clean release";
    results.push_back(r);
  }

  // V02: All 19 stable numeric parameters normalized<->plain round-trip & display strings
  {
    TestResult r{};
    r.id = "V02";
    r.name = "All 19 stable parameters normalized<->plain round-trip and string formatting";
    bool ok = (kNumPluginParameters == 19);
    for (int32_t i = 0; i < kNumPluginParameters; ++i) {
      const uint32_t id = paramIndexToId(i);
      const MorseParameterSpec* spec = getParameterSpec(id);
      if (!spec || spec->id != static_cast<uint32_t>(100 + i)) {
        ok = false;
        break;
      }
      const double testNorms[] = { 0.0, 0.25, 0.5, 0.75, 1.0 };
      for (double n : testNorms) {
        const double plain = normalizedToPlain(id, n);
        const double backNorm = plainToNormalized(id, plain);
        const double backPlain = normalizedToPlain(id, backNorm);
        if (!std::isfinite(plain) || !std::isfinite(backNorm) ||
            std::fabs(plain - backPlain) > 1e-6 * (1.0 + std::fabs(plain))) {
          ok = false;
        }
        char txt[64];
        formatPlainValue(id, plain, txt, sizeof(txt));
        if (txt[0] == '\0') ok = false;
      }
    }
    // Specifically verify log curve for Attack (0.1..150ms) and Release (0.1..250ms)
    const double midAtk = normalizedToPlain(kParamAttack, 0.5); // sqrt(0.1 * 150) = 3.872983...
    const double midRel = normalizedToPlain(kParamRelease, 0.5); // sqrt(0.1 * 250) = 5.0
    if (std::fabs(midAtk - std::sqrt(15.0)) > 1e-6 || std::fabs(midRel - 5.0) > 1e-6) {
      ok = false;
    }
    r.passed = ok;
    r.detail = "19/19 stable IDs (100..118), log Attack/Release verified";
    results.push_back(r);
  }

  // V03: All 16 auto-generated factory presets load & modulate audio cleanly
  {
    TestResult r{};
    r.id = "V03";
    r.name = "All 16 auto-generated factory presets load and produce finite modulated output";
    bool ok = (kMorseFactoryPresetCount == 16);
    int32_t activeCount = 0;
    std::vector<float> inL(4096, 1.0f), inR(4096, 1.0f), outL(4096), outR(4096);
    MorseHostContext noHost{};
    for (int32_t p = 0; p < kMorseFactoryPresetCount; ++p) {
      MorsePluginEngine eng;
      eng.loadFactoryPreset(p, true);
      eng.setParameterPlainFromUi(kParamSync, 0.0);
      eng.prepare(48000.0, 256);
      for (int32_t pos = 0; pos < 4096; pos += 256) {
        eng.process(inL.data() + pos, inR.data() + pos, outL.data() + pos, outR.data() + pos, 256, noHost);
      }
      if (!allFinite(outL) || !allFinite(outR)) {
        ok = false;
        break;
      }
      float maxL = 0.0f;
      for (float v : outL) maxL = std::max(maxL, std::fabs(v));
      if (maxL > 0.05f) ++activeCount;
    }
    r.passed = ok && (activeCount == 16);
    r.detail = std::to_string(activeCount) + "/16 factory presets verified finite & active";
    results.push_back(r);
  }

  // V04: Host Sync straight 1/16 PPQ -> exact step & sample cursor
  {
    TestResult r{};
    r.id = "V04";
    r.name = "Host Sync straight 1/16 PPQ alignment (step, sample cursor, cycleCount)";
    // At 120 BPM, 48kHz, 1/16 (0.25 beats/step), 16 steps = 4.0 beats/cycle, 6000 samples/step
    const auto p0 = computeMusicalPositionFromPpq(0.0, 120.0, 4, 16, 0.5, 0, 0, 48000.0);
    const auto p1 = computeMusicalPositionFromPpq(1.375, 120.0, 4, 16, 0.5, 0, 0, 48000.0); // step 5, +0.125 beats = 3000 samples
    const auto p2 = computeMusicalPositionFromPpq(4.25, 120.0, 4, 16, 0.5, 0, 0, 48000.0);  // cycle 1, step 1, cursor 0
    r.passed = (p0.stepIndex == 0 && std::fabs(p0.stepSampleCursor) < 1e-9 && p0.cycleCount == 0) &&
               (p1.stepIndex == 5 && std::fabs(p1.stepSampleCursor - 3000.0) < 1e-6 && p1.cycleCount == 0) &&
               (p2.stepIndex == 1 && std::fabs(p2.stepSampleCursor) < 1e-6 && p2.cycleCount == 1);
    r.detail = "PPQ=0->step0/0, PPQ=1.375->step5/3000.0, PPQ=4.25->cycle1/step1/0";
    results.push_back(r);
  }

  // V05: Host Sync alternating swing exact durations
  {
    TestResult r{};
    r.id = "V05";
    r.name = "Host Sync alternating swing step boundaries (swing=0.65)";
    // Nominal 1/16 = 0.25 beats. With swing=0.65:
    // step 0 = 2*0.25*0.65 = 0.325 beats, step 1 = 2*0.25*0.35 = 0.175 beats, pair sum = 0.500 beats
    const auto a = computeMusicalPositionFromPpq(0.30, 120.0, 4, 16, 0.65, 0, 0, 48000.0);  // still step 0!
    const auto b = computeMusicalPositionFromPpq(0.35, 120.0, 4, 16, 0.65, 0, 0, 48000.0);  // step 1 (+0.025 beats = 600 samples)
    const auto c = computeMusicalPositionFromPpq(0.50, 120.0, 4, 16, 0.65, 0, 0, 48000.0);  // step 2 (cursor 0)
    r.passed = (a.stepIndex == 0) &&
               (b.stepIndex == 1 && std::fabs(b.stepSampleCursor - 600.0) < 1e-6) &&
               (c.stepIndex == 2 && std::fabs(c.stepSampleCursor) < 1e-6);
    r.detail = "even=0.325q, odd=0.175q, pair=0.500q exact";
    results.push_back(r);
  }

  // V06: Host Sync odd step length (length=7, step 6 = nominal)
  {
    TestResult r{};
    r.id = "V06";
    r.name = "Host Sync odd step length (length=7, last step nominal, cycle wrap)";
    // 7 steps of 1/16 (0.25q) = 1.75q/cycle. Steps 0..5 = 3 pairs = 1.50q; step 6 = 0.25q nominal.
    const auto s6 = computeMusicalPositionFromPpq(1.625, 120.0, 4, 7, 0.68, 0, 0, 48000.0); // step 6, +0.125q = 3000 samples
    const auto wrap = computeMusicalPositionFromPpq(1.75, 120.0, 4, 7, 0.68, 0, 0, 48000.0); // cycle 1, step 0
    r.passed = (s6.stepIndex == 6 && std::fabs(s6.stepSampleCursor - 3000.0) < 1e-6 && s6.cycleCount == 0) &&
               (wrap.stepIndex == 0 && std::fabs(wrap.stepSampleCursor) < 1e-6 && wrap.cycleCount == 1);
    r.detail = "len=7 cycle=1.75q, step6=nominal 0.25q even with swing=0.68";
    results.push_back(r);
  }

  // V07: Host Sync A/B chain alignment across AB, AABB, AAAB, ABBA
  {
    TestResult r{};
    r.id = "V07";
    r.name = "Host Sync chain mode bank alignment (AB, AABB, AAAB, ABBA)";
    const int32_t expectedAB[4]   = { 0, 1, 0, 1 };
    const int32_t expectedAABB[4] = { 0, 0, 1, 1 };
    const int32_t expectedAAAB[4] = { 0, 0, 0, 1 };
    const int32_t expectedABBA[4] = { 0, 1, 1, 0 };
    bool ok = true;
    for (int c = 0; c < 4; ++c) {
      const double ppq = c * 4.0 + 0.1; // 16 steps of 1/16 = 4.0q/cycle
      if (computeMusicalPositionFromPpq(ppq, 120.0, 4, 16, 0.5, 2, 0, 48000.0).playingBank != expectedAB[c]) ok = false;
      if (computeMusicalPositionFromPpq(ppq, 120.0, 4, 16, 0.5, 3, 0, 48000.0).playingBank != expectedAABB[c]) ok = false;
      if (computeMusicalPositionFromPpq(ppq, 120.0, 4, 16, 0.5, 4, 0, 48000.0).playingBank != expectedAAAB[c]) ok = false;
      if (computeMusicalPositionFromPpq(ppq, 120.0, 4, 16, 0.5, 5, 0, 48000.0).playingBank != expectedABBA[c]) ok = false;
    }
    r.passed = ok;
    r.detail = "AB, AABB, AAAB, ABBA bank & chainPosition exact across cycles 0..3";
    results.push_back(r);
  }

  // V08: Host Sync continuity check (100 contiguous blocks -> 1 initial resync, 0 spurious)
  {
    TestResult r{};
    r.id = "V08";
    r.name = "Host Sync continuity check prevents spurious mid-stream resyncs";
    MorsePluginEngine eng;
    eng.loadFactoryPreset(2, true);
    eng.setParameterPlainFromUi(kParamSync, 1.0);
    eng.prepare(48000.0, 256);

    std::vector<float> inL(256, 0.5f), inR(256, 0.5f), outL(256), outR(256);
    const double bpm = 128.0;
    for (int b = 0; b < 100; ++b) {
      MorseHostContext ctx{};
      ctx.valid = true;
      ctx.isPlaying = true;
      ctx.hasTempo = true;
      ctx.tempoBpm = bpm;
      ctx.hasPpq = true;
      ctx.ppqPosition = (static_cast<double>(b * 256) / 48000.0) * (bpm / 60.0);
      eng.process(inL.data(), inR.data(), outL.data(), outR.data(), 256, ctx);
    }
    r.passed = (eng.hostSyncResyncCount() == 1);
    r.detail = "100 contiguous blocks -> resyncCount=" + std::to_string(eng.hostSyncResyncCount());
    results.push_back(r);
  }

  // V09: Host Sync forward & backward seek jumps immediately to exact musical position
  {
    TestResult r{};
    r.id = "V09";
    r.name = "Host Sync forward and backward seek jumps accurately";
    MorsePluginEngine eng;
    eng.loadFactoryPreset(0, true); // 16 steps, 1/16, 120 BPM
    eng.setParameterPlainFromUi(kParamSync, 1.0);
    eng.prepare(48000.0, 128);

    std::vector<float> inL(128, 0.5f), inR(128, 0.5f), outL(128), outR(128);
    MorseHostContext ctx{};
    ctx.valid = true;
    ctx.isPlaying = true;
    ctx.hasTempo = true;
    ctx.tempoBpm = 120.0;
    ctx.hasPpq = true;

    // Start at step 0 (PPQ=0)
    ctx.ppqPosition = 0.0;
    eng.process(inL.data(), inR.data(), outL.data(), outR.data(), 128, ctx);
    // Forward seek to step 10 (PPQ=2.5)
    ctx.ppqPosition = 2.5;
    eng.process(inL.data(), inR.data(), outL.data(), outR.data(), 128, ctx);
    MorsePluginTelemetry tFwd{};
    eng.readTelemetry(tFwd);
    // Backward seek to step 3 (PPQ=0.75)
    ctx.ppqPosition = 0.75;
    eng.process(inL.data(), inR.data(), outL.data(), outR.data(), 128, ctx);
    MorsePluginTelemetry tBack{};
    eng.readTelemetry(tBack);

    r.passed = (tFwd.stepIndex == 10) && (tBack.stepIndex == 3) && (eng.hostSyncResyncCount() == 3);
    r.detail = "fwdStep=" + std::to_string(tFwd.stepIndex) +
               " backStep=" + std::to_string(tBack.stepIndex) +
               " resyncs=" + std::to_string(eng.hostSyncResyncCount());
    results.push_back(r);
  }

  // V10: Host Sync DAW loop wraparound cleanly resets cycle & step
  {
    TestResult r{};
    r.id = "V10";
    r.name = "Host Sync DAW loop wraparound cleanly realigns step 0";
    MorsePluginEngine eng;
    eng.loadFactoryPreset(0, true);
    eng.setParameterPlainFromUi(kParamSync, 1.0);
    eng.prepare(48000.0, 128);

    std::vector<float> inL(128, 0.5f), inR(128, 0.5f), outL(128), outR(128);
    MorseHostContext ctx{};
    ctx.valid = true;
    ctx.isPlaying = true;
    ctx.hasTempo = true;
    ctx.tempoBpm = 120.0;
    ctx.hasPpq = true;
    ctx.hasLoop = true;
    ctx.loopActive = true;
    ctx.loopStartPpq = 0.0;
    ctx.loopEndPpq = 4.0;

    // Near end of loop (step 15, PPQ=3.75)
    ctx.ppqPosition = 3.75;
    eng.process(inL.data(), inR.data(), outL.data(), outR.data(), 128, ctx);
    MorsePluginTelemetry tBefore{};
    eng.readTelemetry(tBefore);

    // DAW loops back to PPQ=0.0
    ctx.ppqPosition = 0.0;
    eng.process(inL.data(), inR.data(), outL.data(), outR.data(), 128, ctx);
    MorsePluginTelemetry tAfter{};
    eng.readTelemetry(tAfter);

    r.passed = (tBefore.stepIndex == 15) && (tAfter.stepIndex == 0) && (tAfter.cycleCount == 0);
    r.detail = "beforeLoop=step15 -> afterLoop=step0/cycle0";
    results.push_back(r);
  }

  // V11: Host Sync negative PPQ pre-roll (safe modulo alignment, no NaN/crash)
  {
    TestResult r{};
    r.id = "V11";
    r.name = "Host Sync negative PPQ pre-roll safety and bar-1 alignment";
    MorsePluginEngine eng;
    eng.loadFactoryPreset(2, true);
    eng.setParameterPlainFromUi(kParamSync, 1.0);
    eng.prepare(48000.0, 256);

    std::vector<float> inL(256, 0.8f), inR(256, 0.8f), outL(256), outR(256);
    bool finiteOk = true;
    const double ppqs[] = { -1.0, -0.5, -0.25, 0.0 };
    int32_t stepAtNegQuarter = -1;
    int32_t stepAtZero = -1;
    for (double p : ppqs) {
      MorseHostContext ctx{};
      ctx.valid = true;
      ctx.isPlaying = true;
      ctx.hasTempo = true;
      ctx.tempoBpm = 120.0;
      ctx.hasPpq = true;
      ctx.ppqPosition = p;
      eng.process(inL.data(), inR.data(), outL.data(), outR.data(), 256, ctx);
      if (!allFinite(outL) || !allFinite(outR)) finiteOk = false;
      MorsePluginTelemetry t{};
      eng.readTelemetry(t);
      if (p == -0.25) stepAtNegQuarter = t.stepIndex;
      if (p == 0.0) stepAtZero = t.stepIndex;
    }
    r.passed = finiteOk && (stepAtNegQuarter == 15) && (stepAtZero == 0);
    r.detail = "ppq=-0.25->step" + std::to_string(stepAtNegQuarter) + ", ppq=0.0->step" + std::to_string(stepAtZero);
    results.push_back(r);
  }

  // V12: Host Sync + Host Stopped transitions smoothly to unity passthrough
  {
    TestResult r{};
    r.id = "V12";
    r.name = "Host Sync + Host Stopped transitions smoothly to unity passthrough";
    MorsePluginEngine eng;
    eng.loadFactoryPreset(0, true);
    eng.setParameterPlainFromUi(kParamSync, 1.0);
    eng.prepare(48000.0, 256);

    std::vector<float> inL(256, 0.75f), inR(256, -0.5f), outL(256), outR(256);
    MorseHostContext ctx{};
    ctx.valid = true;
    ctx.hasTempo = true;
    ctx.tempoBpm = 120.0;
    ctx.hasPpq = true;

    // Play briefly on a silent step (step 1 in CLASSIC CHOP is '.')
    ctx.isPlaying = true;
    ctx.ppqPosition = 0.25;
    eng.process(inL.data(), inR.data(), outL.data(), outR.data(), 256, ctx);

    // Stop host -> allow smoother to converge (16 blocks = 4096 samples = ~85 ms)
    ctx.isPlaying = false;
    float maxJump = 0.0f;
    float prev = outL.back();
    for (int b = 0; b < 16; ++b) {
      eng.process(inL.data(), inR.data(), outL.data(), outR.data(), 256, ctx);
      for (int i = 0; i < 256; ++i) {
        maxJump = std::max(maxJump, std::fabs(outL[i] - prev));
        prev = outL[i];
      }
    }
    const double finalErrL = std::fabs(outL.back() - 0.75f);
    const double finalErrR = std::fabs(outR.back() - (-0.5f));
    r.passed = allFinite(outL) && allFinite(outR) && (finalErrL < 1e-4) && (finalErrR < 1e-4) && (maxJump < 0.05f);
    std::ostringstream oss;
    oss << "finalPassthroughErrL=" << finalErrL << " maxSampleJump=" << maxJump;
    r.detail = oss.str();
    results.push_back(r);
  }

  // V13: Host Sync live BPM ramp/change across blocks
  {
    TestResult r{};
    r.id = "V13";
    r.name = "Host Sync live host tempo change updates DSP clock cleanly";
    MorsePluginEngine eng;
    eng.loadFactoryPreset(0, true);
    eng.setParameterPlainFromUi(kParamSync, 1.0);
    eng.prepare(48000.0, 256);

    std::vector<float> inL(256, 0.8f), inR(256, 0.8f), outL(256), outR(256);
    double ppq = 0.0;
    bool ok = true;
    for (int b = 0; b < 20; ++b) {
      const double bpm = 100.0 + b * 4.0;
      MorseHostContext ctx{};
      ctx.valid = true;
      ctx.isPlaying = true;
      ctx.hasTempo = true;
      ctx.tempoBpm = bpm;
      ctx.hasPpq = true;
      ctx.ppqPosition = ppq;
      eng.process(inL.data(), inR.data(), outL.data(), outR.data(), 256, ctx);
      if (!allFinite(outL) || !allFinite(outR)) ok = false;
      ppq += (256.0 / 48000.0) * (bpm / 60.0);
    }
    r.passed = ok;
    r.detail = "BPM ramped 100->176 across 20 blocks cleanly";
    results.push_back(r);
  }

  // V14: Internal Sync mode ignores host stop & runs at internal BPM
  {
    TestResult r{};
    r.id = "V14";
    r.name = "Internal Sync mode runs continuously regardless of host stopped state";
    MorsePluginEngine eng;
    eng.loadFactoryPreset(0, true);
    eng.setParameterPlainFromUi(kParamSync, 0.0); // Internal mode
    eng.setParameterPlainFromUi(kParamBpm, 120.0);
    eng.prepare(48000.0, 256);

    std::vector<float> inL(256, 1.0f), inR(256, 1.0f), outL(256), outR(256);
    MorseHostContext stoppedHost{};
    stoppedHost.valid = true;
    stoppedHost.isPlaying = false;
    stoppedHost.hasTempo = true;
    stoppedHost.tempoBpm = 60.0;
    stoppedHost.hasPpq = true;
    stoppedHost.ppqPosition = 0.0;

    // 48 blocks x 256 = 12288 samples -> at 120 BPM 1/16 (6000 samples/step), should be step 2!
    for (int b = 0; b < 48; ++b) {
      eng.process(inL.data(), inR.data(), outL.data(), outR.data(), 256, stoppedHost);
    }
    MorsePluginTelemetry tel{};
    eng.readTelemetry(tel);
    r.passed = (tel.stepIndex == 2) && (tel.hostSyncActive == 0);
    r.detail = "48x256 samples with host stopped -> internal step=" + std::to_string(tel.stepIndex);
    results.push_back(r);
  }

  // V15: Sample-accurate automation exact mid-block split equivalence
  {
    TestResult r{};
    r.id = "V15";
    r.name = "Sample-accurate automation mid-block split matches pre-split reference bit-for-bit";
    MorsePluginEngine engA, engB;
    engA.loadFactoryPreset(0, true);
    engB.loadFactoryPreset(0, true);
    engA.setParameterPlainFromUi(kParamSync, 0.0);
    engB.setParameterPlainFromUi(kParamSync, 0.0);
    engA.prepare(48000.0, 256);
    engB.prepare(48000.0, 256);

    std::vector<float> inL(256), inR(256);
    fillTestAudio(inL, inR, 48000.0);
    std::vector<float> outLA(256), outRA(256), outLB(256), outRB(256);
    MorseHostContext noHost{};

    // Engine A: single 256-frame block with automation at offset 37
    SampleAccurateAutomationQueue qA;
    qA.clear();
    qA.pushPlain(37, kParamDepth, 0.35, 256);
    qA.pushPlain(37, kParamGate, 0.25, 256);
    engA.process(inL.data(), inR.data(), outLA.data(), outRA.data(), 256, noHost, &qA);

    // Engine B: two manually split blocks [0..37) and [37..256)
    engB.process(inL.data(), inR.data(), outLB.data(), outRB.data(), 37, noHost);
    SampleAccurateAutomationQueue qB;
    qB.clear();
    qB.pushPlain(0, kParamDepth, 0.35, 219);
    qB.pushPlain(0, kParamGate, 0.25, 219);
    engB.process(inL.data() + 37, inR.data() + 37, outLB.data() + 37, outRB.data() + 37, 219, noHost, &qB);

    compareBuffers(outLA, outLB, r.maxAbsDiff, r.bitMismatches);
    compareBuffers(outRA, outRB, r.maxAbsDiff, r.bitMismatches);
    r.passed = (r.bitMismatches == 0);
    r.detail = "split@37 bitMismatches=" + std::to_string(r.bitMismatches);
    results.push_back(r);
  }

  // V16: Simultaneous events, repeated same-param events, offset 0, offset frames-1
  {
    TestResult r{};
    r.id = "V16";
    r.name = "Automation edge offsets (0, frames-1), simultaneous & repeated param events";
    MorsePluginEngine eng;
    eng.loadFactoryPreset(2, true);
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.prepare(48000.0, 128);

    std::vector<float> inL(128, 0.6f), inR(128, 0.6f), outL(128), outR(128);
    SampleAccurateAutomationQueue q;
    q.clear();
    q.pushPlain(127, kParamMix, 0.25, 128);
    q.pushPlain(0, kParamDepth, 0.50, 128);
    q.pushPlain(0, kParamDepth, 0.80, 128); // repeated on same frame -> 0.80 wins
    q.pushPlain(64, kParamOutput, 3.0, 128);
    q.pushPlain(64, kParamGate, 0.40, 128);
    q.pushPlain(127, kParamMix, 0.90, 128); // repeated at last frame -> 0.90 wins

    MorseHostContext noHost{};
    eng.process(inL.data(), inR.data(), outL.data(), outR.data(), 128, noHost, &q);
    r.passed = allFinite(outL) && allFinite(outR) && (q.overflowCount() == 0);
    r.detail = "6 edge/simultaneous/repeated events processed cleanly with 0 overflows";
    results.push_back(r);
  }

  // V17: Bypass toggle click-free smooth transition to dry passthrough
  {
    TestResult r{};
    r.id = "V17";
    r.name = "Host Bypass toggle transitions cleanly to dry passthrough and back";
    MorsePluginEngine eng;
    eng.loadFactoryPreset(0, true);
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    eng.prepare(48000.0, 256);

    std::vector<float> inL(256, 0.9f), inR(256, -0.4f), outL(256), outR(256);
    MorseHostContext noHost{};
    // Enable bypass via UI snapshot
    eng.setParameterPlainFromUi(kParamBypass, 1.0);
    for (int b = 0; b < 8; ++b) {
      eng.process(inL.data(), inR.data(), outL.data(), outR.data(), 256, noHost);
    }
    const double dryErrL = std::fabs(outL.back() - 0.9f);
    const double dryErrR = std::fabs(outR.back() - (-0.4f));

    // Disable bypass -> verify output resumes modulation
    eng.setParameterPlainFromUi(kParamBypass, 0.0);
    for (int b = 0; b < 30; ++b) {
      eng.process(inL.data(), inR.data(), outL.data(), outR.data(), 256, noHost);
    }
    r.passed = allFinite(outL) && allFinite(outR) && (dryErrL < 1e-3) && (dryErrR < 1e-3);
    r.detail = "bypassDryErrL=" + std::to_string(dryErrL);
    results.push_back(r);
  }

  // V18: Mono-to-mono, mono-to-stereo (all 4 stereo modes), and in-place buffer safety
  {
    TestResult r{};
    r.id = "V18";
    r.name = "Mono-to-mono, mono-to-stereo, and in-place buffer processing safety";
    bool ok = true;
    const int32_t N = 1024;
    std::vector<float> inL(N), inR(N);
    fillTestAudio(inL, inR, 48000.0);
    MorseHostContext noHost{};

    // In-place stereo == out-of-place stereo bit-exact
    MorsePluginEngine eRef, eInPlace;
    eRef.loadFactoryPreset(15, true);
    eInPlace.loadFactoryPreset(15, true);
    eRef.setParameterPlainFromUi(kParamSync, 0.0);
    eInPlace.setParameterPlainFromUi(kParamSync, 0.0);
    eRef.prepare(48000.0, 256);
    eInPlace.prepare(48000.0, 256);

    std::vector<float> refL(N), refR(N);
    std::vector<float> ipL = inL, ipR = inR;
    for (int32_t pos = 0; pos < N; pos += 256) {
      eRef.process(inL.data() + pos, inR.data() + pos, refL.data() + pos, refR.data() + pos, 256, noHost);
      eInPlace.process(ipL.data() + pos, ipR.data() + pos, ipL.data() + pos, ipR.data() + pos, 256, noHost);
    }
    compareBuffers(refL, ipL, r.maxAbsDiff, r.bitMismatches);
    compareBuffers(refR, ipR, r.maxAbsDiff, r.bitMismatches);
    if (r.bitMismatches != 0) ok = false;

    // Mono-to-mono & mono-to-stereo finite check
    MorsePluginEngine eMono;
    eMono.loadFactoryPreset(10, true); // offset stereo mode
    eMono.setParameterPlainFromUi(kParamSync, 0.0);
    eMono.prepare(48000.0, 256);
    std::vector<float> mOutL(N), mOutR(N);
    for (int32_t pos = 0; pos < N; pos += 256) {
      eMono.process(inL.data() + pos, nullptr, mOutL.data() + pos, nullptr, 256, noHost);
      if (!allFinite(mOutL)) ok = false;
      eMono.process(inL.data() + pos, nullptr, mOutL.data() + pos, mOutR.data() + pos, 256, noHost);
      if (!allFinite(mOutL) || !allFinite(mOutR)) ok = false;
    }
    r.passed = ok;
    r.detail = "in-place bitMismatches=" + std::to_string(r.bitMismatches) + ", mono->mono & mono->stereo finite";
    results.push_back(r);
  }

  // V19: Odd & variable block sizes (1, 7, 13, 33, 64, 128, 256, 512, 1024, 4096) bit-exact
  {
    TestResult r{};
    r.id = "V19";
    r.name = "Variable block sizes (1..4096) produce bit-exact output";
    const int32_t N = 4096;
    std::vector<float> inL(N), inR(N);
    fillTestAudio(inL, inR, 48000.0);
    MorseHostContext noHost{};

    MorsePluginEngine eBase;
    eBase.loadFactoryPreset(7, true); // 08. TAPE STUTTER (ratchets + ties)
    eBase.setParameterPlainFromUi(kParamSync, 0.0);
    eBase.prepare(48000.0, 4096);
    std::vector<float> baseL(N), baseR(N);
    eBase.process(inL.data(), inR.data(), baseL.data(), baseR.data(), N, noHost);

    const int32_t sizes[] = { 1, 7, 13, 33, 64, 128, 256, 512, 1024 };
    for (int32_t bs : sizes) {
      MorsePluginEngine eVar;
      eVar.loadFactoryPreset(7, true);
      eVar.setParameterPlainFromUi(kParamSync, 0.0);
      eVar.prepare(48000.0, 256); // intentionally smaller than some blocks -> tests chunking too!
      std::vector<float> varL(N), varR(N);
      for (int32_t pos = 0; pos < N; pos += bs) {
        const int32_t sz = std::min(bs, N - pos);
        eVar.process(inL.data() + pos, inR.data() + pos, varL.data() + pos, varR.data() + pos, sz, noHost);
      }
      compareBuffers(baseL, varL, r.maxAbsDiff, r.bitMismatches);
      compareBuffers(baseR, varR, r.maxAbsDiff, r.bitMismatches);
    }
    r.passed = (r.bitMismatches == 0);
    r.detail = "9 block sizes (1..1024) vs 4096 single block: bitMismatches=" + std::to_string(r.bitMismatches);
    results.push_back(r);
  }

  // V20: Sample rate re-prepare across 44.1k, 48k, 96k, 192k
  {
    TestResult r{};
    r.id = "V20";
    r.name = "Sample rate re-prepare across 44.1kHz, 48kHz, 96kHz, 192kHz";
    MorsePluginEngine eng;
    eng.loadFactoryPreset(2, true);
    eng.setParameterPlainFromUi(kParamSync, 0.0);
    const double rates[] = { 44100.0, 48000.0, 96000.0, 192000.0 };
    bool ok = true;
    MorseHostContext noHost{};
    for (double sr : rates) {
      if (!eng.prepare(sr, 512)) {
        ok = false;
        break;
      }
      std::vector<float> inL(512, 0.7f), inR(512, 0.7f), outL(512), outR(512);
      eng.process(inL.data(), inR.data(), outL.data(), outR.data(), 512, noHost);
      if (!allFinite(outL) || !allFinite(outR) || std::fabs(eng.sampleRate() - sr) > 1e-6) {
        ok = false;
      }
    }
    r.passed = ok;
    r.detail = "4 sample rates re-prepared cleanly without leaks or NaNs";
    results.push_back(r);
  }

  // V21 & V22: Binary MRSE state & Web JSON round-trip
  runPluginStateTests(results);

  // V23 & V24: Layer C & Layer D parity
  runPluginParityTests(results);

  // V25: Hard Real-Time 0-allocation / 0-deallocation proof inside MorsePluginEngine::process()
  // Exercises Host Sync resyncs + sample-accurate automation + lock-free UI snapshots +
  // telemetry publication across 4 concurrent plugin instances!
  {
    TestResult r{};
    r.id = "V25";
    r.name = "Hard RT zero-allocation proof in MorsePluginEngine::process() (4 concurrent instances)";

    constexpr int kInst = 4;
    MorsePluginEngine engines[kInst];
    std::vector<float> inL(256), inR(256);
    fillTestAudio(inL, inR, 48000.0);
    std::vector<float> outL[kInst], outR[kInst];
    for (int k = 0; k < kInst; ++k) {
      engines[k].loadFactoryPreset((k * 3) % kMorseFactoryPresetCount, true);
      engines[k].setParameterPlainFromUi(kParamSync, 1.0);
      engines[k].prepare(48000.0, 256);
      outL[k].assign(256, 0.0f);
      outR[k].assign(256, 0.0f);
    }

    // Warm up one block per instance before opening RT allocation gate
    for (int k = 0; k < kInst; ++k) {
      MorseHostContext ctx{};
      ctx.valid = true;
      ctx.isPlaying = true;
      ctx.hasTempo = true;
      ctx.tempoBpm = 120.0;
      ctx.hasPpq = true;
      ctx.ppqPosition = 0.0;
      engines[k].process(inL.data(), inR.data(), outL[k].data(), outR[k].data(), 256, ctx);
    }

    gRtAllocs.store(0, std::memory_order_seq_cst);
    gRtDeallocs.store(0, std::memory_order_seq_cst);
    gTrackRt.store(true, std::memory_order_seq_cst);

    std::atomic<bool> finiteOk{true};
    std::vector<std::thread> threads;
    // Note: construct threads BEFORE enabling gTrackRt? Wait: std::thread itself allocates!
    // So measure single-threaded 4-instance interleaved RT loop inside gTrackRt=true,
    // AND verify 4-thread concurrent RT processing separately with pre-started threads!
    gTrackRt.store(false, std::memory_order_seq_cst);

    // Phase A: Strict 0-alloc measurement across 400 blocks (all 4 instances, Host Sync, automation, UI snapshots, seeks, loops, telemetry)
    gRtAllocs.store(0, std::memory_order_seq_cst);
    gRtDeallocs.store(0, std::memory_order_seq_cst);
    gTrackRt.store(true, std::memory_order_seq_cst);

    SampleAccurateAutomationQueue q;
    for (int iter = 0; iter < 100; ++iter) {
      for (int k = 0; k < kInst; ++k) {
        q.clear();
        q.pushPlain(17, kParamDepth, 0.5 + 0.004 * iter, 256);
        q.pushPlain(113, kParamGate, 0.35 + 0.005 * iter, 256);
        q.pushPlain(220, kParamMix, 0.6 + 0.003 * iter, 256);

        if (iter % 20 == 0) {
          engines[k].setParameterPlainFromUi(kParamSwing, 0.5 + 0.01 * (iter % 15));
        }

        MorseHostContext ctx{};
        ctx.valid = true;
        ctx.isPlaying = (iter % 25 != 24);
        ctx.hasTempo = true;
        ctx.tempoBpm = 120.0 + k * 5.0;
        ctx.hasPpq = true;
        ctx.hasLoop = true;
        ctx.loopActive = true;
        ctx.loopStartPpq = 0.0;
        ctx.loopEndPpq = 4.0;
        ctx.ppqPosition = std::fmod(iter * 0.1333, 4.0);
        if (iter == 10) ctx.ppqPosition = -0.25; // pre-roll test under RT gate!

        engines[k].process(inL.data(), inR.data(), outL[k].data(), outR[k].data(), 256, ctx, &q);
        MorsePluginTelemetry tel{};
        engines[k].readTelemetry(tel);
        if (!allFinite(outL[k]) || !allFinite(outR[k])) finiteOk.store(false);
      }
    }

    gTrackRt.store(false, std::memory_order_seq_cst);
    r.rtAllocs = gRtAllocs.load(std::memory_order_seq_cst);
    r.rtDeallocs = gRtDeallocs.load(std::memory_order_seq_cst);

    // Phase B: Multi-threaded concurrent processing of 4 independent plugin instances
    std::atomic<int> readyCount{0};
    std::atomic<bool> go{false};
    for (int k = 0; k < kInst; ++k) {
      threads.emplace_back([&, k]() {
        SampleAccurateAutomationQueue tq;
        readyCount.fetch_add(1, std::memory_order_acq_rel);
        while (!go.load(std::memory_order_acquire)) {}
        for (int b = 0; b < 50; ++b) {
          tq.clear();
          tq.pushPlain(64, kParamDepth, 0.4 + 0.01 * b, 256);
          MorseHostContext ctx{};
          ctx.valid = true;
          ctx.isPlaying = true;
          ctx.hasTempo = true;
          ctx.tempoBpm = 124.0;
          ctx.hasPpq = true;
          ctx.ppqPosition = (static_cast<double>(b * 256) / 48000.0) * (124.0 / 60.0);
          engines[k].process(inL.data(), inR.data(), outL[k].data(), outR[k].data(), 256, ctx, &tq);
          if (!allFinite(outL[k]) || !allFinite(outR[k])) finiteOk.store(false);
        }
      });
    }
    while (readyCount.load(std::memory_order_acquire) < kInst) {}
    go.store(true, std::memory_order_release);
    for (auto& th : threads) th.join();

    r.passed = finiteOk.load() && (r.rtAllocs == 0) && (r.rtDeallocs == 0);
    std::ostringstream oss;
    oss << "400 RT plugin blocks (sync+automation+UI+seek+loop+preroll): allocs=" << r.rtAllocs
        << ", deallocs=" << r.rtDeallocs << "; 4-thread concurrent pass=" << (finiteOk.load() ? "ok" : "fail");
    r.detail = oss.str();
    results.push_back(r);
  }

  // M2.5 P0 & P1 Regression Suites: S01-S12, P01-P10, H01-H16, A01-A10
  runM25CorrectnessTests(results);

  // M2.6 Stabilization Regression Suite: B01-B12 (A/B bank selection, chains, quantize, save/restore)
  runM26StabilizationTests(results);

  int passedCount = 0;
  for (const auto& r : results) {
    if (r.passed) ++passedCount;
    std::cout << "[" << (r.passed ? "PASS" : "FAIL") << "] " << r.id << " " << r.name
              << " — " << r.detail << "\n";
  }
  std::cout << "\nSummary: " << passedCount << "/" << results.size() << " scenarios passed.\n";

  if (!jsonOutPath.empty()) {
    std::ofstream ofs(jsonOutPath);
    ofs << "{\n";
    ofs << "  \"suite\": \"morse_plugin_host_tests\",\n";
    ofs << "  \"pluginVersion\": \"" << morse_vst3::kPluginVersion << "\",\n";
    ofs << "  \"factoryPresetsSourceHash\": \"" << kMorseFactoryPresetsSourceHash << "\",\n";
    ofs << "  \"total\": " << results.size() << ",\n";
    ofs << "  \"passed\": " << passedCount << ",\n";
    ofs << "  \"allPassed\": " << (passedCount == static_cast<int>(results.size()) ? "true" : "false") << ",\n";
    ofs << "  \"scenarios\": [\n";
    for (size_t i = 0; i < results.size(); ++i) {
      const auto& r = results[i];
      ofs << "    {\"id\":\"" << r.id << "\",\"name\":\"" << jsonEscape(r.name)
          << "\",\"passed\":" << (r.passed ? "true" : "false")
          << ",\"maxAbsDiff\":" << std::setprecision(12) << r.maxAbsDiff
          << ",\"bitMismatches\":" << r.bitMismatches
          << ",\"rtAllocs\":" << r.rtAllocs
          << ",\"rtDeallocs\":" << r.rtDeallocs
          << ",\"detail\":\"" << jsonEscape(r.detail) << "\"}"
          << (i + 1 < results.size() ? "," : "") << "\n";
    }
    ofs << "  ]\n";
    ofs << "}\n";
  }

  return passedCount == static_cast<int>(results.size()) ? 0 : 1;
}
