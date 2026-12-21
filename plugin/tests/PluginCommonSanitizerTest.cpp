#include "MorseAtomicSnapshot.h"
#include "MorseAutomation.h"
#include "MorseFactoryPresets.h"
#include "MorseHostSync.h"
#include "MorseParameterDefinitions.h"
#include "MorsePluginState.h"

#include <atomic>
#include <cassert>
#include <cmath>
#include <iostream>
#include <thread>
#include <vector>

using namespace morse_plugin;

int main() {
  // 1. Parameter definitions, formatting, and string-to-value parsing across extreme & NaN/Inf inputs
  for (int32_t i = 0; i < kNumPluginParameters; ++i) {
    const uint32_t id = paramIndexToId(i);
    const double a = normalizedToPlain(id, -1.0);
    const double b = normalizedToPlain(id, 2.0);
    const double c = normalizedToPlain(id, NAN);
    assert(std::isfinite(a) && std::isfinite(b) && std::isfinite(c));
    char buf[128];
    formatPlainValue(id, a, buf, sizeof(buf));
    double parsed = 0.0;
    assert(parsePlainValue(id, buf, parsed));
    assert(std::isfinite(parsed));
    formatPlainValue(id, b, buf, sizeof(buf));
    assert(parsePlainValue(id, buf, parsed));
    assert(std::isfinite(parsed));
  }
  {
    double bad = 0.0;
    assert(!parsePlainValue(kParamDivision, "", bad));
    assert(!parsePlainValue(kParamDivision, "   ", bad));
    assert(!parsePlainValue(kParamDivision, "not-a-value", bad));
  }

  // 2. Host Sync math across negative PPQ, odd lengths, swing, chains, and sub-block segments
  HostSyncTracker tracker;
  for (int i = -10; i < 200; ++i) {
    MorseHostContext ctx{};
    ctx.valid = true;
    ctx.isPlaying = (i % 40 != 0);
    ctx.hasTempo = true;
    ctx.tempoBpm = 120.0 + (i % 7) * 5.0;
    ctx.hasPpq = true;
    ctx.ppqPosition = static_cast<double>(i) * 0.125;
    auto dec = tracker.evaluate(true, ctx, 120.0, 4, 7, 0.66, 5, 0, 48000.0, 64);
    assert(dec.position.stepIndex >= 0 && dec.position.stepIndex < 7);
    assert(dec.position.stepSampleCursor >= 0.0);
  }

  // 3. Automation queue: same-frame coalescing AND 4096-event deterministic overflow
  SampleAccurateAutomationQueue q;
  q.clear();
  for (int i = 0; i < 300; ++i) {
    q.pushNormalized((299 - i) % 128, kParamDepth, 0.5, 128);
  }
  assert(q.count() == 128);
  assert(q.overflowCount() == 0);
  assert(q.coalescedCount() == 172);
  q.sortBySampleOffset();
  for (int i = 1; i < q.count(); ++i) {
    assert(q.at(i - 1).sampleOffset <= q.at(i).sampleOffset);
  }

  q.clear();
  for (int i = 0; i < 4096; ++i) {
    const uint32_t pid = paramIndexToId(i % kNumPluginParameters);
    q.pushNormalized(i % 2048, pid, static_cast<double>(i % 100) / 99.0, 2048);
  }
  assert(q.overflowCount() > 0);
  assert(q.count() <= SampleAccurateAutomationQueue::kMaxBlockEvents);
  q.sortBySampleOffset();
  for (int i = 1; i < q.count(); ++i) {
    assert(q.at(i - 1).sampleOffset <= q.at(i).sampleOffset);
  }
  for (int p = 0; p < kNumPluginParameters; ++p) {
    assert(q.hasLatestForParam(p));
  }

  // 4. Binary MRSE state + Web JSON round-trip & corruption fuzzing
  MorsePluginStateData st{};
  loadFactoryPresetIntoState(15, st);
  const auto bin = serializePluginStateBinary(st);
  MorsePluginStateData loaded{};
  assert(deserializePluginStateBinary(bin.data(), bin.size(), loaded) == StateLoadStatus::Ok);
  for (size_t trunc = 0; trunc < bin.size(); trunc += 73) {
    MorsePluginStateData tmp{};
    assert(deserializePluginStateBinary(bin.data(), trunc, tmp) != StateLoadStatus::Ok);
  }
  const std::string json = exportPluginStateToWebJson(st, "SanitizerTest");
  MorsePluginStateData jLoaded{};
  assert(importPluginStateFromWebJson(json, jLoaded));

  // 5. Concurrent bidirectional TripleBuffers (Control + PersistentAudioMirror) + TelemetryMailbox (TSan!)
  TripleBuffer<MorseControlSnapshot> ctrl;
  TripleBuffer<MorsePersistentAudioMirror> mirror;
  std::atomic<bool> hasMirror{false};
  AtomicTelemetryMailbox telBox;
  std::atomic<bool> stop{false};

  std::thread uiThread([&]() {
    uint64_t lastMirrorCommit = 0;
    for (uint64_t g = 1; g <= 30000; ++g) {
      auto& wb = ctrl.writeBuffer();
      wb.generation = g;
      wb.patternRevision = g;
      wb.paramRevisions[0] = g;
      wb.plainParams[0] = static_cast<double>(g % 2);
      wb.plainParams[2] = 100.0 + static_cast<double>(g % 100);
      ctrl.publish();

      if (hasMirror.load(std::memory_order_acquire) && mirror.consume()) {
        const auto& rb = mirror.readBuffer();
        assert(rb.commitSeq >= lastMirrorCommit);
        lastMirrorCommit = rb.commitSeq;
      }

      MorsePluginTelemetry t{};
      telBox.read(t);
    }
    stop.store(true, std::memory_order_release);
  });

  std::thread audioThread([&]() {
    uint64_t lastGen = 0;
    uint64_t commitSeq = 0;
    int32_t iter = 0;
    while (!stop.load(std::memory_order_acquire)) {
      if (ctrl.consume()) {
        const auto& rb = ctrl.readBuffer();
        assert(rb.generation >= lastGen);
        lastGen = rb.generation;
      }
      auto& mw = mirror.writeBuffer();
      mw.commitSeq = ++commitSeq;
      mw.paramAudioSeq[8] = commitSeq;
      mw.persistentParams[8] = 0.5;
      mirror.publish();
      hasMirror.store(true, std::memory_order_release);

      MorsePluginTelemetry t{};
      t.stepIndex = iter % 16;
      t.cycleCount = iter / 16;
      telBox.publish(t);
      ++iter;
    }
  });

  uiThread.join();
  audioThread.join();

  std::cout << "[PASS] PluginCommonSanitizerTest (params+parse, HostSync, dense automation, state/JSON, concurrent bidirectional TripleBuffers + TelemetryMailbox)\n";
  return 0;
}
