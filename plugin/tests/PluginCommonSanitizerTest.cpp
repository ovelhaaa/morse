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
  // 1. Parameter definitions & formatting across extreme & NaN/Inf inputs
  for (int32_t i = 0; i < kNumPluginParameters; ++i) {
    const uint32_t id = paramIndexToId(i);
    const double a = normalizedToPlain(id, -1.0);
    const double b = normalizedToPlain(id, 2.0);
    const double c = normalizedToPlain(id, NAN);
    assert(std::isfinite(a) && std::isfinite(b) && std::isfinite(c));
    char buf[64];
    formatPlainValue(id, a, buf, sizeof(buf));
    formatPlainValue(id, b, buf, sizeof(buf));
  }

  // 2. Host Sync math across negative PPQ, odd lengths, swing, chains
  HostSyncTracker tracker;
  for (int i = -10; i < 200; ++i) {
    MorseHostContext ctx{};
    ctx.valid = true;
    ctx.isPlaying = (i % 40 != 0);
    ctx.hasTempo = true;
    ctx.tempoBpm = 120.0 + (i % 7) * 5.0;
    ctx.hasPpq = true;
    ctx.ppqPosition = static_cast<double>(i) * 0.125;
    auto dec = tracker.evaluate(true, ctx, 120.0, 4, 7, 0.66, 5, 0, 48000.0, 128);
    assert(dec.position.stepIndex >= 0 && dec.position.stepIndex < 7);
    assert(dec.position.stepSampleCursor >= 0.0);
  }

  // 3. Automation queue sorting & overflow guard
  SampleAccurateAutomationQueue q;
  q.clear();
  for (int i = 0; i < 300; ++i) {
    q.pushNormalized((299 - i) % 128, kParamDepth, 0.5, 128);
  }
  assert(q.count() == SampleAccurateAutomationQueue::kMaxBlockEvents);
  assert(q.overflowCount() == 44);
  q.sortBySampleOffset();
  for (int i = 1; i < q.count(); ++i) {
    assert(q.at(i - 1).sampleOffset <= q.at(i).sampleOffset);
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

  // 5. Concurrent TripleBuffer + AtomicTelemetryMailbox stress (TSan target!)
  TripleBuffer<MorseControlSnapshot> ctrl;
  AtomicTelemetryMailbox telBox;
  std::atomic<bool> stop{false};

  std::thread uiThread([&]() {
    for (uint64_t g = 1; g <= 50000; ++g) {
      auto& wb = ctrl.writeBuffer();
      wb.generation = g;
      wb.plainParams[0] = static_cast<double>(g % 2);
      wb.plainParams[2] = 100.0 + static_cast<double>(g % 100);
      ctrl.publish();
      MorsePluginTelemetry t{};
      telBox.read(t);
    }
    stop.store(true, std::memory_order_release);
  });

  std::thread audioThread([&]() {
    uint64_t lastGen = 0;
    int32_t iter = 0;
    while (!stop.load(std::memory_order_acquire)) {
      if (ctrl.consume()) {
        const auto& rb = ctrl.readBuffer();
        assert(rb.generation >= lastGen);
        lastGen = rb.generation;
      }
      MorsePluginTelemetry t{};
      t.stepIndex = iter % 16;
      t.cycleCount = iter / 16;
      telBox.publish(t);
      ++iter;
    }
  });

  uiThread.join();
  audioThread.join();

  std::cout << "[PASS] PluginCommonSanitizerTest (params, HostSync, automation, state/JSON, concurrent TripleBuffer + TelemetryMailbox)\n";
  return 0;
}
