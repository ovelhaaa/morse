#include "morse_c_api.h"

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

/**
 * MORSE Native Parity Executable.
 *
 * Mode 1 (Scenario Replay):
 *   morse_native_parity --script <path> --in-l <f32> --in-r <f32> --out-l <f32> --out-r <f32> --state-out <json>
 *
 * Script line format (one command per line):
 *   INIT <sampleRate> <totalSamples>
 *   CLEAR <bank> <ch>
 *   STEP <bank> <ch> <idx> <enabled> <tie> <level> <ratchet> <gateOverride>
 *   PARAM <paramId> <value>
 *   PLAY | PAUSE | STOP | RESET | RESTART | PANIC | RELEASE_PANIC | SNAP
 *   BANK <bankIndex> <forceImmediate>
 *   PROCESS <frames>
 *
 * Mode 2 (10-minute clock drift audit):
 *   morse_native_parity --clock-drift <sampleRate> <bpm> <divIdx> <length> <swing> <totalSamples> <blockSize>
 */

namespace {

int run_clock_drift(int argc, char** argv) {
  if (argc < 9) {
    std::fprintf(stderr, "Usage: --clock-drift <sr> <bpm> <divIdx> <len> <swing> <totalSamples> <blockSize>\n");
    return 2;
  }
  const double sr = std::atof(argv[2]);
  const double bpm = std::atof(argv[3]);
  const int div_idx = std::atoi(argv[4]);
  const int length = std::atoi(argv[5]);
  const double swing = std::atof(argv[6]);
  const int64_t total_samples = std::atoll(argv[7]);
  const int32_t block_size = std::atoi(argv[8]);

  MorseDspHandle* h = morse_create(sr);
  if (!h) {
    std::fprintf(stderr, "Failed to create MorseDspHandle\n");
    return 1;
  }

  morse_set_parameter(h, MORSE_PARAM_METERING_ENABLED, 0.0);
  morse_set_parameter(h, MORSE_PARAM_BPM, bpm);
  morse_set_parameter(h, MORSE_PARAM_DIVISION, static_cast<double>(div_idx));
  morse_set_parameter(h, MORSE_PARAM_LENGTH, static_cast<double>(length));
  morse_set_parameter(h, MORSE_PARAM_SWING, swing);
  morse_set_parameter(h, MORSE_PARAM_DEPTH, 1.0);
  morse_set_parameter(h, MORSE_PARAM_MIX, 1.0);
  morse_set_step(h, 0, 0, 0, 1, 0, 1.0, 1, -1.0);
  morse_play(h);
  morse_snap_smoothers(h);

  float* in_l = morse_get_in_l_buffer(h);
  float* in_r = morse_get_in_r_buffer(h);
  for (int32_t i = 0; i < block_size; i++) {
    in_l[i] = 1.0f;
    in_r[i] = 1.0f;
  }

  int64_t remaining = total_samples;
  while (remaining > 0) {
    int32_t n = remaining < block_size ? static_cast<int32_t>(remaining) : block_size;
    morse_process_internal_buffers(h, n);
    remaining -= n;
  }

  const int32_t step = morse_get_current_step(h);
  const double phase = morse_get_step_phase(h);
  const int32_t cycles = morse_get_cycle_count(h);
  const double progress = morse_get_cycle_progress(h);
  const float* out_l = morse_get_out_l_buffer(h);
  const float last_sample = out_l ? out_l[0] : 0.0f;

  std::printf(
    "{\"sampleRate\":%.17g,\"bpm\":%.17g,\"divisionIndex\":%d,\"length\":%d,\"swing\":%.17g,"
    "\"totalSamples\":%lld,\"blockSize\":%d,\"currentStep\":%d,\"stepPhase\":%.17g,"
    "\"cycleCount\":%d,\"cycleProgress\":%.17g,\"lastSample\":%.9g}\n",
    sr,
    bpm,
    div_idx,
    length,
    swing,
    static_cast<long long>(total_samples),
    block_size,
    step,
    phase,
    cycles,
    progress,
    static_cast<double>(last_sample)
  );

  morse_destroy(h);
  return 0;
}

bool read_f32_file(const std::string& path, std::vector<float>& dst) {
  std::ifstream f(path, std::ios::binary | std::ios::ate);
  if (!f) return false;
  const std::streamsize bytes = f.tellg();
  if (bytes < 0 || (bytes % sizeof(float)) != 0) return false;
  f.seekg(0, std::ios::beg);
  dst.resize(static_cast<size_t>(bytes) / sizeof(float));
  if (bytes > 0) {
    f.read(reinterpret_cast<char*>(dst.data()), bytes);
  }
  return f.good() || f.eof();
}

bool write_f32_file(const std::string& path, const std::vector<float>& src) {
  std::ofstream f(path, std::ios::binary | std::ios::trunc);
  if (!f) return false;
  if (!src.empty()) {
    f.write(
      reinterpret_cast<const char*>(src.data()),
      static_cast<std::streamsize>(src.size() * sizeof(float))
    );
  }
  return f.good();
}

}  // namespace

int main(int argc, char** argv) {
  if (argc >= 2 && std::strcmp(argv[1], "--clock-drift") == 0) {
    return run_clock_drift(argc, argv);
  }

  std::string script_path, in_l_path, in_r_path, out_l_path, out_r_path, state_out_path;
  for (int i = 1; i + 1 < argc; i += 2) {
    std::string flag = argv[i];
    std::string val = argv[i + 1];
    if (flag == "--script") script_path = val;
    else if (flag == "--in-l") in_l_path = val;
    else if (flag == "--in-r") in_r_path = val;
    else if (flag == "--out-l") out_l_path = val;
    else if (flag == "--out-r") out_r_path = val;
    else if (flag == "--state-out") state_out_path = val;
  }

  if (script_path.empty() || in_l_path.empty() || in_r_path.empty() ||
      out_l_path.empty() || out_r_path.empty()) {
    std::fprintf(
      stderr,
      "Usage: morse_native_parity --script <p> --in-l <p> --in-r <p> --out-l <p> --out-r <p> [--state-out <p>]\n"
    );
    return 2;
  }

  std::vector<float> in_l, in_r;
  if (!read_f32_file(in_l_path, in_l) || !read_f32_file(in_r_path, in_r)) {
    std::fprintf(stderr, "Failed to read input f32 files\n");
    return 1;
  }

  std::ifstream script(script_path);
  if (!script) {
    std::fprintf(stderr, "Failed to open script: %s\n", script_path.c_str());
    return 1;
  }

  MorseDspHandle* h = nullptr;
  std::vector<float> out_l, out_r;
  size_t cursor = 0;
  std::string line;

  while (std::getline(script, line)) {
    if (line.empty() || line[0] == '#') continue;
    std::istringstream iss(line);
    std::string cmd;
    iss >> cmd;
    if (cmd == "INIT") {
      double sr = 48000.0;
      size_t total = 0;
      iss >> sr >> total;
      if (h) morse_destroy(h);
      h = morse_create(sr);
      if (!h) {
        std::fprintf(stderr, "morse_create failed\n");
        return 1;
      }
      out_l.assign(total, 0.0f);
      out_r.assign(total, 0.0f);
      cursor = 0;
    } else if (!h) {
      std::fprintf(stderr, "Command %s before INIT\n", cmd.c_str());
      return 1;
    } else if (cmd == "CLEAR") {
      int bank = 0, ch = 0;
      iss >> bank >> ch;
      morse_clear_bank_channel(h, bank, ch);
    } else if (cmd == "STEP") {
      int bank = 0, ch = 0, idx = 0, en = 0, tie = 0, ratchet = 1;
      double level = 1.0, gate_ovr = -1.0;
      iss >> bank >> ch >> idx >> en >> tie >> level >> ratchet >> gate_ovr;
      morse_set_step(h, bank, ch, idx, en, tie, level, ratchet, gate_ovr);
    } else if (cmd == "PARAM") {
      int id = 0;
      double val = 0.0;
      iss >> id >> val;
      morse_set_parameter(h, id, val);
    } else if (cmd == "PLAY") {
      morse_play(h);
    } else if (cmd == "PAUSE") {
      morse_pause(h);
    } else if (cmd == "STOP") {
      morse_stop(h);
    } else if (cmd == "RESET") {
      morse_reset(h);
    } else if (cmd == "RESTART") {
      morse_restart(h);
    } else if (cmd == "PANIC") {
      morse_panic(h);
    } else if (cmd == "RELEASE_PANIC") {
      morse_release_panic(h);
    } else if (cmd == "SNAP") {
      morse_snap_smoothers(h);
    } else if (cmd == "BANK") {
      int bank = 0, imm = 0;
      iss >> bank >> imm;
      morse_select_bank(h, bank, imm);
    } else if (cmd == "PROCESS") {
      size_t frames = 0;
      iss >> frames;
      if (cursor + frames > in_l.size() || cursor + frames > out_l.size()) {
        std::fprintf(stderr, "PROCESS exceeds buffer bounds (cursor=%zu frames=%zu)\n", cursor, frames);
        morse_destroy(h);
        return 1;
      }
      morse_process_block(
        h,
        in_l.data() + cursor,
        in_r.data() + cursor,
        out_l.data() + cursor,
        out_r.data() + cursor,
        static_cast<int32_t>(frames)
      );
      cursor += frames;
    }
  }

  if (!h) {
    std::fprintf(stderr, "No INIT found in script\n");
    return 1;
  }

  if (!write_f32_file(out_l_path, out_l) || !write_f32_file(out_r_path, out_r)) {
    std::fprintf(stderr, "Failed to write output f32 files\n");
    morse_destroy(h);
    return 1;
  }

  if (!state_out_path.empty()) {
    std::ofstream sf(state_out_path, std::ios::trunc);
    sf.precision(17);
    sf << "{\n"
       << "  \"processedSamples\": " << cursor << ",\n"
       << "  \"currentStep\": " << morse_get_current_step(h) << ",\n"
       << "  \"stepPhase\": " << morse_get_step_phase(h) << ",\n"
       << "  \"cycleCount\": " << morse_get_cycle_count(h) << ",\n"
       << "  \"cycleProgress\": " << morse_get_cycle_progress(h) << ",\n"
       << "  \"playingBank\": " << morse_get_playing_bank(h) << ",\n"
       << "  \"pendingBank\": " << morse_get_pending_bank(h) << ",\n"
       << "  \"chainPosition\": " << morse_get_chain_position(h) << ",\n"
       << "  \"transportState\": " << morse_get_transport_state(h) << "\n"
       << "}\n";
  }

  morse_destroy(h);
  return 0;
}
