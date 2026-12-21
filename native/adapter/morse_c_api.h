#ifndef MORSE_C_API_H
#define MORSE_C_API_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * MORSE Native C ABI v2 over GeaStack-generated C++20 DSP (M2 Plugin Foundation).
 *
 * Isolates hosts, plugins (VST3/CLAP/AU), and native harnesses from GeaStack's
 * internal AST-mangled symbols and runtime header (`gea_runtime.h`).
 *
 * Threading contract:
 * - `morse_runtime_init()` is thread-safe (`std::call_once`).
 * - Each `MorseInstance*` (`MorseDspHandle*`) is an independent, self-contained
 *   opaque instance handle with no shared mutable DSP state and no arbitrary
 *   16-instance ceiling (`morse_max_instances() == 0` means unbounded).
 * - Disjoint instances may be processed concurrently on independent audio
 *   threads without locking.
 * - A single `MorseInstance*` MUST NOT be mutated or processed concurrently by
 *   two threads at the same time (single-owner / serialized per-instance rule).
 *   Host/UI parameter & pattern changes must cross a lock-free boundary and be
 *   applied on the owning audio thread before `morse_process_block()`.
 */

#define MORSE_C_API_VERSION 2

typedef struct MorseDspHandle MorseDspHandle;
typedef MorseDspHandle MorseInstance;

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

/* POD telemetry snapshot for lock-free audio->UI publication */
typedef struct MorseTelemetrySnapshot {
  int32_t step_index;
  double step_phase;
  double cycle_progress;
  int32_t playing_bank;
  int32_t pending_bank;
  int32_t chain_position;
  int32_t cycle_count;
  int32_t transport_state;
  double in_peak_l;
  double in_peak_r;
  double in_rms_l;
  double in_rms_r;
  double out_peak_l;
  double out_peak_r;
  double out_rms_l;
  double out_rms_r;
  double env_l;
  double env_r;
} MorseTelemetrySnapshot;

/* Runtime lifecycle & capabilities */
void morse_runtime_init(void);
int morse_runtime_is_initialized(void);
int morse_abi_version(void);
int morse_max_instances(void); /* 0 = unlimited opaque handles */
int morse_max_block_frames(void);
int32_t morse_get_latency_samples(void); /* 0 = zero algorithmic latency */

/* Instance lifecycle (non-RT host thread) */
MorseDspHandle* morse_create(double sample_rate);
MorseDspHandle* morse_create_with_block_size(double sample_rate, int32_t max_block_frames);
int32_t morse_instance_max_block_frames(MorseDspHandle* handle);
double morse_get_sample_rate(MorseDspHandle* handle);
void morse_destroy(MorseDspHandle* handle);

/* Transport & state control (audio thread / serialized owner) */
void morse_reset(MorseDspHandle* handle);
void morse_restart(MorseDspHandle* handle);
void morse_play(MorseDspHandle* handle);
void morse_pause(MorseDspHandle* handle);
void morse_stop(MorseDspHandle* handle);
void morse_panic(MorseDspHandle* handle);
void morse_release_panic(MorseDspHandle* handle);
void morse_snap_smoothers(MorseDspHandle* handle);
void morse_select_bank(MorseDspHandle* handle, int bank_index, int force_immediate);

/* Host Sync positioning hook (zero-alloc, called on discontinuity/seek/loop) */
void morse_set_musical_position(
  MorseDspHandle* handle,
  int32_t step_index,
  double step_sample_cursor,
  int32_t cycle_count,
  int32_t playing_bank_id,
  int32_t chain_position
);

/* Parameters & patterns (audio thread / serialized owner) */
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

/* Audio processing (hard real-time safe: 0 allocs, 0 locks, FTZ/DAZ guarded):
 * - Supports mono-to-mono (in_r == NULL, out_r == NULL),
 *   mono-to-stereo (in_r == NULL, out_r != NULL -> duplicates in_l to right input matching TS),
 *   stereo-to-stereo, in-place (in_l == out_l / in_r == out_r), and arbitrary block sizes
 *   (chunked safely at instance max_block_frames without losing clock/envelope continuity).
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
void morse_get_telemetry_snapshot(MorseDspHandle* handle, MorseTelemetrySnapshot* out_snapshot);
int32_t morse_get_current_step(MorseDspHandle* handle);
double morse_get_step_sample_cursor(MorseDspHandle* handle);
double morse_get_step_phase(MorseDspHandle* handle);
int32_t morse_get_cycle_count(MorseDspHandle* handle);
int32_t morse_get_playing_bank(MorseDspHandle* handle);
int32_t morse_get_pending_bank(MorseDspHandle* handle);
int32_t morse_get_chain_position(MorseDspHandle* handle);
double morse_get_cycle_progress(MorseDspHandle* handle);
int32_t morse_get_transport_state(MorseDspHandle* handle);
double morse_get_telemetry_in_peak_l(MorseDspHandle* handle);
double morse_get_telemetry_in_peak_r(MorseDspHandle* handle);
double morse_get_telemetry_out_peak_l(MorseDspHandle* handle);
double morse_get_telemetry_out_peak_r(MorseDspHandle* handle);
double morse_get_telemetry_env_l(MorseDspHandle* handle);
double morse_get_telemetry_env_r(MorseDspHandle* handle);

/* Direct GeaStack-side smoke test matching Section 1 PoC */
double morse_poc_smoke(void);

#ifdef __cplusplus
}
#endif

#endif /* MORSE_C_API_H */
