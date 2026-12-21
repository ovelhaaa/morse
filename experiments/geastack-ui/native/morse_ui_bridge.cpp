#include "morse_ui_bridge.h"

#include "morse_ui_generated_binding.hpp"

#include <mutex>

namespace {

std::once_flag g_uiRuntimeInitOnce;

void ensureUiRuntimeInitialized() {
  std::call_once(g_uiRuntimeInitOnce, []() {
    morse_ui_gea_top_level();
  });
}

} // namespace

namespace morse_exp_ui {

struct MorseMiniUiInstance::Impl {
  gea::Ref<MORSE_UI_GEA_SLOT_TYPE> slot;
};

MorseMiniUiInstance::MorseMiniUiInstance() : impl_(std::make_unique<Impl>()) {
  ensureUiRuntimeInitialized();
  impl_->slot = MORSE_UI_GEA_API_GLOBAL->createSlot();
}

MorseMiniUiInstance::~MorseMiniUiInstance() = default;

int MorseMiniUiInstance::baseWidth() const noexcept {
  return static_cast<int>(MORSE_UI_GEA_API_GLOBAL->baseWidth());
}

int MorseMiniUiInstance::baseHeight() const noexcept {
  return static_cast<int>(MORSE_UI_GEA_API_GLOBAL->baseHeight());
}

int MorseMiniUiInstance::renderFrame(CommandSnapshot& out) noexcept {
  const int count = static_cast<int>(MORSE_UI_GEA_API_GLOBAL->renderFrame(impl_->slot));
  const int clamped = count < 0 ? 0 : (count > kMaxCommands ? kMaxCommands : count);
  out.count = clamped;

  for (int i = 0; i < clamped; ++i) {
    out.opcodes[i] = static_cast<int32_t>(
        MORSE_UI_GEA_API_GLOBAL->getCommandOpcode(impl_->slot, static_cast<double>(i)));
    const double packedColor =
        MORSE_UI_GEA_API_GLOBAL->getCommandColor(impl_->slot, static_cast<double>(i));
    out.colors[i] = static_cast<uint32_t>(static_cast<uint64_t>(packedColor));
    const int base = i * kCmdStride;
    for (int f = 0; f < kCmdStride; ++f) {
      out.params[base + f] = MORSE_UI_GEA_API_GLOBAL->getCommandParam(
          impl_->slot, static_cast<double>(i), static_cast<double>(f));
    }
  }

  const int tLen = static_cast<int>(MORSE_UI_GEA_API_GLOBAL->getTextArenaLength(impl_->slot));
  const int clampedText = tLen < 0 ? 0 : (tLen > kMaxTextChars ? kMaxTextChars : tLen);
  out.textLen = clampedText;
  for (int i = 0; i < clampedText; ++i) {
    const int ch = static_cast<int>(
        MORSE_UI_GEA_API_GLOBAL->getTextArenaChar(impl_->slot, static_cast<double>(i)));
    out.textArena[i] = (ch >= 32 && ch <= 126) ? static_cast<char>(ch) : ' ';
  }
  return clamped;
}

bool MorseMiniUiInstance::pointerDown(double x, double y, int button) noexcept {
  return MORSE_UI_GEA_API_GLOBAL->pointerDown(impl_->slot, x, y, static_cast<double>(button)) != 0.0;
}

bool MorseMiniUiInstance::pointerMove(double x, double y) noexcept {
  return MORSE_UI_GEA_API_GLOBAL->pointerMove(impl_->slot, x, y) != 0.0;
}

bool MorseMiniUiInstance::pointerUp() noexcept {
  return MORSE_UI_GEA_API_GLOBAL->pointerUp(impl_->slot) != 0.0;
}

bool MorseMiniUiInstance::wheel(double x, double y, double deltaY) noexcept {
  return MORSE_UI_GEA_API_GLOBAL->wheel(impl_->slot, x, y, deltaY) != 0.0;
}

void MorseMiniUiInstance::setBpm(double bpm) noexcept {
  MORSE_UI_GEA_API_GLOBAL->setBpm(impl_->slot, bpm);
}

void MorseMiniUiInstance::setDivision(int divIdx) noexcept {
  MORSE_UI_GEA_API_GLOBAL->setDivision(impl_->slot, static_cast<double>(divIdx));
}

int MorseMiniUiInstance::getDivision() const noexcept {
  return static_cast<int>(MORSE_UI_GEA_API_GLOBAL->getDivision(impl_->slot));
}

void MorseMiniUiInstance::setKnob(int idx, double normalizedValue) noexcept {
  MORSE_UI_GEA_API_GLOBAL->setKnob(impl_->slot, static_cast<double>(idx), normalizedValue);
}

double MorseMiniUiInstance::getKnob(int idx) const noexcept {
  return MORSE_UI_GEA_API_GLOBAL->getKnob(impl_->slot, static_cast<double>(idx));
}

void MorseMiniUiInstance::setBank(int bank) noexcept {
  MORSE_UI_GEA_API_GLOBAL->setBank(impl_->slot, bank ? 1.0 : 0.0);
}

int MorseMiniUiInstance::getBank() const noexcept {
  return static_cast<int>(MORSE_UI_GEA_API_GLOBAL->getBank(impl_->slot));
}

void MorseMiniUiInstance::setBypass(bool bypassed) noexcept {
  MORSE_UI_GEA_API_GLOBAL->setBypass(impl_->slot, bypassed ? 1.0 : 0.0);
}

bool MorseMiniUiInstance::getBypass() const noexcept {
  return MORSE_UI_GEA_API_GLOBAL->getBypass(impl_->slot) != 0.0;
}

void MorseMiniUiInstance::setPlayhead(int step) noexcept {
  MORSE_UI_GEA_API_GLOBAL->setPlayhead(impl_->slot, static_cast<double>(step));
}

void MorseMiniUiInstance::setActiveLength(int len) noexcept {
  MORSE_UI_GEA_API_GLOBAL->setActiveLength(impl_->slot, static_cast<double>(len));
}

int MorseMiniUiInstance::getActiveLength() const noexcept {
  return static_cast<int>(MORSE_UI_GEA_API_GLOBAL->getActiveLength(impl_->slot));
}

int MorseMiniUiInstance::getStepMode(int idx) const noexcept {
  return static_cast<int>(MORSE_UI_GEA_API_GLOBAL->getStepMode(impl_->slot, static_cast<double>(idx)));
}

int MorseMiniUiInstance::getStepTie(int idx) const noexcept {
  return static_cast<int>(MORSE_UI_GEA_API_GLOBAL->getStepTie(impl_->slot, static_cast<double>(idx)));
}

int MorseMiniUiInstance::getStepStaccato(int idx) const noexcept {
  return static_cast<int>(
      MORSE_UI_GEA_API_GLOBAL->getStepStaccato(impl_->slot, static_cast<double>(idx)));
}

void MorseMiniUiInstance::setStepState(int idx, int mode, int tie, int staccato) noexcept {
  MORSE_UI_GEA_API_GLOBAL->setStepState(impl_->slot,
                                        static_cast<double>(idx),
                                        static_cast<double>(mode),
                                        static_cast<double>(tie),
                                        static_cast<double>(staccato));
}

bool MorseMiniUiInstance::isDirty() const noexcept {
  return MORSE_UI_GEA_API_GLOBAL->getDirty(impl_->slot) != 0.0;
}

int MorseMiniUiInstance::revision() const noexcept {
  return static_cast<int>(MORSE_UI_GEA_API_GLOBAL->getRevision(impl_->slot));
}

int MorseMiniUiInstance::lastChangedParam() const noexcept {
  return static_cast<int>(MORSE_UI_GEA_API_GLOBAL->getLastChangedParam(impl_->slot));
}

double MorseMiniUiInstance::lastChangedValue() const noexcept {
  return MORSE_UI_GEA_API_GLOBAL->getLastChangedValue(impl_->slot);
}

} // namespace morse_exp_ui
