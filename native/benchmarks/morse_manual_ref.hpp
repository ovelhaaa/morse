#pragma once

/**
 * Minimal manual C++20 reference implementation for MORSE DSP benchmark comparison.
 *
 * Scope (explicitly narrow, NOT a replacement for canonical TypeScript DSP):
 *   - Stereo mode: Linked
 *   - Steps: 16 steps (single active bank)
 *   - Shape: Smooth (raised-cosine S-curve)
 *   - Supports simple ties & ratchets, gate, attack/release, depth, mix, output gain,
 *     optional peak/RMS/scope metering — matching canonical MorseProcessor math so
 *     benchmark comparisons are verified against GeaStack output before timing.
 */

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace morse_ref {

constexpr int kMaxSteps = 16;
constexpr int kScopeSize = 128;
constexpr double kPi = 3.14159265358979323846;

struct RefStep {
  uint8_t enabled = 0;
  uint8_t tie_to_next = 0;
  float level = 1.0f;
  uint8_t ratchet = 1;
  float gate_override = -1.0f;
};

struct RefSmoother {
  double current = 0.0;
  double target = 0.0;
  double coeff = 0.0;

  void configure(double sr, double time_ms) {
    if (time_ms <= 0.0) {
      coeff = 0.0;
    } else {
      coeff = std::exp(-1.0 / (sr * (time_ms * 0.001)));
    }
  }

  void snap(double v) {
    current = v;
    target = v;
  }

  inline double next() {
    current = target + (current - target) * coeff;
    return current;
  }
};

class ManualMorseLinkedRef {
 public:
  explicit ManualMorseLinkedRef(double sr) : sr_(sr > 0.0 ? sr : 48000.0) {
    depth_smoother_.configure(sr_, 8.0);
    mix_smoother_.configure(sr_, 8.0);
    out_gain_smoother_.configure(sr_, 8.0);
    bypass_smoother_.configure(sr_, 10.0);
    panic_smoother_.configure(sr_, 4.0);
    depth_smoother_.snap(1.0);
    mix_smoother_.snap(1.0);
    out_gain_smoother_.snap(1.0);
    bypass_smoother_.snap(1.0);
    panic_smoother_.snap(1.0);
    recalc_clock();
  }

  void set_params(
    double bpm,
    double beats_per_step,
    int length,
    double swing,
    double gate,
    double attack_ms,
    double release_ms,
    double depth,
    double mix,
    double output_db,
    bool metering_enabled
  ) {
    bpm_ = bpm;
    beats_per_step_ = beats_per_step;
    length_ = std::clamp(length, 1, kMaxSteps);
    swing_ = std::clamp(swing, 0.5, 0.75);
    gate_ = std::clamp(gate, 0.01, 1.0);
    attack_sec_ = std::clamp(attack_ms, 0.1, 150.0) * 0.001;
    release_sec_ = std::clamp(release_ms, 0.1, 250.0) * 0.001;
    depth_smoother_.snap(std::clamp(depth, 0.0, 1.0));
    mix_smoother_.snap(std::clamp(mix, 0.0, 1.0));
    out_gain_smoother_.snap(std::pow(10.0, std::clamp(output_db, -24.0, 12.0) / 20.0));
    metering_enabled_ = metering_enabled;
    recalc_clock();
  }

  void set_step(int idx, bool enabled, bool tie, float level, int ratchet, float gate_ovr) {
    if (idx < 0 || idx >= kMaxSteps) return;
    steps_[static_cast<size_t>(idx)] = RefStep{
      static_cast<uint8_t>(enabled ? 1 : 0),
      static_cast<uint8_t>(tie ? 1 : 0),
      level,
      static_cast<uint8_t>(std::clamp(ratchet, 1, 4)),
      gate_ovr
    };
  }

  void reset() {
    current_step_ = 0;
    sample_in_step_ = 0.0;
    cycle_count_ = 0;
    in_peak_l_ = in_peak_r_ = out_peak_l_ = out_peak_r_ = 0.0;
    in_rms_sq_l_ = in_rms_sq_r_ = out_rms_sq_l_ = out_rms_sq_r_ = 0.0;
    rms_count_ = 0;
    scope_write_ = 0;
    scope_decim_ = 0;
  }

  void process_block(const float* in_l, const float* in_r, float* out_l, float* out_r, int32_t frames) {
    for (int32_t i = 0; i < frames; i++) {
      const double raw_l = in_l[i];
      const double raw_r = in_r[i];
      const double x_l = std::isfinite(raw_l) ? raw_l : 0.0;
      const double x_r = std::isfinite(raw_r) ? raw_r : 0.0;

      const double env = evaluate_step_env();
      const double depth = depth_smoother_.next();
      const double mix = mix_smoother_.next();
      const double out_gain = out_gain_smoother_.next();
      const double active_mix = bypass_smoother_.next();
      const double panic_mute = panic_smoother_.next();

      const double mod_gain = 1.0 - depth * (1.0 - env);
      const double wet_gain = (1.0 - mix) + mix * mod_gain;
      const double eff_gain = (1.0 - active_mix) + active_mix * wet_gain;
      const double total_gain = eff_gain * out_gain * panic_mute;

      const double y_l = x_l * total_gain;
      const double y_r = x_r * total_gain;
      out_l[i] = static_cast<float>(y_l);
      out_r[i] = static_cast<float>(y_r);

      if (metering_enabled_) {
        const double al = std::fabs(x_l);
        const double ar = std::fabs(x_r);
        const double ol = std::fabs(y_l);
        const double or_ = std::fabs(y_r);
        if (al > in_peak_l_) in_peak_l_ = al;
        if (ar > in_peak_r_) in_peak_r_ = ar;
        if (ol > out_peak_l_) out_peak_l_ = ol;
        if (or_ > out_peak_r_) out_peak_r_ = or_;
        in_rms_sq_l_ += x_l * x_l;
        in_rms_sq_r_ += x_r * x_r;
        out_rms_sq_l_ += y_l * y_l;
        out_rms_sq_r_ += y_r * y_r;
        rms_count_++;
        scope_decim_++;
        if (scope_decim_ >= scope_decim_factor_) {
          scope_decim_ = 0;
          scope_l_[static_cast<size_t>(scope_write_)] = static_cast<float>(env);
          scope_r_[static_cast<size_t>(scope_write_)] = static_cast<float>(env);
          scope_write_ = (scope_write_ + 1) % kScopeSize;
        }
      }

      advance_sample();
    }
  }

 private:
  void recalc_clock() {
    nominal_step_samples_ = (60.0 / bpm_) * beats_per_step_ * sr_;
    scope_decim_factor_ = std::max(1, static_cast<int>(std::round(sr_ / 600.0)));
  }

  inline double step_duration_samples(int idx) const {
    if (length_ <= 1) return nominal_step_samples_;
    if (idx == length_ - 1 && (length_ & 1) == 1) return nominal_step_samples_;
    return (idx & 1) == 0 ? nominal_step_samples_ * (2.0 * swing_)
                          : nominal_step_samples_ * (2.0 * (1.0 - swing_));
  }

  static inline double shape_smooth(double t) {
    if (t <= 0.0) return 0.0;
    if (t >= 1.0) return 1.0;
    return 0.5 - 0.5 * std::cos(kPi * t);
  }

  inline double evaluate_step_env() const {
    const int idx = current_step_;
    const RefStep& cur = steps_[static_cast<size_t>(idx)];
    if (!cur.enabled) return 0.0;

    const double step_dur = step_duration_samples(idx) / sr_;
    const double local_time = sample_in_step_ / sr_;
    const int prev_idx = (idx - 1 + length_) % length_;
    const int next_idx = (idx + 1) % length_;
    const bool tied_from_prev = (steps_[static_cast<size_t>(prev_idx)].enabled != 0) &&
                                (steps_[static_cast<size_t>(prev_idx)].tie_to_next != 0);
    const bool tied_to_next = (cur.tie_to_next != 0) &&
                              (steps_[static_cast<size_t>(next_idx)].enabled != 0);

    if (cur.ratchet > 1 && !tied_from_prev && !tied_to_next) {
      const double sub_dur = step_dur / static_cast<double>(cur.ratchet);
      int sub_idx = static_cast<int>(std::floor(local_time / sub_dur));
      if (sub_idx < 0) sub_idx = 0;
      if (sub_idx >= cur.ratchet) sub_idx = cur.ratchet - 1;
      const double sub_local = local_time - static_cast<double>(sub_idx) * sub_dur;
      const double gate = cur.gate_override >= 0.0f ? static_cast<double>(cur.gate_override) : gate_;
      const double active = sub_dur * std::clamp(gate, 0.01, 1.0);
      if (sub_local < 0.0 || sub_local >= active) return 0.0;
      double att = attack_sec_;
      double rel = release_sec_;
      if (att + rel > active && (att + rel) > 0.0) {
        const double sc = active / (att + rel);
        att *= sc;
        rel *= sc;
      }
      if (att > 0.0 && sub_local < att) return shape_smooth(sub_local / att) * cur.level;
      const double rel_start = active - rel;
      if (rel > 0.0 && sub_local >= rel_start) {
        return (1.0 - shape_smooth((sub_local - rel_start) / rel)) * cur.level;
      }
      return cur.level;
    }

    const double level = std::clamp(static_cast<double>(cur.level), 0.0, 1.0);
    const double gate = cur.gate_override >= 0.0f
      ? std::clamp(static_cast<double>(cur.gate_override), 0.01, 1.0)
      : std::clamp(gate_, 0.01, 1.0);

    // Case A: Standalone articulated step
    if (!tied_from_prev && !tied_to_next) {
      const double active = step_dur * gate;
      if (local_time < 0.0 || local_time >= active) return 0.0;
      double att = attack_sec_;
      double rel = release_sec_;
      if (att + rel > active && (att + rel) > 0.0) {
        const double sc = active / (att + rel);
        att *= sc;
        rel *= sc;
      }
      if (att > 0.0 && local_time < att) return shape_smooth(local_time / att) * level;
      const double rel_start = active - rel;
      if (rel > 0.0 && local_time >= rel_start) {
        return (1.0 - shape_smooth((local_time - rel_start) / rel)) * level;
      }
      return level;
    }

    // Case B: Start of tied phrase
    if (!tied_from_prev && tied_to_next) {
      const double eff_att = std::min(std::max(0.0, attack_sec_), step_dur);
      if (eff_att > 0.0 && local_time < eff_att) {
        return shape_smooth(local_time / eff_att) * level;
      }
      return level;
    }

    const double prev_level = std::clamp(static_cast<double>(steps_[static_cast<size_t>(prev_idx)].level), 0.0, 1.0);

    // Case C: Middle of tied phrase
    if (tied_from_prev && tied_to_next) {
      if (std::fabs(level - prev_level) < 1e-6) return level;
      const double glide_dur = std::min(step_dur * 0.35, std::clamp(attack_sec_, 0.006, 0.04));
      if (glide_dur > 0.0 && local_time < glide_dur) {
        const double t = local_time / glide_dur;
        const double smooth = t * t * (3.0 - 2.0 * t);
        return prev_level + (level - prev_level) * smooth;
      }
      return level;
    }

    // Case D: End of tied phrase
    const double gate_dur = step_dur * gate;
    if (local_time >= gate_dur) return 0.0;
    const double eff_rel = std::min(std::max(0.0, release_sec_), gate_dur);
    const double rel_start = gate_dur - eff_rel;
    double cur_level = level;
    if (std::fabs(level - prev_level) >= 1e-6) {
      const double max_glide = std::max(0.001, std::min(step_dur * 0.35, rel_start));
      const double glide_dur = std::min(max_glide, std::clamp(attack_sec_, 0.006, 0.04));
      if (glide_dur > 0.0 && local_time < glide_dur) {
        const double t = local_time / glide_dur;
        const double smooth = t * t * (3.0 - 2.0 * t);
        cur_level = prev_level + (level - prev_level) * smooth;
      }
    }
    if (eff_rel > 0.0 && local_time >= rel_start) {
      return cur_level * (1.0 - shape_smooth((local_time - rel_start) / eff_rel));
    }
    return cur_level;
  }

  inline void advance_sample() {
    sample_in_step_ += 1.0;
    const double dur = step_duration_samples(current_step_);
    if (sample_in_step_ >= dur) {
      sample_in_step_ -= dur;
      current_step_++;
      if (current_step_ >= length_) {
        current_step_ = 0;
        cycle_count_++;
      }
    }
  }

  double sr_ = 48000.0;
  double bpm_ = 120.0;
  double beats_per_step_ = 0.25;
  int length_ = 16;
  double swing_ = 0.5;
  double gate_ = 0.75;
  double attack_sec_ = 0.002;
  double release_sec_ = 0.004;
  double nominal_step_samples_ = 6000.0;

  int current_step_ = 0;
  double sample_in_step_ = 0.0;
  int cycle_count_ = 0;

  RefSmoother depth_smoother_;
  RefSmoother mix_smoother_;
  RefSmoother out_gain_smoother_;
  RefSmoother bypass_smoother_;
  RefSmoother panic_smoother_;

  std::array<RefStep, kMaxSteps> steps_{};
  bool metering_enabled_ = false;
  double in_peak_l_ = 0.0, in_peak_r_ = 0.0, out_peak_l_ = 0.0, out_peak_r_ = 0.0;
  double in_rms_sq_l_ = 0.0, in_rms_sq_r_ = 0.0, out_rms_sq_l_ = 0.0, out_rms_sq_r_ = 0.0;
  int rms_count_ = 0;
  std::array<float, kScopeSize> scope_l_{};
  std::array<float, kScopeSize> scope_r_{};
  int scope_write_ = 0;
  int scope_decim_ = 0;
  int scope_decim_factor_ = 80;
};

}  // namespace morse_ref
