#include "morse_c_api.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <vector>

namespace {

int g_failures = 0;

void check(bool cond, const char* name, const char* detail = "") {
  if (cond) {
    std::printf("[PASS] %s\n", name);
  } else {
    std::printf("[FAIL] %s %s\n", name, detail);
    g_failures++;
  }
}

void test_section1_poc_smoke() {
  double sum = morse_poc_smoke();
  // Step 0 (6000) tied to Step 1 (gate 75% -> 4500 active): total active window ~10500 samples
  // with 1ms (48-sample) attack and release ramps -> sum close to 10452.
  bool ok = std::isfinite(sum) && sum > 10300.0 && sum < 10550.0;
  char buf[128];
  std::snprintf(buf, sizeof(buf), "(sum=%.6f)", sum);
  check(ok, "T1: Section 1 12000-sample PoC smoke (DC=1, tied steps 0->1)", buf);
}

void test_multi_instance_isolation() {
  MorseDspHandle* a = morse_create(48000.0);
  MorseDspHandle* b = morse_create(48000.0);
  check(a != nullptr && b != nullptr && a != b, "T2a: Two distinct instances created");
  if (!a || !b) return;

  // Instance A: step 0 enabled only, 4 steps, depth=1, mix=1
  morse_set_parameter(a, MORSE_PARAM_BPM, 120.0);
  morse_set_parameter(a, MORSE_PARAM_DIVISION, 4);  // 1/16
  morse_set_parameter(a, MORSE_PARAM_LENGTH, 4);
  morse_set_parameter(a, MORSE_PARAM_GATE, 0.5);
  morse_set_parameter(a, MORSE_PARAM_ATTACK_MS, 0.5);
  morse_set_parameter(a, MORSE_PARAM_RELEASE_MS, 0.5);
  morse_set_parameter(a, MORSE_PARAM_DEPTH, 1.0);
  morse_set_parameter(a, MORSE_PARAM_MIX, 1.0);
  morse_clear_bank_channel(a, 0, 0);
  morse_set_step(a, 0, 0, 0, 1, 0, 1.0, 1, -1.0);
  morse_play(a);
  morse_snap_smoothers(a);

  // Instance B: all steps muted, depth=1, mix=1 -> strictly silent
  morse_set_parameter(b, MORSE_PARAM_BPM, 150.0);
  morse_set_parameter(b, MORSE_PARAM_DIVISION, 4);
  morse_set_parameter(b, MORSE_PARAM_LENGTH, 8);
  morse_set_parameter(b, MORSE_PARAM_DEPTH, 1.0);
  morse_set_parameter(b, MORSE_PARAM_MIX, 1.0);
  morse_clear_bank_channel(b, 0, 0);
  morse_play(b);
  morse_snap_smoothers(b);

  std::vector<float> in(2048, 1.0f);
  std::vector<float> out_al(2048, 0.0f), out_ar(2048, 0.0f);
  std::vector<float> out_bl(2048, 0.0f), out_br(2048, 0.0f);

  morse_process_block(a, in.data(), in.data(), out_al.data(), out_ar.data(), 2048);
  morse_process_block(b, in.data(), in.data(), out_bl.data(), out_br.data(), 2048);

  bool a_active = out_al[500] > 0.99f && std::fabs(out_al[500] - out_ar[500]) < 1e-6f;
  bool b_silent = true;
  for (float v : out_bl) {
    if (v != 0.0f) {
      b_silent = false;
      break;
    }
  }
  check(a_active && b_silent, "T2b: Multi-instance isolation (A active, B strictly silent)");

  morse_destroy(a);
  morse_destroy(b);
}

void test_capacity_and_lifecycle_stress() {
  const int max_n = morse_max_instances();
  if (max_n > 0) {
    std::vector<MorseDspHandle*> handles(static_cast<size_t>(max_n), nullptr);
    bool all_ok = true;
    for (int i = 0; i < max_n; i++) {
      handles[static_cast<size_t>(i)] = morse_create(48000.0);
      if (!handles[static_cast<size_t>(i)]) all_ok = false;
    }
    MorseDspHandle* overflow = morse_create(48000.0);
    check(all_ok && overflow == nullptr, "T3a: Fixed slot capacity enforced cleanly");
    if (overflow) morse_destroy(overflow);
    for (int i = 0; i < max_n; i++) {
      morse_destroy(handles[static_cast<size_t>(i)]);
    }
  } else {
    // ABI v2: max_instances == 0 means unlimited opaque heap handles.
    // Verify 32 simultaneous distinct instances (> legacy 16-slot limit) create & destroy cleanly.
    constexpr int kUnlimitedBurst = 32;
    std::vector<MorseDspHandle*> handles(kUnlimitedBurst, nullptr);
    bool all_ok = true;
    for (int i = 0; i < kUnlimitedBurst; i++) {
      handles[static_cast<size_t>(i)] = morse_create(48000.0);
      if (!handles[static_cast<size_t>(i)]) all_ok = false;
      for (int j = 0; j < i; j++) {
        if (handles[static_cast<size_t>(j)] == handles[static_cast<size_t>(i)]) all_ok = false;
      }
    }
    check(all_ok, "T3a: Unlimited v2 handles — 32 simultaneous distinct instances created cleanly");
    for (int i = 0; i < kUnlimitedBurst; i++) {
      morse_destroy(handles[static_cast<size_t>(i)]);
    }
  }

  // 50 create -> process -> telemetry -> destroy cycles
  bool stress_ok = true;
  std::vector<float> in(128, 0.5f), out_l(128, 0.0f), out_r(128, 0.0f);
  for (int cycle = 0; cycle < 50; cycle++) {
    MorseDspHandle* h = morse_create(48000.0);
    if (!h) {
      stress_ok = false;
      break;
    }
    morse_set_step(h, 0, 0, 0, 1, 0, 1.0, 1, -1.0);
    morse_play(h);
    morse_snap_smoothers(h);
    morse_process_block(h, in.data(), in.data(), out_l.data(), out_r.data(), 128);
    morse_fill_telemetry(h);
    if (!std::isfinite(out_l[64]) || !std::isfinite(morse_get_telemetry_out_peak_l(h))) {
      stress_ok = false;
    }
    morse_destroy(h);
  }
  check(stress_ok, "T3b: 50 create/process/telemetry/destroy lifecycle cycles");
}

void test_nan_inf_and_edge_inputs() {
  MorseDspHandle* h = morse_create(48000.0);
  check(h != nullptr, "T4a: Instance created for NaN/Inf resilience test");
  if (!h) return;

  morse_set_step(h, 0, 0, 0, 1, 0, 1.0, 2, -1.0);
  morse_play(h);

  std::vector<float> in_l(256, 0.5f), in_r(256, -0.5f);
  in_l[17] = std::numeric_limits<float>::quiet_NaN();
  in_r[42] = std::numeric_limits<float>::infinity();
  in_l[99] = -std::numeric_limits<float>::infinity();
  std::vector<float> out_l(256, 0.0f), out_r(256, 0.0f);

  bool finite_ok = true;
  for (int iter = 0; iter < 20; iter++) {
    morse_set_parameter(
      h,
      MORSE_PARAM_BPM,
      (iter % 2 == 0) ? (30.0 + iter * 10.0) : std::numeric_limits<double>::quiet_NaN()
    );
    morse_set_parameter(h, MORSE_PARAM_GATE, (iter % 3 == 0) ? 0.01 : 1.0);
    morse_set_parameter(h, MORSE_PARAM_OUTPUT_DB, (iter % 2 == 0) ? 12.0 : -24.0);
    morse_process_block(h, in_l.data(), in_r.data(), out_l.data(), out_r.data(), 256);
    for (int i = 0; i < 256; i++) {
      if (!std::isfinite(out_l[static_cast<size_t>(i)]) ||
          !std::isfinite(out_r[static_cast<size_t>(i)])) {
        finite_ok = false;
      }
    }
  }
  check(finite_ok, "T4b: NaN/Inf audio and parameter mutations yield 100% finite output");

  // Null / zero-frame / null-destroy guards (v2 opaque heap handles: single destroy, null destroy is no-op)
  morse_process_block(nullptr, in_l.data(), in_r.data(), out_l.data(), out_r.data(), 128);
  morse_process_block(h, in_l.data(), in_r.data(), out_l.data(), out_r.data(), 0);
  morse_destroy(nullptr);
  morse_destroy(h);
  h = nullptr;
  morse_destroy(h);
  check(true, "T4c: Null handle, zero-frame, and null-destroy safety");
}

}  // namespace

int main() {
  std::printf("=== MORSE Native C++20 Runner (GeaStack M1) ===\n");
  morse_runtime_init();
  check(morse_runtime_is_initialized() == 1, "T0: GeaStack runtime initialized");

  test_section1_poc_smoke();
  test_multi_instance_isolation();
  test_capacity_and_lifecycle_stress();
  test_nan_inf_and_edge_inputs();

  std::printf("=== Native Runner Complete: %d failure(s) ===\n", g_failures);
  return g_failures == 0 ? 0 : 1;
}
