#include "PluginTestCommon.h"
#include "MorseFactoryPresets.h"
#include "MorsePluginEngine.h"
#include "MorsePluginState.h"

#include <cmath>
#include <sstream>
#include <vector>

namespace morse_plugin_tests {

using namespace morse_plugin;

static bool statesEqual(const MorsePluginStateData& a, const MorsePluginStateData& b, std::string& reason) {
  for (int32_t i = 0; i < kNumPluginParameters; ++i) {
    if (std::fabs(a.plainParams[i] - b.plainParams[i]) > 1e-6) {
      std::ostringstream oss;
      oss << "param[" << i << "] mismatch: " << a.plainParams[i] << " vs " << b.plainParams[i];
      reason = oss.str();
      return false;
    }
  }
  if (a.monoToStereo != b.monoToStereo) {
    reason = "monoToStereo mismatch";
    return false;
  }
  auto cmpSteps = [&](const MorseStepData sa[kMorseMaxSteps], const MorseStepData sb[kMorseMaxSteps], const char* lbl) {
    for (int32_t i = 0; i < kMorseMaxSteps; ++i) {
      if (sa[i].enabled != sb[i].enabled || sa[i].tieToNext != sb[i].tieToNext ||
          sa[i].ratchet != sb[i].ratchet ||
          std::fabs(sa[i].level - sb[i].level) > 1e-4f ||
          std::fabs(sa[i].gateOverride - sb[i].gateOverride) > 1e-4f) {
        std::ostringstream oss;
        oss << lbl << "[" << i << "] step mismatch";
        reason = oss.str();
        return false;
      }
    }
    return true;
  };
  return cmpSteps(a.bankAL, b.bankAL, "A.L") &&
         cmpSteps(a.bankAR, b.bankAR, "A.R") &&
         cmpSteps(a.bankBL, b.bankBL, "B.L") &&
         cmpSteps(a.bankBR, b.bankBR, "B.R");
}

void runPluginStateTests(std::vector<TestResult>& out) {
  // V21: Binary MRSE state save/restore + corrupt/truncated/unknown-version rejection + audio continuation
  {
    TestResult r{};
    r.id = "V21";
    r.name = "Binary MRSE state round-trip, corruption guards, and audio recall";

    MorsePluginEngine eng1;
    eng1.prepare(48000.0, 256);
    eng1.loadFactoryPreset(15, true); // 16. FRACTURED GLASS (independent stereo)
    eng1.setParameterPlainFromUi(kParamSync, 0.0);
    eng1.setParameterPlainFromUi(kParamBpm, 134.5);
    eng1.setParameterPlainFromUi(kParamSwing, 0.61);
    eng1.setParameterPlainFromUi(kParamGate, 0.58);
    eng1.setParameterPlainFromUi(kParamAttack, 3.2);
    eng1.setParameterPlainFromUi(kParamRelease, 11.4);
    eng1.setParameterPlainFromUi(kParamChain, 5.0); // ABBA
    MorseStepData customStep{ 1, 1, 3, 0.77f, 0.42f };
    eng1.setStepFromUi(1, 1, 5, customStep);

    const std::vector<uint8_t> bin = eng1.getStateBinary();

    // Restore into fresh engine
    MorsePluginEngine eng2;
    eng2.prepare(48000.0, 256);
    const StateLoadStatus okStatus = eng2.setStateBinary(bin.data(), bin.size(), true);

    std::string diffReason;
    const bool structMatch =
        (okStatus == StateLoadStatus::Ok) && statesEqual(eng1.hostState(), eng2.hostState(), diffReason);

    // Corrupt checksum test
    std::vector<uint8_t> badCrc = bin;
    badCrc[badCrc.size() / 2] ^= 0x5Au;
    MorsePluginStateData dummy{};
    const StateLoadStatus stCrc = deserializePluginStateBinary(badCrc.data(), badCrc.size(), dummy);

    // Truncated buffer test
    const StateLoadStatus stTrunc = deserializePluginStateBinary(bin.data(), 12, dummy);

    // Bad magic test
    std::vector<uint8_t> badMagic = bin;
    badMagic[0] = 'X';
    const StateLoadStatus stMagic = deserializePluginStateBinary(badMagic.data(), badMagic.size(), dummy);

    // Unsupported future version test (patch version to 99 and recompute CRC)
    std::vector<uint8_t> futureVer = bin;
    futureVer[4] = 99;
    futureVer[5] = 0;
    futureVer[6] = 0;
    futureVer[7] = 0;
    const uint32_t newCrc = crc32Bytes(futureVer.data(), futureVer.size() - 4);
    futureVer[futureVer.size() - 4] = static_cast<uint8_t>(newCrc & 0xFFu);
    futureVer[futureVer.size() - 3] = static_cast<uint8_t>((newCrc >> 8) & 0xFFu);
    futureVer[futureVer.size() - 2] = static_cast<uint8_t>((newCrc >> 16) & 0xFFu);
    futureVer[futureVer.size() - 1] = static_cast<uint8_t>((newCrc >> 24) & 0xFFu);
    const StateLoadStatus stVer = deserializePluginStateBinary(futureVer.data(), futureVer.size(), dummy);

    // Verify audio equivalence after fresh reset on both engines
    eng1.prepare(48000.0, 256);
    eng2.prepare(48000.0, 256);
    const int32_t N = 2048;
    std::vector<float> inL(N, 0.8f), inR(N, -0.6f);
    std::vector<float> outL1(N), outR1(N), outL2(N), outR2(N);
    MorseHostContext noHost{};
    for (int32_t pos = 0; pos < N; pos += 256) {
      eng1.process(inL.data() + pos, inR.data() + pos, outL1.data() + pos, outR1.data() + pos, 256, noHost);
      eng2.process(inL.data() + pos, inR.data() + pos, outL2.data() + pos, outR2.data() + pos, 256, noHost);
    }
    compareBuffers(outL1, outL2, r.maxAbsDiff, r.bitMismatches);
    compareBuffers(outR1, outR2, r.maxAbsDiff, r.bitMismatches);

    r.passed = structMatch &&
               stCrc == StateLoadStatus::BadChecksum &&
               stTrunc == StateLoadStatus::Truncated &&
               stMagic == StateLoadStatus::BadMagic &&
               stVer == StateLoadStatus::UnsupportedVersion &&
               r.bitMismatches == 0;
    std::ostringstream oss;
    oss << "bytes=" << bin.size()
        << " structMatch=" << (structMatch ? "ok" : diffReason)
        << " guards(crc=" << static_cast<int>(stCrc)
        << ",trunc=" << static_cast<int>(stTrunc)
        << ",magic=" << static_cast<int>(stMagic)
        << ",ver=" << static_cast<int>(stVer) << ")"
        << " audioBitMismatches=" << r.bitMismatches;
    r.detail = oss.str();
    out.push_back(r);
  }

  // V22: Web MORSE JSON preset export/import round-trip across multiple presets
  {
    TestResult r{};
    r.id = "V22";
    r.name = "Web MORSE JSON preset export/import round-trip parity";

    bool allOk = true;
    std::string failMsg;
    const int presetsToTest[] = { 0, 2, 7, 12, 13, 15 };
    for (int idx : presetsToTest) {
      MorsePluginStateData orig{};
      loadFactoryPresetIntoState(idx, orig);
      // Ensure sync/bypass/factoryPreset/pattern match default json import semantics
      orig.plainParams[paramIdToIndex(kParamSync)] = 1.0;
      orig.plainParams[paramIdToIndex(kParamBypass)] = 0.0;
      orig.plainParams[paramIdToIndex(kParamFactoryPreset)] = static_cast<double>(kMorseDefaultPresetIndex);
      orig.plainParams[paramIdToIndex(kParamPattern)] = 0.0;

      const std::string json = exportPluginStateToWebJson(orig, kMorseFactoryPresets[idx].name);
      MorsePluginStateData imported{};
      if (!importPluginStateFromWebJson(json, imported)) {
        allOk = false;
        failMsg = std::string("import failed for preset ") + kMorseFactoryPresets[idx].name;
        break;
      }
      if (!statesEqual(orig, imported, failMsg)) {
        allOk = false;
        failMsg = std::string("preset ") + kMorseFactoryPresets[idx].name + ": " + failMsg;
        break;
      }
    }

    // Also reject malformed JSON cleanly
    MorsePluginStateData dummy{};
    const bool rejectBad = !importPluginStateFromWebJson("{\"garbage\":123}", dummy);

    r.passed = allOk && rejectBad;
    r.detail = r.passed ? "6/6 canonical presets round-tripped cleanly via Web JSON + bad JSON rejected"
                        : failMsg;
    out.push_back(r);
  }
}

} // namespace morse_plugin_tests
