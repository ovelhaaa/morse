#include "morse_c_api.h"
#include "morse_generated_binding.hpp"

#include <cstring>
#include <mutex>

void __gea_top_level();

struct MorseDspHandle {
  int32_t slot_index;
  int32_t max_block_frames;
  float* in_l_ptr;
  float* in_r_ptr;
  float* out_l_ptr;
  float* out_r_ptr;
  int32_t in_use;
};

namespace {

constexpr int kMaxHandles = 16;
constexpr int kMaxBlockFrames = 4096;

std::once_flag g_runtime_once;
bool g_runtime_initialized = false;
MorseDspHandle g_handle_pool[kMaxHandles] = {};

inline MORSE_GEA_API_STRUCT* api() {
  return MORSE_GEA_API_GLOBAL.get();
}

template <typename Fn, typename... Args>
inline auto invoke_gea(const Fn& fn, Args... args) {
  return fn.invoke(fn.environment, args...);
}

inline float* extract_typed_array_ptr(
  const gea::Optional<gea::Ref<gea::TypedArray<float>>>& opt
) {
  if (!opt.has_value()) {
    return nullptr;
  }
  const auto& ref = *opt;
  if (!ref) {
    return nullptr;
  }
  return ref->data();
}

}  // namespace

extern "C" {

void morse_runtime_init(void) {
  std::call_once(g_runtime_once, []() {
    __gea_top_level();
    g_runtime_initialized = true;
  });
}

int morse_runtime_is_initialized(void) {
  return g_runtime_initialized ? 1 : 0;
}

int morse_max_instances(void) {
  return kMaxHandles;
}

int morse_max_block_frames(void) {
  return kMaxBlockFrames;
}

MorseDspHandle* morse_create_with_block_size(double sample_rate, int32_t max_block_frames) {
  morse_runtime_init();
  auto* a = api();
  if (!a) return nullptr;

  int32_t safe_frames = max_block_frames;
  if (safe_frames < 32) safe_frames = 32;
  if (safe_frames > kMaxBlockFrames) safe_frames = kMaxBlockFrames;

  double raw_slot = invoke_gea(
    a->createWithBlockSize,
    sample_rate,
    static_cast<double>(safe_frames)
  );
  int32_t slot = static_cast<int32_t>(raw_slot);
  if (slot < 0 || slot >= kMaxHandles) {
    return nullptr;
  }

  MorseDspHandle* h = &g_handle_pool[slot];
  h->slot_index = slot;
  h->max_block_frames = safe_frames;
  h->in_l_ptr = extract_typed_array_ptr(invoke_gea(a->getInL, static_cast<double>(slot)));
  h->in_r_ptr = extract_typed_array_ptr(invoke_gea(a->getInR, static_cast<double>(slot)));
  h->out_l_ptr = extract_typed_array_ptr(invoke_gea(a->getOutL, static_cast<double>(slot)));
  h->out_r_ptr = extract_typed_array_ptr(invoke_gea(a->getOutR, static_cast<double>(slot)));
  h->in_use = 1;
  return h;
}

MorseDspHandle* morse_create(double sample_rate) {
  return morse_create_with_block_size(sample_rate, kMaxBlockFrames);
}

int32_t morse_instance_max_block_frames(MorseDspHandle* handle) {
  return (handle && handle->in_use) ? handle->max_block_frames : 0;
}

void morse_destroy(MorseDspHandle* handle) {
  if (!handle || !handle->in_use) return;
  auto* a = api();
  if (a) {
    invoke_gea(a->destroy, static_cast<double>(handle->slot_index));
  }
  handle->max_block_frames = 0;
  handle->in_l_ptr = nullptr;
  handle->in_r_ptr = nullptr;
  handle->out_l_ptr = nullptr;
  handle->out_r_ptr = nullptr;
  handle->in_use = 0;
}

void morse_reset(MorseDspHandle* handle) {
  if (!handle || !handle->in_use) return;
  invoke_gea(api()->reset, static_cast<double>(handle->slot_index));
}

void morse_restart(MorseDspHandle* handle) {
  if (!handle || !handle->in_use) return;
  invoke_gea(api()->restart, static_cast<double>(handle->slot_index));
}

void morse_play(MorseDspHandle* handle) {
  if (!handle || !handle->in_use) return;
  invoke_gea(api()->play, static_cast<double>(handle->slot_index));
}

void morse_pause(MorseDspHandle* handle) {
  if (!handle || !handle->in_use) return;
  invoke_gea(api()->pause, static_cast<double>(handle->slot_index));
}

void morse_stop(MorseDspHandle* handle) {
  if (!handle || !handle->in_use) return;
  invoke_gea(api()->stop, static_cast<double>(handle->slot_index));
}

void morse_panic(MorseDspHandle* handle) {
  if (!handle || !handle->in_use) return;
  invoke_gea(api()->panic, static_cast<double>(handle->slot_index));
}

void morse_release_panic(MorseDspHandle* handle) {
  if (!handle || !handle->in_use) return;
  invoke_gea(api()->releasePanic, static_cast<double>(handle->slot_index));
}

void morse_snap_smoothers(MorseDspHandle* handle) {
  if (!handle || !handle->in_use) return;
  invoke_gea(api()->snapSmoothers, static_cast<double>(handle->slot_index));
}

void morse_select_bank(MorseDspHandle* handle, int bank_index, int force_immediate) {
  if (!handle || !handle->in_use) return;
  invoke_gea(
    api()->selectBank,
    static_cast<double>(handle->slot_index),
    static_cast<double>(bank_index),
    static_cast<double>(force_immediate)
  );
}

void morse_set_parameter(MorseDspHandle* handle, int param_id, double value) {
  if (!handle || !handle->in_use) return;
  invoke_gea(
    api()->setParameter,
    static_cast<double>(handle->slot_index),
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
  if (!handle || !handle->in_use) return;
  invoke_gea(
    api()->setStep,
    static_cast<double>(handle->slot_index),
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
  if (!handle || !handle->in_use) return;
  invoke_gea(
    api()->clearBankChannel,
    static_cast<double>(handle->slot_index),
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
  if (!handle || !handle->in_use || frames <= 0) return;
  if (!handle->in_l_ptr || !handle->in_r_ptr || !handle->out_l_ptr || !handle->out_r_ptr) return;

  auto* a = api();
  const double slot = static_cast<double>(handle->slot_index);
  int32_t offset = 0;

  const int32_t max_chunk = handle->max_block_frames > 0 ? handle->max_block_frames : kMaxBlockFrames;
  while (offset < frames) {
    int32_t chunk = frames - offset;
    if (chunk > max_chunk) chunk = max_chunk;

    if (in_l) {
      std::memcpy(handle->in_l_ptr, in_l + offset, static_cast<size_t>(chunk) * sizeof(float));
    } else {
      std::memset(handle->in_l_ptr, 0, static_cast<size_t>(chunk) * sizeof(float));
    }

    if (in_r) {
      std::memcpy(handle->in_r_ptr, in_r + offset, static_cast<size_t>(chunk) * sizeof(float));
    } else {
      std::memset(handle->in_r_ptr, 0, static_cast<size_t>(chunk) * sizeof(float));
    }

    invoke_gea(a->process, slot, static_cast<double>(chunk));

    if (out_l) {
      std::memcpy(out_l + offset, handle->out_l_ptr, static_cast<size_t>(chunk) * sizeof(float));
    }
    if (out_r) {
      std::memcpy(out_r + offset, handle->out_r_ptr, static_cast<size_t>(chunk) * sizeof(float));
    }

    offset += chunk;
  }
}

float* morse_get_in_l_buffer(MorseDspHandle* handle) {
  return (handle && handle->in_use) ? handle->in_l_ptr : nullptr;
}

float* morse_get_in_r_buffer(MorseDspHandle* handle) {
  return (handle && handle->in_use) ? handle->in_r_ptr : nullptr;
}

float* morse_get_out_l_buffer(MorseDspHandle* handle) {
  return (handle && handle->in_use) ? handle->out_l_ptr : nullptr;
}

float* morse_get_out_r_buffer(MorseDspHandle* handle) {
  return (handle && handle->in_use) ? handle->out_r_ptr : nullptr;
}

void morse_process_internal_buffers(MorseDspHandle* handle, int32_t frames) {
  if (!handle || !handle->in_use || frames <= 0 || frames > handle->max_block_frames) return;
  invoke_gea(api()->process, static_cast<double>(handle->slot_index), static_cast<double>(frames));
}

void morse_fill_telemetry(MorseDspHandle* handle) {
  if (!handle || !handle->in_use) return;
  invoke_gea(api()->fillTelemetry, static_cast<double>(handle->slot_index));
}

int32_t morse_get_current_step(MorseDspHandle* handle) {
  if (!handle || !handle->in_use) return -1;
  return static_cast<int32_t>(invoke_gea(api()->getCurrentStep, static_cast<double>(handle->slot_index)));
}

double morse_get_step_phase(MorseDspHandle* handle) {
  if (!handle || !handle->in_use) return 0.0;
  return invoke_gea(api()->getStepPhase, static_cast<double>(handle->slot_index));
}

int32_t morse_get_cycle_count(MorseDspHandle* handle) {
  if (!handle || !handle->in_use) return 0;
  return static_cast<int32_t>(invoke_gea(api()->getCycleCount, static_cast<double>(handle->slot_index)));
}

int32_t morse_get_playing_bank(MorseDspHandle* handle) {
  if (!handle || !handle->in_use) return 0;
  return static_cast<int32_t>(invoke_gea(api()->getPlayingBank, static_cast<double>(handle->slot_index)));
}

int32_t morse_get_pending_bank(MorseDspHandle* handle) {
  if (!handle || !handle->in_use) return -1;
  return static_cast<int32_t>(invoke_gea(api()->getPendingBank, static_cast<double>(handle->slot_index)));
}

int32_t morse_get_chain_position(MorseDspHandle* handle) {
  if (!handle || !handle->in_use) return 0;
  return static_cast<int32_t>(invoke_gea(api()->getChainPosition, static_cast<double>(handle->slot_index)));
}

double morse_get_cycle_progress(MorseDspHandle* handle) {
  if (!handle || !handle->in_use) return 0.0;
  return invoke_gea(api()->getCycleProgress, static_cast<double>(handle->slot_index));
}

int32_t morse_get_transport_state(MorseDspHandle* handle) {
  if (!handle || !handle->in_use) return 0;
  return static_cast<int32_t>(invoke_gea(api()->getTransportState, static_cast<double>(handle->slot_index)));
}

double morse_get_telemetry_in_peak_l(MorseDspHandle* handle) {
  if (!handle || !handle->in_use) return 0.0;
  return invoke_gea(api()->getTelemetryInPeakL, static_cast<double>(handle->slot_index));
}

double morse_get_telemetry_out_peak_l(MorseDspHandle* handle) {
  if (!handle || !handle->in_use) return 0.0;
  return invoke_gea(api()->getTelemetryOutPeakL, static_cast<double>(handle->slot_index));
}

double morse_get_telemetry_env_l(MorseDspHandle* handle) {
  if (!handle || !handle->in_use) return 0.0;
  return invoke_gea(api()->getTelemetryEnvL, static_cast<double>(handle->slot_index));
}

double morse_get_telemetry_env_r(MorseDspHandle* handle) {
  if (!handle || !handle->in_use) return 0.0;
  return invoke_gea(api()->getTelemetryEnvR, static_cast<double>(handle->slot_index));
}

double morse_poc_smoke(void) {
  morse_runtime_init();
  return invoke_gea(api()->pocSmoke);
}

}  // extern "C"
