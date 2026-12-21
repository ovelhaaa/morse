#ifndef MORSE_C_API_H
#define MORSE_C_API_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Experimental C ABI wrapper over GeaStack-generated MORSE DSP (M1 PoC).
 * Designed to isolate future C++ / VST3 / host integrations from GeaStack's
 * internal AST-mangled symbols and runtime header (`gea_runtime.h`).
 */

typedef struct MorseDspHandle MorseDspHandle;

/* Numeric parameter identifiers matching tools/geastack/morse_native_entry.ts */
enum MorseParamId {
  MORSE_PARAM_BPM = 0,
  MORSE_PARAM_DIVISION = 1,
  MORSE_PARAM_LENGTH = 2,
  MORSE_PARAM_SWING = 3,
  MORSE_PARAM_GATE = 4,
  MORSE_PARAM_ATTACK_MS = 5,
  MORSE_PARAM_RELEASE_MS = 6,
  MORSE_PARAM_DEPTH = 7,
  MORSE_PARAM_SHAPE = 8,
  MORSE_PARAM_OUTPUT_DB = 9,
  MORSE_PARAM_MIX = 10,
  MORSE_PARAM_STEREO_MODE = 11,
  MORSE_PARAM_STEREO_OFFSET = 12,
  MORSE_PARAM_BYPASS = 13,
  MORSE_PARAM_MONO_TO_STEREO = 14,
  MORSE_PARAM_CHAIN_MODE = 15,
  MORSE_PARAM_QUANTIZE_BANK_SWITCH = 16,
  MORSE_PARAM_METERING_ENABLED = 17,
  MORSE_PARAM_METERING_MODE = 18
};

/* Runtime lifecycle */
void morse_runtime_init(void);
int morse_runtime_is_initialized(void);
int morse_max_instances(void);
int morse_max_block_frames(void);

/* Instance lifecycle */
MorseDspHandle* morse_create(double sample_rate);
MorseDspHandle* morse_create_with_block_size(double sample_rate, int32_t max_block_frames);
int32_t morse_instance_max_block_frames(MorseDspHandle* handle);
void morse_destroy(MorseDspHandle* handle);

/* Transport & state control */
void morse_reset(MorseDspHandle* handle);
void morse_restart(MorseDspHandle* handle);
void morse_play(MorseDspHandle* handle);
void morse_pause(MorseDspHandle* handle);
void morse_stop(MorseDspHandle* handle);
void morse_panic(MorseDspHandle* handle);
void morse_release_panic(MorseDspHandle* handle);
void morse_snap_smoothers(MorseDspHandle* handle);
void morse_select_bank(MorseDspHandle* handle, int bank_index, int force_immediate);

/* Parameters & patterns */
void morse_set_parameter(MorseDspHandle* handle, int param_id, double value);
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
);
void morse_clear_bank_channel(MorseDspHandle* handle, int bank_index, int channel_index);

/* Audio processing:
 * - morse_process_block copies caller buffers <-> GeaStack TypedArray internal buffers
 *   (handles arbitrary block sizes via chunking at MORSE_MAX_BLOCK_FRAMES).
 * - morse_get_*_buffer + morse_process_internal_buffers allow zero-copy access to the
 *   slot's pre-allocated internal Float32 buffers for benchmarking pure DSP vs copy overhead.
 */
void morse_process_block(
  MorseDspHandle* handle,
  const float* in_l,
  const float* in_r,
  float* out_l,
  float* out_r,
  int32_t frames
);
float* morse_get_in_l_buffer(MorseDspHandle* handle);
float* morse_get_in_r_buffer(MorseDspHandle* handle);
float* morse_get_out_l_buffer(MorseDspHandle* handle);
float* morse_get_out_r_buffer(MorseDspHandle* handle);
void morse_process_internal_buffers(MorseDspHandle* handle, int32_t frames);

/* Telemetry & state queries */
void morse_fill_telemetry(MorseDspHandle* handle);
int32_t morse_get_current_step(MorseDspHandle* handle);
double morse_get_step_phase(MorseDspHandle* handle);
int32_t morse_get_cycle_count(MorseDspHandle* handle);
int32_t morse_get_playing_bank(MorseDspHandle* handle);
int32_t morse_get_pending_bank(MorseDspHandle* handle);
int32_t morse_get_chain_position(MorseDspHandle* handle);
double morse_get_cycle_progress(MorseDspHandle* handle);
int32_t morse_get_transport_state(MorseDspHandle* handle);
double morse_get_telemetry_in_peak_l(MorseDspHandle* handle);
double morse_get_telemetry_out_peak_l(MorseDspHandle* handle);
double morse_get_telemetry_env_l(MorseDspHandle* handle);
double morse_get_telemetry_env_r(MorseDspHandle* handle);

/* Direct GeaStack-side smoke test matching Section 1 PoC */
double morse_poc_smoke(void);

#ifdef __cplusplus
}
#endif

#endif /* MORSE_C_API_H */
