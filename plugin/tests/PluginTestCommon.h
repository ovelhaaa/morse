#ifndef MORSE_PLUGIN_TEST_COMMON_H
#define MORSE_PLUGIN_TEST_COMMON_H

#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace morse_plugin_tests {

struct TestResult {
  std::string id;
  std::string name;
  bool passed = false;
  double maxAbsDiff = 0.0;
  uint64_t bitMismatches = 0;
  uint64_t rtAllocs = 0;
  uint64_t rtDeallocs = 0;
  std::string detail;
};

inline bool floatBitEqual(float a, float b) {
  uint32_t ua = 0, ub = 0;
  std::memcpy(&ua, &a, sizeof(ua));
  std::memcpy(&ub, &b, sizeof(ub));
  // Treat +0.0f and -0.0f as bit-equal if both zero
  if (((ua & 0x7FFFFFFFu) == 0u) && ((ub & 0x7FFFFFFFu) == 0u)) return true;
  return ua == ub;
}

inline void compareBuffers(
    const std::vector<float>& a,
    const std::vector<float>& b,
    double& maxAbsDiff,
    uint64_t& bitMismatches) {
  const size_t n = a.size() < b.size() ? a.size() : b.size();
  for (size_t i = 0; i < n; ++i) {
    const double diff = std::fabs(static_cast<double>(a[i]) - static_cast<double>(b[i]));
    if (diff > maxAbsDiff) maxAbsDiff = diff;
    if (!floatBitEqual(a[i], b[i])) ++bitMismatches;
  }
}

void beginRtAllocAudit() noexcept;
void endRtAllocAudit(uint64_t& outAllocs, uint64_t& outDeallocs) noexcept;

void runPluginStateTests(std::vector<TestResult>& out);
void runPluginParityTests(std::vector<TestResult>& out);
void runM25CorrectnessTests(std::vector<TestResult>& out);
void runM26StabilizationTests(std::vector<TestResult>& out);

} // namespace morse_plugin_tests

#endif /* MORSE_PLUGIN_TEST_COMMON_H */
