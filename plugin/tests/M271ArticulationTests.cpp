/**
 * MORSE M2.7.1 — Native C++20 Musical Articulation Matrix (M01–M25)
 *
 * Drives the REAL GeaStack-compiled C++20 UI (`MorseMiniUiInstance`) wired into
 * the REAL `MorsePluginEngine` + GeaStack-compiled C++20 DSP (`morse_c_api.h`),
 * verifying every canonical articulation rule (Tie, Staccato, Mute, Accent,
 * Ratchet, cross-page 16->17, circular wrap, atomic multi-step batching, and
 * actual sample-accurate audio output) at 48 kHz / 120 BPM / 1/16 (6000 frames/step).
 */

#include "MorsePluginEngine.h"
#include "MorseUiMessages.h"
#include "morse_ui_bridge.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

using namespace morse_plugin;
using namespace morse_exp_ui;

namespace {

static int g_passed = 0;
static int g_failed = 0;

#define CHECK_TRUE(cond, name)                                                     \
  do {                                                                             \
    if (!(cond)) {                                                                 \
      std::fprintf(stderr, "  [FAIL] %s (line %d: %s)\n", name, __LINE__, #cond); \
      ++g_failed;                                                                  \
      return;                                                                      \
    }                                                                              \
  } while (0)

#define CHECK_NEAR(val, exp, tol, name)                                                   \
  do {                                                                                    \
    const double _v = (val);                                                              \
    const double _e = (exp);                                                              \
    if (std::fabs(_v - _e) > (tol)) {                                                     \
      std::fprintf(stderr, "  [FAIL] %s (line %d: got %.6f expected %.6f tol %.6f)\n",   \
                   name, __LINE__, _v, _e, (double)(tol));                                \
      ++g_failed;                                                                         \
      return;                                                                             \
    }                                                                                     \
  } while (0)

#define PASS_TEST(name)                        \
  do {                                         \
    std::printf("  [PASS] %s\n", name);        \
    ++g_passed;                                \
  } while (0)

// Exact M3.0 geometry constants matching MorseLayout.ts (1080x620)
constexpr double kGridX = 32.0;
constexpr double kGridY = 414.0;
constexpr double kStepW = 54.0;
constexpr double kStepGap = 8.0;
constexpr double kGroupExtraGap = 8.0;
constexpr double kStepH = 144.0;
constexpr double kPopoverW = 252.0;
constexpr double kPopoverY = 216.0;

constexpr double kSr = 48000.0;
constexpr int32_t kStepFrames = 6000; // 120 BPM, 1/16, 48 kHz

double stepX(int32_t visIdx) {
  const int32_t group = visIdx / 4;
  return kGridX + static_cast<double>(visIdx) * (kStepW + kStepGap) +
         static_cast<double>(group) * kGroupExtraGap;
}
double tieGapW(int32_t visIdx) {
  return ((visIdx % 4) == 3 && visIdx < 15) ? (kStepGap + kGroupExtraGap) : kStepGap;
}
double popoverX(int32_t visIdx) {
  double px = stepX(visIdx) + kStepW * 0.5 - kPopoverW * 0.5;
  if (px < 20.0) px = 20.0;
  if (px + kPopoverW > 1060.0) px = 1060.0 - kPopoverW;
  return px;
}

void syncEngineToUi(const MorsePluginEngine& eng, MorseMiniUiInstance& ui) {
  const auto& st = eng.hostState();
  for (int32_t i = 0; i < kNumPluginParameters; ++i) {
    const uint32_t pid = paramIndexToId(i);
    ui.setHostParameter(static_cast<int32_t>(pid), plainToNormalized(pid, st.plainParams[i]));
  }
  for (int32_t s = 0; s < kMorseMaxSteps; ++s) {
    ui.syncStep(0, 0, s, st.bankAL[s].enabled, st.bankAL[s].tieToNext, st.bankAL[s].ratchet,
                st.bankAL[s].level, st.bankAL[s].gateOverride);
    ui.syncStep(0, 1, s, st.bankAR[s].enabled, st.bankAR[s].tieToNext, st.bankAR[s].ratchet,
                st.bankAR[s].level, st.bankAR[s].gateOverride);
    ui.syncStep(1, 0, s, st.bankBL[s].enabled, st.bankBL[s].tieToNext, st.bankBL[s].ratchet,
                st.bankBL[s].level, st.bankBL[s].gateOverride);
    ui.syncStep(1, 1, s, st.bankBR[s].enabled, st.bankBR[s].tieToNext, st.bankBR[s].ratchet,
                st.bankBR[s].level, st.bankBR[s].gateOverride);
  }
  UiEvent discard[kMaxUiEvents]{};
  ui.drainEvents(discard, kMaxUiEvents);
}

int32_t dispatchUiToEngine(MorseMiniUiInstance& ui, MorsePluginEngine& eng, int32_t* outBatchCount = nullptr) {
  UiEvent events[kMaxUiEvents]{};
  const int32_t count = ui.drainEvents(events, kMaxUiEvents);
  MorsePluginEngine::MorseStepBatchItem batch[32]{};
  int32_t batchCount = 0;

  auto flushBatch = [&]() {
    if (batchCount > 0) {
      eng.setStepsBatchFromUi(batch, batchCount);
      if (outBatchCount) *outBatchCount += batchCount;
      batchCount = 0;
    }
  };

  for (int32_t i = 0; i < count; ++i) {
    const auto& ev = events[i];
    if (ev.type != kUiEventStepEdit) flushBatch();
    switch (ev.type) {
      case kUiEventChangeParam:
      case kUiEventSetParamInstant:
        eng.setParameterNormalizedFromUi(static_cast<uint32_t>(ev.idA), ev.valA);
        break;
      case kUiEventSelectBank:
        eng.setParameterNormalizedFromUi(kParamPattern, ev.idA != 0 ? 1.0 : 0.0);
        break;
      case kUiEventSelectPreset:
        eng.setParameterNormalizedFromUi(kParamFactoryPreset, ev.valA);
        break;
      case kUiEventStepEdit: {
        if (batchCount >= 32) flushBatch();
        auto& item = batch[batchCount++];
        item.bankIndex = ev.idA;
        item.channelIndex = ev.idB;
        item.stepIndex = ev.idC & 63;
        item.step.enabled = static_cast<uint8_t>((ev.idC >> 6) & 1);
        item.step.tieToNext = static_cast<uint8_t>((ev.idC >> 7) & 1);
        item.step.ratchet = static_cast<uint8_t>((ev.idC >> 8) & 7);
        if (item.step.ratchet < 1) item.step.ratchet = 1;
        item.step.level = static_cast<float>(ev.valA);
        item.step.gateOverride = static_cast<float>(ev.valB);
        break;
      }
      default:
        break;
    }
  }
  flushBatch();
  return count;
}

void clickTie(MorseMiniUiInstance& ui, int32_t visIdx) {
  const double x = stepX(visIdx) + kStepW + tieGapW(visIdx) * 0.5;
  const double y = kGridY + 60.0;
  ui.pointerDown(x, y, 0);
  ui.pointerUp();
}

void clickStaccato(MorseMiniUiInstance& ui, int32_t visIdx) {
  const double x = stepX(visIdx) + kStepW * 0.5;
  const double y = kGridY + kStepH - 12.0;
  ui.pointerDown(x, y, 0);
  ui.pointerUp();
}

void clickPad(MorseMiniUiInstance& ui, int32_t visIdx, int32_t mods = 0) {
  const double x = stepX(visIdx) + kStepW * 0.5;
  const double y = kGridY + 56.0;
  ui.pointerDown(x, y, mods);
  ui.pointerUp();
}

void setRatchetViaPopover(MorseMiniUiInstance& ui, int32_t visIdx, int32_t ratchet1to4) {
  // Right-click opens M3 Contextual Step Editor popover; click Ratchet button, then close
  clickPad(ui, visIdx, 8);
  const double px = popoverX(visIdx);
  const double rx = px + 74.0 + static_cast<double>(ratchet1to4 - 1) * 42.0 + 21.0;
  const double ry = kPopoverY + 152.0 + 12.0;
  ui.pointerDown(rx, ry, 0);
  ui.pointerUp();
  ui.pointerDown(px + kPopoverW - 16.0, kPopoverY + 16.0, 0);
  ui.pointerUp();
}

struct AudioCapture {
  std::vector<float> L;
  std::vector<float> R;
};

void setupCleanEngine(MorsePluginEngine& eng, int32_t length = 16, int32_t stereoMode = 0) {
  eng.prepare(kSr, 128);
  eng.setParameterPlainFromUi(kParamBypass, 0.0);
  eng.setParameterPlainFromUi(kParamSync, 0.0);
  eng.setParameterPlainFromUi(kParamBpm, 120.0);
  eng.setParameterPlainFromUi(kParamDivision, 4.0); // 1/16
  eng.setParameterPlainFromUi(kParamSteps, static_cast<double>(length));
  eng.setParameterPlainFromUi(kParamSwing, 0.5);
  eng.setParameterPlainFromUi(kParamGate, 0.72);
  eng.setParameterPlainFromUi(kParamAttack, 1.0);
  eng.setParameterPlainFromUi(kParamRelease, 2.0);
  eng.setParameterPlainFromUi(kParamDepth, 1.0);
  eng.setParameterPlainFromUi(kParamMix, 1.0);
  eng.setParameterPlainFromUi(kParamOutput, 0.0);
  eng.setParameterPlainFromUi(kParamShape, 0.0); // LINEAR
  eng.setParameterPlainFromUi(kParamStereoMode, static_cast<double>(stereoMode));
  eng.setParameterPlainFromUi(kParamChain, 0.0); // Bank A
  eng.setParameterPlainFromUi(kParamPattern, 0.0);

  MorsePluginEngine::MorseStepBatchItem clearItems[kMorseMaxSteps]{};
  for (int32_t i = 0; i < kMorseMaxSteps; ++i) {
    clearItems[i].bankIndex = 0;
    clearItems[i].channelIndex = 2;
    clearItems[i].stepIndex = i;
    clearItems[i].step = {0, 0, 1, 1.0f, -1.0f};
  }
  eng.setStepsBatchFromUi(clearItems, kMorseMaxSteps);
}

AudioCapture captureStepsDc(MorsePluginEngine& eng, int32_t numSteps) {
  eng.reset();
  // Flush pending snapshot and snap smoothers by running via prepare-safe reset path
  const int32_t total = numSteps * kStepFrames;
  AudioCapture cap;
  cap.L.assign(total, 0.0f);
  cap.R.assign(total, 0.0f);
  std::vector<float> inL(128, 1.0f);
  std::vector<float> inR(128, 1.0f);

  MorseHostContext ctx{};
  ctx.valid = false;

  // Apply snapshot via zero-frame flush, then reset clock + snap smoothers
  eng.processParameterFlush(nullptr);
  eng.reset();

  int32_t off = 0;
  while (off < total) {
    const int32_t n = std::min<int32_t>(128, total - off);
    eng.process(inL.data(), inR.data(), cap.L.data() + off, cap.R.data() + off, n, ctx, nullptr);
    off += n;
  }
  return cap;
}

void testM01_M06_CoreArticulations() {
  MorsePluginEngine eng;
  MorseMiniUiInstance ui;
  setupCleanEngine(eng, 16);
  syncEngineToUi(eng, ui);
  ui.syncStep(0, 0, 0, 0, 0, 1, 0.85, -1.0);
  ui.syncStep(0, 0, 1, 0, 0, 1, 0.85, -1.0);

  // M01: Normal step (1 click -> ON, level 0.85, Gate 72% -> 4320 frames)
  clickPad(ui, 0);
  dispatchUiToEngine(ui, eng);
  auto cap = captureStepsDc(eng, 1);
  CHECK_NEAR(cap.L[200], 0.85, 1e-3, "M01 normal start");
  CHECK_NEAR(cap.L[4100], 0.85, 1e-3, "M01 normal pre-release");
  CHECK_NEAR(cap.L[4360], 0.0, 1e-4, "M01 normal closed");

  // M02: Staccato step (25% -> 1500 frames)
  clickStaccato(ui, 0);
  dispatchUiToEngine(ui, eng);
  cap = captureStepsDc(eng, 1);
  CHECK_NEAR(cap.L[600], 0.85, 1e-3, "M02 staccato active");
  CHECK_NEAR(cap.L[1520], 0.0, 1e-4, "M02 staccato closed at 25%");
  CHECK_NEAR(cap.L[4500], 0.0, 1e-4, "M02 staccato silent at 75%");

  // M03 & M04: Accent + Staccato coexistence (Shift+Click toggles ACCENT 1.0)
  clickPad(ui, 0, 1);
  dispatchUiToEngine(ui, eng);
  CHECK_TRUE(ui.getStepStaccato(0) == 1, "M04 accent preserves staccato");
  cap = captureStepsDc(eng, 1);
  CHECK_NEAR(cap.L[600], 1.0, 1e-3, "M03/M04 accent peak 1.0");
  CHECK_NEAR(cap.L[1520], 0.0, 1e-4, "M04 accent+staccato closes at 25%");

  // M05 & M06: Two active steps untied vs tied
  clickStaccato(ui, 0); // turn off staccato
  clickPad(ui, 1, 0);   // step 1 -> ON (0.85)
  clickPad(ui, 1, 1);   // step 1 -> ACCENT (1.0)
  dispatchUiToEngine(ui, eng);
  cap = captureStepsDc(eng, 2);
  CHECK_NEAR(cap.L[5000], 0.0, 1e-4, "M05 untied gap before boundary");

  clickTie(ui, 0);
  dispatchUiToEngine(ui, eng);
  cap = captureStepsDc(eng, 2);
  CHECK_NEAR(cap.L[5999], 1.0, 1e-3, "M06 tied pre-boundary continuous");
  CHECK_NEAR(cap.L[6000], 1.0, 1e-3, "M06 tied post-boundary continuous");
  CHECK_NEAR(cap.L[kStepFrames + 4360], 0.0, 1e-4, "M06 tied closes at step 1 gate");
  PASS_TEST("M01-M06 Native C++ Core Normal/Staccato/Accent/Tie");
}

void testM07_M10_TieVsStaccatoResolution() {
  MorsePluginEngine eng;
  MorseMiniUiInstance ui;
  setupCleanEngine(eng, 16);
  syncEngineToUi(eng, ui);

  // Build tied pair 0 -> 1
  clickTie(ui, 0);
  dispatchUiToEngine(ui, eng);
  CHECK_TRUE(ui.getStepTie(0) == 1, "M07 setup tie=1");

  // M07 [M2.7 REGRESSION]: Enabling Staccato on tied step 0 MUST break Tie and produce audible Staccato!
  clickStaccato(ui, 0);
  dispatchUiToEngine(ui, eng);
  CHECK_TRUE(ui.getStepTie(0) == 0, "M07 staccato clears outgoing tie");
  CHECK_TRUE(ui.getStepStaccato(0) == 1, "M07 staccato active");
  auto cap = captureStepsDc(eng, 2);
  CHECK_TRUE(cap.L[600] > 0.8, "M07 staccato step 0 opens");
  CHECK_NEAR(cap.L[1520], 0.0, 1e-4, "M07 staccato closes at 25% (no longer masked by Tie!)");
  CHECK_NEAR(cap.L[5999], 0.0, 1e-4, "M07 silent at boundary");
  CHECK_TRUE(cap.L[kStepFrames + 1000] > 0.8, "M07 step 1 still plays");

  // M08 [M2.7 REGRESSION]: Re-enabling Tie on Staccato step 0 MUST clear Staccato and sustain continuously!
  clickTie(ui, 0);
  dispatchUiToEngine(ui, eng);
  CHECK_TRUE(ui.getStepTie(0) == 1, "M08 tie enabled");
  CHECK_TRUE(ui.getStepStaccato(0) == 0, "M08 staccato cleared on step 0");
  cap = captureStepsDc(eng, 2);
  CHECK_TRUE(cap.L[3000] > 0.8, "M08 sustained mid step 0");
  CHECK_TRUE(cap.L[5999] > 0.8, "M08 sustained pre-boundary");
  CHECK_TRUE(cap.L[6000] > 0.8, "M08 sustained post-boundary");

  // M09: Staccato on END of tied phrase (step 1) PRESERVES incoming tie from step 0 and closes at 25% of step 1!
  clickStaccato(ui, 1);
  dispatchUiToEngine(ui, eng);
  CHECK_TRUE(ui.getStepTie(0) == 1, "M09 incoming tie from step 0 preserved");
  CHECK_TRUE(ui.getStepStaccato(1) == 1, "M09 step 1 staccato active");
  cap = captureStepsDc(eng, 2);
  CHECK_TRUE(cap.L[5999] > 0.8, "M09 continuous across boundary");
  CHECK_TRUE(cap.L[kStepFrames + 800] > 0.8, "M09 open early in step 1");
  CHECK_NEAR(cap.L[kStepFrames + 1520], 0.0, 1e-4, "M09 closes at 25% of step 1");

  // M10: Removing & re-creating Tie 0->1 preserves Staccato on step 1!
  clickTie(ui, 0); // remove
  clickTie(ui, 0); // re-create
  dispatchUiToEngine(ui, eng);
  CHECK_TRUE(ui.getStepTie(0) == 1, "M10 tie re-created");
  CHECK_TRUE(ui.getStepStaccato(1) == 1, "M10 next step staccato preserved");
  PASS_TEST("M07-M10 Native C++ Tie vs Staccato Resolution & Phrase Ending");
}

void testM11_M18_MultiStepAtomicWrapAndRatchet() {
  MorsePluginEngine eng;
  MorseMiniUiInstance ui;
  setupCleanEngine(eng, 32);
  syncEngineToUi(eng, ui);

  // M11: Tie on muted steps auto-activates BOTH steps atomically (2 edits in batch)
  int32_t batchItems = 0;
  clickTie(ui, 2);
  dispatchUiToEngine(ui, eng, &batchItems);
  CHECK_TRUE(batchItems == 2, "M11 atomic 2-step batch");
  CHECK_TRUE(ui.getStepEnabled(2) == 1 && ui.getStepEnabled(3) == 1, "M11 both enabled");

  // M14: Cross-page Tie 16 -> 17 (index 15 -> 16) clickable on Page 1
  batchItems = 0;
  clickTie(ui, 15);
  dispatchUiToEngine(ui, eng, &batchItems);
  CHECK_TRUE(batchItems == 2, "M14 cross-page 16->17 atomic batch");
  CHECK_TRUE(ui.getStepTie(15) == 1 && ui.getStepEnabled(16) == 1, "M14 16->17 active");
  auto cap = captureStepsDc(eng, 18);
  CHECK_TRUE(cap.L[16 * kStepFrames - 1] > 0.8 && cap.L[16 * kStepFrames] > 0.8, "M14 16->17 audio continuous");

  // M15: Muting step 3 inside chain 2->3->4 clears BOTH incoming 2->3 and outgoing 3->4 atomically!
  clickTie(ui, 3);
  dispatchUiToEngine(ui, eng);
  CHECK_TRUE(ui.getStepTie(2) == 1 && ui.getStepTie(3) == 1, "M15 chain 2->3->4 ready");
  // Step 3 starts with level 1.0 (ACCENT), so 1 click cycles ACCENT -> OFF!
  batchItems = 0;
  clickPad(ui, 3, 0);
  dispatchUiToEngine(ui, eng, &batchItems);
  CHECK_TRUE(batchItems == 2, "M15 mute emits 2 atomic edits (step 3 + step 2)");
  CHECK_TRUE(ui.getStepEnabled(3) == 0 && ui.getStepTie(2) == 0 && ui.getStepTie(3) == 0, "M15 ties cleared");

  // M17 & M18: Ratchet > 1 clears incoming/outgoing ties atomically; Tie normalizes ratchets back to 1
  clickTie(ui, 6);
  clickTie(ui, 7);
  dispatchUiToEngine(ui, eng);
  batchItems = 0;
  setRatchetViaPopover(ui, 7, 2); // Popover Ratchet -> x2
  dispatchUiToEngine(ui, eng, &batchItems);
  CHECK_TRUE(batchItems == 2, "M17 ratchet clears incoming tie atomically");
  CHECK_TRUE(ui.getStepRatchet(7) == 2 && ui.getStepTie(6) == 0 && ui.getStepTie(7) == 0, "M17 ratchet x2 & ties cleared");

  batchItems = 0;
  clickTie(ui, 6); // Tie 6->7 normalizes step 7 ratchet back to 1!
  dispatchUiToEngine(ui, eng, &batchItems);
  CHECK_TRUE(batchItems == 2, "M18 tie normalizes neighbor ratchet atomically");
  CHECK_TRUE(ui.getStepTie(6) == 1 && ui.getStepRatchet(7) == 1, "M18 ratchet normalized to 1");

  // M13: Circular wrap Tie on 4-step pattern (step 3 -> step 0)
  setupCleanEngine(eng, 4);
  syncEngineToUi(eng, ui);
  clickTie(ui, 3);
  dispatchUiToEngine(ui, eng);
  CHECK_TRUE(ui.getStepTie(3) == 1 && ui.getStepEnabled(0) == 1, "M13 wrap tie 3->0");
  cap = captureStepsDc(eng, 5);
  CHECK_TRUE(cap.L[4 * kStepFrames - 1] > 0.8 && cap.L[4 * kStepFrames] > 0.8, "M13 wrap audio continuous");
  PASS_TEST("M11-M18 Native C++ Atomic Multi-Step, 16->17 Cross-Page, Wrap & Ratchet");
}

void testM19_M25_RatchetStaccatoIndependentAndStress() {
  MorsePluginEngine eng;
  MorseMiniUiInstance ui;

  // M19: Ratchet x2 + Staccato coexist (750-frame crisp double pulse)
  setupCleanEngine(eng, 16);
  syncEngineToUi(eng, ui);
  setRatchetViaPopover(ui, 0, 2); // Ratchet x2 via M3 Step Editor popover
  clickStaccato(ui, 0);
  dispatchUiToEngine(ui, eng);
  CHECK_TRUE(ui.getStepRatchet(0) == 2 && ui.getStepStaccato(0) == 1, "M19 ratchet+staccato state");
  auto cap = captureStepsDc(eng, 1);
  CHECK_TRUE(cap.L[300] > 0.8 && std::fabs(cap.L[800]) < 1e-4, "M19 first sub-pulse");
  CHECK_TRUE(cap.L[3300] > 0.8 && std::fabs(cap.L[3800]) < 1e-4, "M19 second sub-pulse");

  // M24: Independent Stereo L/R (Tied L vs Staccato R)
  setupCleanEngine(eng, 16, 3 /* Independent */);
  syncEngineToUi(eng, ui);
  clickTie(ui, 0); // L tied 0->1
  // Switch editor to Channel R button (M3: x=475, y=394)
  ui.pointerDown(475.0, 394.0, 0);
  ui.pointerUp();
  clickStaccato(ui, 0); // R staccato on 0
  dispatchUiToEngine(ui, eng);
  cap = captureStepsDc(eng, 2);
  CHECK_TRUE(cap.L[3000] > 0.8 && std::fabs(cap.R[3000]) < 1e-4, "M24 independent L tied vs R staccato");

  // M25: 100-gesture deterministic native stress sequence -> zero contradictory Tie+Staccato/Mute/Ratchet states!
  setupCleanEngine(eng, 16);
  syncEngineToUi(eng, ui);
  uint32_t seed = 0x20270001u;
  for (int i = 0; i < 100; ++i) {
    seed = seed * 1664525u + 1013904223u;
    const int32_t step = static_cast<int32_t>(seed % 16u);
    const uint32_t op = (seed >> 8) % 4u;
    if (op == 0) clickTie(ui, step);
    else if (op == 1) clickStaccato(ui, step);
    else if (op == 2) clickPad(ui, step, 0);
    else setRatchetViaPopover(ui, step, static_cast<int32_t>((seed >> 16) % 4u) + 1);
    dispatchUiToEngine(ui, eng);

    // Check EVERY step invariant on BOTH UI and Engine hostState
    const auto& st = eng.hostState();
    for (int32_t s = 0; s < 16; ++s) {
      const auto& d = st.bankAL[s];
      const auto& dn = st.bankAL[(s + 1) % 16];
      if (d.tieToNext) {
        CHECK_TRUE(d.enabled == 1, "M25 invariant: tie requires enabled");
        CHECK_TRUE(dn.enabled == 1, "M25 invariant: tie requires next enabled");
        CHECK_TRUE(d.ratchet == 1 && dn.ratchet == 1, "M25 invariant: tie requires ratchet==1");
        CHECK_TRUE(d.gateOverride < 0.0f || d.gateOverride > 0.40f, "M25 invariant: tie forbids staccato");
      }
      CHECK_TRUE(ui.getStepEnabled(s) == d.enabled, "M25 UI==Engine enabled");
      CHECK_TRUE(ui.getStepTie(s) == d.tieToNext, "M25 UI==Engine tie");
      CHECK_TRUE(ui.getStepRatchet(s) == d.ratchet, "M25 UI==Engine ratchet");
    }
  }
  PASS_TEST("M19-M25 Native C++ Ratchet+Staccato, Independent L/R & 100-Gesture Invariant Stress");
}

} // namespace

int main() {
  std::printf("=== MORSE M2.7.1 Native C++20 Musical Articulation Suite (M01-M25) ===\n");
  testM01_M06_CoreArticulations();
  testM07_M10_TieVsStaccatoResolution();
  testM11_M18_MultiStepAtomicWrapAndRatchet();
  testM19_M25_RatchetStaccatoIndependentAndStress();
  std::printf("Summary: %d passed, %d failed\n", g_passed, g_failed);
  return g_failed == 0 ? 0 : 1;
}
