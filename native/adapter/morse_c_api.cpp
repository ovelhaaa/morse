#include "morse_c_api.h"
#include "morse_generated_binding.hpp"

#include <atomic>
#include <cstring>
#include <mutex>
#include <new>

#if defined(__SSE__) || defined(__x86_64__) || defined(_M_X64) || defined(_M_IX86_FP)
#include <xmmintrin.h>
#define MORSE_HAS_X86_SSE_DENORMAL_GUARD 1
#endif

void __gea_top_level();

struct MorseDspHandle {
  gea::Ref<MORSE_GEA_SLOT_TYPE> slot_ref;
  double sample_rate = 48000.0;
  int32_t max_block_frames = 0;
  float* in_l_ptr = nullptr;
  float* in_r_ptr = nullptr;
  float* out_l_ptr = nullptr;
  float* out_r_ptr = nullptr;
};

namespace {

constexpr int32_t kMaxBlockFrames = 4096;

std::once_flag g_runtime_once;
std::atomic<bool> g_runtime_initialized{false};

inline MORSE_GEA_API_STRUCT* api() noexcept {
  return MORSE_GEA_API_GLOBAL.get();
}

template <typename Fn, typename... Args>
inline auto invoke_gea(const Fn& fn, Args&&... args) {
  return fn.invoke(fn.environment, std::forward<Args>(args)...);
}

inline float* extract_typed_array_ptr(const gea::Ref<gea::TypedArray<float>>& ref) noexcept {
  if (!ref) {
    return nullptr;
  }
  return ref->data();
}

/* RAII FTZ (Flush-To-Zero) + DAZ (Denormals-Are-Zero) guard for x86/x86_64 audio callbacks.
 * Prevents CPU spikes on subnormal inputs without altering any normal IEEE-754 audio sample.
 */
struct ScopedDenormalGuard {
#if defined(MORSE_HAS_X86_SSE_DENORMAL_GUARD)
  unsigned int prev_mxcsr = 0;
  ScopedDenormalGuard() noexcept {
    prev_mxcsr = _mm_getcsr();
    constexpr unsigned int kFtzDazMask = 0x8040u;  // FTZ (bit 15) | DAZ (bit 6)
    _mm_setcsr(prev_mxcsr | kFtzDazMask);
  }
  ~ScopedDenormalGuard() noexcept {
    _mm_setcsr(prev_mxcsr);
  }
#else
  ScopedDenormalGuard() noexcept = default;
  ~ScopedDenormalGuard() noexcept = default;
#endif
};

}  // namespace

extern "C" {

void morse_runtime_init(void) {
  std::call_once(g_runtime_once, []() {
    __gea_top_level();
    g_runtime_initialized.store(true, std::memory_order_release);
  });
}

int morse_runtime_is_initialized(void) {
  return g_runtime_initialized.load(std::memory_order_acquire) ? 1 : 0;
}

int morse_abi_version(void) {
  return MORSE_C_API_VERSION;
}

int morse_max_instances(void) {
  return 0; /* 0 = unlimited opaque instance handles */
}

int morse_max_block_frames(void) {
  return kMaxBlockFrames;
}

int32_t morse_get_latency_samples(void) {
  return 0;
}

MorseDspHandle* morse_create_with_block_size(double sample_rate, int32_t max_block_frames) {
  morse_runtime_init();
  auto* a = api();
  if (!a) return nullptr;

  int32_t safe_frames = max_block_frames;
  if (safe_frames < 32) safe_frames = 32;
  if (safe_frames > kMaxBlockFrames) safe_frames = kMaxBlockFrames;

  auto slot = invoke_gea(a->createSlot, sample_rate, static_cast<double>(safe_frames));
  if (!slot) {
    return nullptr;
  }

  MorseDspHandle* h = new (std::nothrow) MorseDspHandle();
  if (!h) {
    return nullptr;
  }

  h->slot_ref = std::move(slot);
  h->sample_rate = invoke_gea(a->getSampleRate, h->slot_ref);
  h->max_block_frames = safe_frames;
  h->in_l_ptr = extract_typed_array_ptr(invoke_gea(a->getInL, h->slot_ref));
  h->in_r_ptr = extract_typed_array_ptr(invoke_gea(a->getInR, h->slot_ref));
  h->out_l_ptr = extract_typed_array_ptr(invoke_gea(a->getOutL, h->slot_ref));
  h->out_r_ptr = extract_typed_array_ptr(invoke_gea(a->getOutR, h->slot_ref));

  // Warm up internal refs on the creating thread (sets cycleBuffered on creating thread's
  // DipCache so subsequent audio-thread process() calls never touch DipCache or CycleState).
  invoke_gea(a->reset, h->slot_ref);

  if (!h->in_l_ptr || !h->in_r_ptr || !h->out_l_ptr || !h->out_r_ptr) {
    delete h;
    return nullptr;
  }
  return h;
}

MorseDspHandle* morse_create(double sample_rate) {
  return morse_create_with_block_size(sample_rate, kMaxBlockFrames);
}

int32_t morse_instance_max_block_frames(MorseDspHandle* handle) {
  return handle ? handle->max_block_frames : 0;
}

double morse_get_sample_rate(MorseDspHandle* handle) {
  return handle ? handle->sample_rate : 0.0;
}

void morse_destroy(MorseDspHandle* handle) {
  if (!handle) return;
  delete handle;
}

void morse_reset(MorseDspHandle* handle) {
  if (!handle || !handle->slot_ref) return;
  invoke_gea(api()->reset, handle->slot_ref);
}

void morse_restart(MorseDspHandle* handle) {
  if (!handle || !handle->slot_ref) return;
  invoke_gea(api()->restart, handle->slot_ref);
}

void morse_play(MorseDspHandle* handle) {
  if (!handle || !handle->slot_ref) return;
  invoke_gea(api()->play, handle->slot_ref);
}

void morse_pause(MorseDspHandle* handle) {
  if (!handle || !handle->slot_ref) return;
  invoke_gea(api()->pause, handle->slot_ref);
}

void morse_stop(MorseDspHandle* handle) {
  if (!handle || !handle->slot_ref) return;
  invoke_gea(api()->stop, handle->slot_ref);
}

void morse_panic(MorseDspHandle* handle) {
  if (!handle || !handle->slot_ref) return;
  invoke_gea(api()->panic, handle->slot_ref);
}

void morse_release_panic(MorseDspHandle* handle) {
  if (!handle || !handle->slot_ref) return;
  invoke_gea(api()->releasePanic, handle->slot_ref);
}

void morse_snap_smoothers(MorseDspHandle* handle) {
  if (!handle || !handle->slot_ref) return;
  invoke_gea(api()->snapSmoothers, handle->slot_ref);
}

void morse_select_bank(MorseDspHandle* handle, int bank_index, int force_immediate) {
  if (!handle || !handle->slot_ref) return;
  invoke_gea(
    api()->selectBank,
    handle->slot_ref,
    static_cast<double>(bank_index),
    static_cast<double>(force_immediate)
  );
}

void morse_set_musical_position(
  MorseDspHandle* handle,
  int32_t step_index,
  double step_sample_cursor,
  int32_t cycle_count,
  int32_t playing_bank_id,
  int32_t chain_position
) {
  if (!handle || !handle->slot_ref) return;
  invoke_gea(
    api()->setMusicalPosition,
    handle->slot_ref,
    static_cast<double>(step_index),
    step_sample_cursor,
    static_cast<double>(cycle_count),
    static_cast<double>(playing_bank_id),
    static_cast<double>(chain_position)
  );
}

void morse_set_parameter(MorseDspHandle* handle, int param_id, double value) {
  if (!handle || !handle->slot_ref) return;
  invoke_gea(
    api()->setParameter,
    handle->slot_ref,
    static_cast<double>(param_id),
    value
  );
}

void morse_set_step(
  MorseDspHandle* handle,
  int bank_index,
  int channel_index,
  int step_index,
  int enabled,
  int tie_to_next,
  double level,
  int ratchet,
  double gate_override
) {
  if (!handle || !handle->slot_ref) return;
  invoke_gea(
    api()->setStep,
    handle->slot_ref,
    static_cast<double>(bank_index),
    static_cast<double>(channel_index),
    static_cast<double>(step_index),
    static_cast<double>(enabled),
    static_cast<double>(tie_to_next),
    level,
    static_cast<double>(ratchet),
    gate_override
  );
}

void morse_clear_bank_channel(MorseDspHandle* handle, int bank_index, int channel_index) {
  if (!handle || !handle->slot_ref) return;
  invoke_gea(
    api()->clearBankChannel,
    handle->slot_ref,
    static_cast<double>(bank_index),
    static_cast<double>(channel_index)
  );
}

void morse_process_block(
  MorseDspHandle* handle,
  const float* in_l,
  const float* in_r,
  float* out_l,
  float* out_r,
  int32_t frames
) {
  if (!handle || !handle->slot_ref || frames <= 0) return;
  if (!handle->in_l_ptr || !handle->in_r_ptr || !handle->out_l_ptr || !handle->out_r_ptr) return;

  ScopedDenormalGuard denormal_guard;
  auto* a = api();
  int32_t offset = 0;

  const int32_t max_chunk = handle->max_block_frames > 0 ? handle->max_block_frames : kMaxBlockFrames;
  while (offset < frames) {
    int32_t chunk = frames - offset;
    if (chunk > max_chunk) chunk = max_chunk;
    const size_t bytes = static_cast<size_t>(chunk) * sizeof(float);

    if (in_l && in_r) {
      std::memcpy(handle->in_l_ptr, in_l + offset, bytes);
      std::memcpy(handle->in_r_ptr, in_r + offset, bytes);
    } else if (in_l && !in_r) {
      // Mono input semantics matching canonical TS MorseProcessor.ts:
      // when inR is null, duplicate inL into rawInR so mono-to-stereo and stereo
      // modes operate identically on mono feeds.
      std::memcpy(handle->in_l_ptr, in_l + offset, bytes);
      std::memcpy(handle->in_r_ptr, in_l + offset, bytes);
    } else if (!in_l && in_r) {
      std::memset(handle->in_l_ptr, 0, bytes);
      std::memcpy(handle->in_r_ptr, in_r + offset, bytes);
    } else {
      std::memset(handle->in_l_ptr, 0, bytes);
      std::memset(handle->in_r_ptr, 0, bytes);
    }

    invoke_gea(a->process, handle->slot_ref, static_cast<double>(chunk));

    if (out_l) {
      std::memcpy(out_l + offset, handle->out_l_ptr, bytes);
    }
    if (out_r) {
      std::memcpy(out_r + offset, handle->out_r_ptr, bytes);
    }

    offset += chunk;
  }
}

float* morse_get_in_l_buffer(MorseDspHandle* handle) {
  return handle ? handle->in_l_ptr : nullptr;
}

float* morse_get_in_r_buffer(MorseDspHandle* handle) {
  return handle ? handle->in_r_ptr : nullptr;
}

float* morse_get_out_l_buffer(MorseDspHandle* handle) {
  return handle ? handle->out_l_ptr : nullptr;
}

float* morse_get_out_r_buffer(MorseDspHandle* handle) {
  return handle ? handle->out_r_ptr : nullptr;
}

void morse_process_internal_buffers(MorseDspHandle* handle, int32_t frames) {
  if (!handle || !handle->slot_ref || frames <= 0 || frames > handle->max_block_frames) return;
  ScopedDenormalGuard denormal_guard;
  invoke_gea(api()->process, handle->slot_ref, static_cast<double>(frames));
}

void morse_fill_telemetry(MorseDspHandle* handle) {
  if (!handle || !handle->slot_ref) return;
  invoke_gea(api()->fillTelemetry, handle->slot_ref);
}

void morse_get_telemetry_snapshot(MorseDspHandle* handle, MorseTelemetrySnapshot* out_snapshot) {
  if (!out_snapshot) return;
  std::memset(out_snapshot, 0, sizeof(MorseTelemetrySnapshot));
  if (!handle || !handle->slot_ref) {
    out_snapshot->step_index = -1;
    out_snapshot->pending_bank = -1;
    return;
  }
  auto* a = api();
  invoke_gea(a->fillTelemetry, handle->slot_ref);
  out_snapshot->step_index = static_cast<int32_t>(invoke_gea(a->getCurrentStep, handle->slot_ref));
  out_snapshot->step_phase = invoke_gea(a->getStepPhase, handle->slot_ref);
  out_snapshot->cycle_progress = invoke_gea(a->getCycleProgress, handle->slot_ref);
  out_snapshot->playing_bank = static_cast<int32_t>(invoke_gea(a->getPlayingBank, handle->slot_ref));
  out_snapshot->pending_bank = static_cast<int32_t>(invoke_gea(a->getPendingBank, handle->slot_ref));
  out_snapshot->chain_position = static_cast<int32_t>(invoke_gea(a->getChainPosition, handle->slot_ref));
  out_snapshot->cycle_count = static_cast<int32_t>(invoke_gea(a->getCycleCount, handle->slot_ref));
  out_snapshot->transport_state = static_cast<int32_t>(invoke_gea(a->getTransportState, handle->slot_ref));
  out_snapshot->in_peak_l = invoke_gea(a->getTelemetryInPeakL, handle->slot_ref);
  out_snapshot->in_peak_r = invoke_gea(a->getTelemetryInPeakR, handle->slot_ref);
  out_snapshot->in_rms_l = invoke_gea(a->getTelemetryInRmsL, handle->slot_ref);
  out_snapshot->in_rms_r = invoke_gea(a->getTelemetryInRmsR, handle->slot_ref);
  out_snapshot->out_peak_l = invoke_gea(a->getTelemetryOutPeakL, handle->slot_ref);
  out_snapshot->out_peak_r = invoke_gea(a->getTelemetryOutPeakR, handle->slot_ref);
  out_snapshot->out_rms_l = invoke_gea(a->getTelemetryOutRmsL, handle->slot_ref);
  out_snapshot->out_rms_r = invoke_gea(a->getTelemetryOutRmsR, handle->slot_ref);
  out_snapshot->env_l = invoke_gea(a->getTelemetryEnvL, handle->slot_ref);
  out_snapshot->env_r = invoke_gea(a->getTelemetryEnvR, handle->slot_ref);
}

int32_t morse_get_current_step(MorseDspHandle* handle) {
  if (!handle || !handle->slot_ref) return -1;
  return static_cast<int32_t>(invoke_gea(api()->getCurrentStep, handle->slot_ref));
}

double morse_get_step_sample_cursor(MorseDspHandle* handle) {
  if (!handle || !handle->slot_ref) return 0.0;
  return invoke_gea(api()->getStepSampleCursor, handle->slot_ref);
}

double morse_get_step_phase(MorseDspHandle* handle) {
  if (!handle || !handle->slot_ref) return 0.0;
  return invoke_gea(api()->getStepPhase, handle->slot_ref);
}

int32_t morse_get_cycle_count(MorseDspHandle* handle) {
  if (!handle || !handle->slot_ref) return 0;
  return static_cast<int32_t>(invoke_gea(api()->getCycleCount, handle->slot_ref));
}

int32_t morse_get_playing_bank(MorseDspHandle* handle) {
  if (!handle || !handle->slot_ref) return 0;
  return static_cast<int32_t>(invoke_gea(api()->getPlayingBank, handle->slot_ref));
}

int32_t morse_get_pending_bank(MorseDspHandle* handle) {
  if (!handle || !handle->slot_ref) return -1;
  return static_cast<int32_t>(invoke_gea(api()->getPendingBank, handle->slot_ref));
}

int32_t morse_get_chain_position(MorseDspHandle* handle) {
  if (!handle || !handle->slot_ref) return 0;
  return static_cast<int32_t>(invoke_gea(api()->getChainPosition, handle->slot_ref));
}

double morse_get_cycle_progress(MorseDspHandle* handle) {
  if (!handle || !handle->slot_ref) return 0.0;
  return invoke_gea(api()->getCycleProgress, handle->slot_ref);
}

int32_t morse_get_transport_state(MorseDspHandle* handle) {
  if (!handle || !handle->slot_ref) return 0;
  return static_cast<int32_t>(invoke_gea(api()->getTransportState, handle->slot_ref));
}

double morse_get_telemetry_in_peak_l(MorseDspHandle* handle) {
  if (!handle || !handle->slot_ref) return 0.0;
  return invoke_gea(api()->getTelemetryInPeakL, handle->slot_ref);
}

double morse_get_telemetry_in_peak_r(MorseDspHandle* handle) {
  if (!handle || !handle->slot_ref) return 0.0;
  return invoke_gea(api()->getTelemetryInPeakR, handle->slot_ref);
}

double morse_get_telemetry_out_peak_l(MorseDspHandle* handle) {
  if (!handle || !handle->slot_ref) return 0.0;
  return invoke_gea(api()->getTelemetryOutPeakL, handle->slot_ref);
}

double morse_get_telemetry_out_peak_r(MorseDspHandle* handle) {
  if (!handle || !handle->slot_ref) return 0.0;
  return invoke_gea(api()->getTelemetryOutPeakR, handle->slot_ref);
}

double morse_get_telemetry_env_l(MorseDspHandle* handle) {
  if (!handle || !handle->slot_ref) return 0.0;
  return invoke_gea(api()->getTelemetryEnvL, handle->slot_ref);
}

double morse_get_telemetry_env_r(MorseDspHandle* handle) {
  if (!handle || !handle->slot_ref) return 0.0;
  return invoke_gea(api()->getTelemetryEnvR, handle->slot_ref);
}

double morse_poc_smoke(void) {
  morse_runtime_init();
  return invoke_gea(api()->pocSmoke);
}

}  // extern "C"
