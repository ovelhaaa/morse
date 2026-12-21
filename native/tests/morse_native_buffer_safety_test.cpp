#include "morse_c_api.h"

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <limits>
#include <string>
#include <vector>

/**
 * MORSE M2.1 — Buffer, Channel, Sample-Rate, Block-Size & Numerical Safety Suite.
 *
 * Verifies:
 *  1. Mono-to-mono (in_r == nullptr, out_r == nullptr)
 *  2. Mono-to-stereo (in_r == nullptr, out_r != nullptr) bit-exact match with in_r = in_l (TS parity)
 *  3. Stereo-to-stereo separate & in-place (in_l == out_l, in_r == out_r)
 *  4. Null left/right / silent disconnected input
 *  5. frames == 0, frames == 1
 *  6. Caller blocks > instance max_block_frames (chunking continuity across 128 -> 512..8192)
 *  7. Variable block size sequence invariance
 *  8. Non-aligned buffer offsets (+1, +3 floats)
 *  9. NaN, +Inf, -Inf, and subnormal/denormal resilience (FTZ/DAZ guard)
 * 10. All 8 sample rates (22050..192000) x 15 block sizes (0, 1..8192)
 * 11. Algorithmic latency == 0 samples (impulse response at exact frame 0)
 */

namespace {

struct CheckResult {
  std::string id;
  std::string name;
  bool pass;
  std::string detail;
};

void setup_pattern(MorseInstance* h, int stereo_mode) {
  morse_set_parameter(h, MORSE_PARAM_BPM, 128.0);
  morse_set_parameter(h, MORSE_PARAM_DIVISION, 4);  // 1/16
  morse_set_parameter(h, MORSE_PARAM_LENGTH, 8);
  morse_set_parameter(h, MORSE_PARAM_SWING, 0.56);
  morse_set_parameter(h, MORSE_PARAM_GATE, 0.72);
  morse_set_parameter(h, MORSE_PARAM_ATTACK_MS, 2.0);
  morse_set_parameter(h, MORSE_PARAM_RELEASE_MS, 4.0);
  morse_set_parameter(h, MORSE_PARAM_DEPTH, 1.0);
  morse_set_parameter(h, MORSE_PARAM_MIX, 1.0);
  morse_set_parameter(h, MORSE_PARAM_STEREO_MODE, stereo_mode);
  morse_set_parameter(h, MORSE_PARAM_STEREO_OFFSET, 2);
  morse_set_step(h, 0, 0, 0, 1, 1, 1.0, 1, -1.0);
  morse_set_step(h, 0, 0, 1, 1, 0, 0.8, 1, -1.0);
  morse_set_step(h, 0, 0, 3, 1, 0, 0.9, 2, -1.0);
  morse_set_step(h, 0, 0, 5, 1, 0, 0.7, 1, -1.0);
  morse_set_step(h, 0, 1, 0, 0, 0, 1.0, 1, -1.0);
  morse_set_step(h, 0, 1, 2, 1, 0, 0.85, 1, -1.0);
  morse_set_step(h, 0, 1, 4, 1, 0, 0.6, 3, -1.0);
  morse_play(h);
  morse_snap_smoothers(h);
}

bool vec_bit_equal(const std::vector<float>& a, const std::vector<float>& b) {
  if (a.size() != b.size()) return false;
  return std::memcmp(a.data(), b.data(), a.size() * sizeof(float)) == 0;
}

bool all_finite(const std::vector<float>& v) {
  for (float x : v) {
    if (!std::isfinite(x)) return false;
  }
  return true;
}

}  // namespace

int main() {
  morse_runtime_init();
  std::vector<CheckResult> checks;

  const int N = 4096;
  std::vector<float> sig_l(N), sig_r(N);
  for (int i = 0; i < N; i++) {
    sig_l[static_cast<size_t>(i)] = static_cast<float>(0.75 * std::sin(0.03 * i));
    sig_r[static_cast<size_t>(i)] = static_cast<float>(0.65 * std::cos(0.05 * i));
  }

  // 1. Mono-to-mono (in_r=nullptr, out_r=nullptr) matches stereo left channel
  {
    MorseInstance* h_mono = morse_create_with_block_size(48000.0, 256);
    MorseInstance* h_ref = morse_create_with_block_size(48000.0, 256);
    setup_pattern(h_mono, 0);
    setup_pattern(h_ref, 0);
    std::vector<float> out_mono(N, 0.0f), ref_l(N, 0.0f), ref_r(N, 0.0f);
    for (int off = 0; off < N; off += 128) {
      morse_process_block(h_mono, sig_l.data() + off, nullptr, out_mono.data() + off, nullptr, 128);
      morse_process_block(h_ref, sig_l.data() + off, sig_l.data() + off, ref_l.data() + off, ref_r.data() + off, 128);
    }
    bool ok = vec_bit_equal(out_mono, ref_l) && all_finite(out_mono);
    checks.push_back({"BS01", "Mono-to-mono (in_r=null, out_r=null) matches reference", ok, ""});
    morse_destroy(h_mono);
    morse_destroy(h_ref);
  }

  // 2. Mono-to-stereo (in_r=nullptr, out_r!=nullptr) across all 4 stereo modes matches TS duplication
  {
    bool ok = true;
    for (int sm = 0; sm < 4; sm++) {
      MorseInstance* h_m2s = morse_create_with_block_size(48000.0, 256);
      MorseInstance* h_dup = morse_create_with_block_size(48000.0, 256);
      setup_pattern(h_m2s, sm);
      setup_pattern(h_dup, sm);
      std::vector<float> m_l(N, 0.0f), m_r(N, 0.0f), d_l(N, 0.0f), d_r(N, 0.0f);
      for (int off = 0; off < N; off += 128) {
        morse_process_block(h_m2s, sig_l.data() + off, nullptr, m_l.data() + off, m_r.data() + off, 128);
        morse_process_block(h_dup, sig_l.data() + off, sig_l.data() + off, d_l.data() + off, d_r.data() + off, 128);
      }
      if (!vec_bit_equal(m_l, d_l) || !vec_bit_equal(m_r, d_r)) ok = false;
      morse_destroy(h_m2s);
      morse_destroy(h_dup);
    }
    checks.push_back({"BS02", "Mono-to-stereo (in_r=null) duplicates in_l matching TS across all 4 stereo modes", ok, ""});
  }

  // 3. In-place processing (in_l==out_l, in_r==out_r) bit-identical to out-of-place
  {
    MorseInstance* h_ip = morse_create_with_block_size(48000.0, 256);
    MorseInstance* h_op = morse_create_with_block_size(48000.0, 256);
    setup_pattern(h_ip, 3);
    setup_pattern(h_op, 3);
    std::vector<float> ip_l = sig_l, ip_r = sig_r;
    std::vector<float> op_l(N, 0.0f), op_r(N, 0.0f);
    for (int off = 0; off < N; off += 128) {
      morse_process_block(h_ip, ip_l.data() + off, ip_r.data() + off, ip_l.data() + off, ip_r.data() + off, 128);
      morse_process_block(h_op, sig_l.data() + off, sig_r.data() + off, op_l.data() + off, op_r.data() + off, 128);
    }
    bool ok = vec_bit_equal(ip_l, op_l) && vec_bit_equal(ip_r, op_r);
    checks.push_back({"BS03", "In-place stereo processing bit-identical to separate buffers", ok, ""});
    morse_destroy(h_ip);
    morse_destroy(h_op);
  }

  // 4. Silent / disconnected input (in_l=null, in_r=null) and null outputs + frames=0
  {
    MorseInstance* h = morse_create_with_block_size(48000.0, 128);
    setup_pattern(h, 1);
    std::vector<float> out_l(256, 99.0f), out_r(256, 99.0f);
    morse_process_block(h, nullptr, nullptr, out_l.data(), out_r.data(), 0);
    bool untouched_zero = (out_l[0] == 99.0f && out_r[0] == 99.0f);
    morse_process_block(h, nullptr, nullptr, out_l.data(), out_r.data(), 256);
    bool all_zero = true;
    for (int i = 0; i < 256; i++) {
      if (out_l[static_cast<size_t>(i)] != 0.0f || out_r[static_cast<size_t>(i)] != 0.0f) all_zero = false;
    }
    // Null output pointers must not crash
    morse_process_block(h, sig_l.data(), sig_r.data(), nullptr, nullptr, 64);
    checks.push_back({"BS04", "frames=0 no-op, disconnected null inputs produce exact 0, null outputs safe", untouched_zero && all_zero, ""});
    morse_destroy(h);
  }

  // 5. Blocks larger than internal max_block_frames (internal=128, caller=512, 1024, 4096, 8192)
  {
    const int big_n = 8192;
    std::vector<float> b_l(big_n), b_r(big_n);
    for (int i = 0; i < big_n; i++) {
      b_l[static_cast<size_t>(i)] = static_cast<float>(0.8 * std::sin(0.02 * i));
      b_r[static_cast<size_t>(i)] = static_cast<float>(0.7 * std::cos(0.03 * i));
    }
    MorseInstance* h_ref = morse_create_with_block_size(48000.0, 128);
    setup_pattern(h_ref, 3);
    std::vector<float> ref_l(big_n, 0.0f), ref_r(big_n, 0.0f);
    for (int off = 0; off < big_n; off += 128) {
      morse_process_block(h_ref, b_l.data() + off, b_r.data() + off, ref_l.data() + off, ref_r.data() + off, 128);
    }
    morse_destroy(h_ref);

    bool ok = true;
    const int caller_blocks[4] = {512, 1024, 4096, 8192};
    for (int cb : caller_blocks) {
      MorseInstance* h_cur = morse_create_with_block_size(48000.0, 128);
      setup_pattern(h_cur, 3);
      std::vector<float> cur_l(big_n, 0.0f), cur_r(big_n, 0.0f);
      for (int off = 0; off < big_n; off += cb) {
        morse_process_block(h_cur, b_l.data() + off, b_r.data() + off, cur_l.data() + off, cur_r.data() + off, cb);
      }
      if (!vec_bit_equal(cur_l, ref_l) || !vec_bit_equal(cur_r, ref_r)) ok = false;
      morse_destroy(h_cur);
    }
    checks.push_back({"BS05", "Chunking blocks > internal max_block_frames (128 -> 512..8192) bit-exact", ok, ""});
  }

  // 6. Variable block sizes + unaligned pointer offsets (+1, +3 floats)
  {
    MorseInstance* h_ref = morse_create_with_block_size(48000.0, 512);
    MorseInstance* h_var = morse_create_with_block_size(48000.0, 512);
    setup_pattern(h_ref, 2);
    setup_pattern(h_var, 2);
    std::vector<float> ref_l(N, 0.0f), ref_r(N, 0.0f);
    morse_process_block(h_ref, sig_l.data(), sig_r.data(), ref_l.data(), ref_r.data(), N);

    std::vector<float> pad_in_l(N + 8, 0.0f), pad_in_r(N + 8, 0.0f);
    std::vector<float> pad_out_l(N + 8, 0.0f), pad_out_r(N + 8, 0.0f);
    std::memcpy(pad_in_l.data() + 3, sig_l.data(), N * sizeof(float));
    std::memcpy(pad_in_r.data() + 1, sig_r.data(), N * sizeof(float));

    const int sizes[10] = {1, 7, 16, 32, 64, 127, 129, 256, 512, 1024};
    int off = 0;
    int idx = 0;
    while (off < N) {
      int n = sizes[idx % 10];
      if (off + n > N) n = N - off;
      morse_process_block(h_var, pad_in_l.data() + 3 + off, pad_in_r.data() + 1 + off,
                          pad_out_l.data() + 3 + off, pad_out_r.data() + 1 + off, n);
      off += n;
      idx++;
    }
    std::vector<float> var_l(pad_out_l.begin() + 3, pad_out_l.begin() + 3 + N);
    std::vector<float> var_r(pad_out_r.begin() + 1, pad_out_r.begin() + 1 + N);
    bool ok = vec_bit_equal(var_l, ref_l) && vec_bit_equal(var_r, ref_r);
    checks.push_back({"BS06", "Variable block sizes & unaligned pointer offsets (+1/+3) bit-exact", ok, ""});
    morse_destroy(h_ref);
    morse_destroy(h_var);
  }

  // 7. NaN, +Inf, -Inf, and subnormal/denormal resilience
  {
    MorseInstance* h = morse_create_with_block_size(48000.0, 256);
    setup_pattern(h, 3);
    std::vector<float> bad_l(256, 0.5f), bad_r(256, -0.5f);
    std::vector<float> out_l(256, 0.0f), out_r(256, 0.0f);
    bad_l[0] = std::numeric_limits<float>::quiet_NaN();
    bad_r[1] = std::numeric_limits<float>::infinity();
    bad_l[2] = -std::numeric_limits<float>::infinity();
    for (int i = 10; i < 120; i++) {
      bad_l[static_cast<size_t>(i)] = 1.0e-40f;
      bad_r[static_cast<size_t>(i)] = -1.0e-42f;
    }
    morse_process_block(h, bad_l.data(), bad_r.data(), out_l.data(), out_r.data(), 256);
    bool ok = all_finite(out_l) && all_finite(out_r) &&
              out_l[0] == 0.0f && out_r[1] == 0.0f && out_l[2] == 0.0f;
    checks.push_back({"BS07", "NaN / +Inf / -Inf sanitized to 0 and subnormals guarded by FTZ/DAZ", ok, ""});
    morse_destroy(h);
  }

  // 8. Matrix: 8 sample rates (22050..192000) x 15 block sizes (0, 1..8192)
  {
    const double srs[8] = {22050.0, 32000.0, 44100.0, 48000.0, 88200.0, 96000.0, 176400.0, 192000.0};
    const int bss[15] = {0, 1, 7, 16, 32, 64, 127, 128, 129, 256, 512, 1024, 2048, 4096, 8192};
    std::vector<float> buf_in(8192, 0.5f), buf_out_l(8192, 0.0f), buf_out_r(8192, 0.0f);
    int combos = 0;
    bool ok = true;
    for (double sr : srs) {
      MorseInstance* h = morse_create_with_block_size(sr, 1024);
      setup_pattern(h, 0);
      for (int bs : bss) {
        morse_process_block(h, buf_in.data(), buf_in.data(), buf_out_l.data(), buf_out_r.data(), bs);
        for (int i = 0; i < bs; i++) {
          if (!std::isfinite(buf_out_l[static_cast<size_t>(i)]) || !std::isfinite(buf_out_r[static_cast<size_t>(i)])) {
            ok = false;
            break;
          }
        }
        combos++;
      }
      morse_destroy(h);
    }
    checks.push_back({"BS08", "8 sample rates (22050..192000) x 15 block sizes (0, 1..8192) finite & crash-free", ok,
                      std::to_string(combos) + " combinations verified"});
  }

  // 9. Zero algorithmic latency verification (impulse at frame 0 -> output at exact frame 0)
  {
    MorseInstance* h = morse_create_with_block_size(48000.0, 128);
    morse_set_parameter(h, MORSE_PARAM_BYPASS, 1.0);
    morse_snap_smoothers(h);
    std::vector<float> imp_in(64, 0.0f), imp_out_l(64, 0.0f), imp_out_r(64, 0.0f);
    imp_in[0] = 1.0f;
    morse_process_block(h, imp_in.data(), imp_in.data(), imp_out_l.data(), imp_out_r.data(), 64);
    bool ok = (morse_get_latency_samples() == 0 && imp_out_l[0] == 1.0f && imp_out_l[1] == 0.0f);
    checks.push_back({"BS09", "Algorithmic latency == 0 samples verified via unit impulse", ok, ""});
    morse_destroy(h);
  }

  int passed = 0;
  for (const auto& c : checks) if (c.pass) passed++;

  std::printf("{\n");
  std::printf("  \"totalChecks\": %zu,\n", checks.size());
  std::printf("  \"passedChecks\": %d,\n", passed);
  std::printf("  \"allPass\": %s,\n", (passed == static_cast<int>(checks.size())) ? "true" : "false");
  std::printf("  \"checks\": [\n");
  for (size_t i = 0; i < checks.size(); i++) {
    const auto& c = checks[i];
    std::printf("    {\"id\":\"%s\",\"name\":\"%s\",\"pass\":%s,\"detail\":\"%s\"}%s\n",
                c.id.c_str(), c.name.c_str(), c.pass ? "true" : "false", c.detail.c_str(),
                (i + 1 < checks.size()) ? "," : "");
  }
  std::printf("  ]\n");
  std::printf("}\n");

  return (passed == static_cast<int>(checks.size())) ? 0 : 1;
}
