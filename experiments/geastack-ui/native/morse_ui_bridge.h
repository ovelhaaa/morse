#pragma once

#include <cstdint>
#include <memory>

namespace morse_exp_ui {

constexpr int kMaxCommands = 1024;
constexpr int kCmdStride = 8;
constexpr int kMaxTextChars = 4096;

constexpr int kCmdFillRect = 1;
constexpr int kCmdStrokeRect = 2;
constexpr int kCmdFillRRect = 3;
constexpr int kCmdStrokeRRect = 4;
constexpr int kCmdDrawLine = 5;
constexpr int kCmdFillCircle = 6;
constexpr int kCmdDrawArc = 7;
constexpr int kCmdDrawText = 8;
constexpr int kCmdPushClip = 9;
constexpr int kCmdPopClip = 10;

constexpr int kTextAlignLeft = 0;
constexpr int kTextAlignCenter = 1;
constexpr int kTextAlignRight = 2;

struct CommandSnapshot {
  int count = 0;
  int textLen = 0;
  int32_t opcodes[kMaxCommands]{};
  uint32_t colors[kMaxCommands]{};
  double params[kMaxCommands * kCmdStride]{};
  char textArena[kMaxTextChars]{};
};

class MorseMiniUiInstance {
public:
  MorseMiniUiInstance();
  ~MorseMiniUiInstance();

  MorseMiniUiInstance(const MorseMiniUiInstance&) = delete;
  MorseMiniUiInstance& operator=(const MorseMiniUiInstance&) = delete;

  int baseWidth() const noexcept;
  int baseHeight() const noexcept;

  // Generates render commands via GeaStack-compiled canonical TS into caller-owned snapshot (0 allocs).
  int renderFrame(CommandSnapshot& out) noexcept;

  // Pointer & wheel interactions (logical 900x420 coordinates)
  bool pointerDown(double x, double y, int button = 0) noexcept;
  bool pointerMove(double x, double y) noexcept;
  bool pointerUp() noexcept;
  bool wheel(double x, double y, double deltaY) noexcept;

  // Parameter & state sync API
  void setBpm(double bpm) noexcept;
  void setDivision(int divIdx) noexcept;
  int getDivision() const noexcept;
  void setKnob(int idx, double normalizedValue) noexcept;
  double getKnob(int idx) const noexcept;
  void setBank(int bank) noexcept;
  int getBank() const noexcept;
  void setBypass(bool bypassed) noexcept;
  bool getBypass() const noexcept;
  void setPlayhead(int step) noexcept;
  void setActiveLength(int len) noexcept;
  int getActiveLength() const noexcept;
  int getStepMode(int idx) const noexcept;
  int getStepTie(int idx) const noexcept;
  int getStepStaccato(int idx) const noexcept;
  void setStepState(int idx, int mode, int tie, int staccato) noexcept;

  bool isDirty() const noexcept;
  int revision() const noexcept;
  int lastChangedParam() const noexcept;
  double lastChangedValue() const noexcept;

private:
  struct Impl;
  std::unique_ptr<Impl> impl_;
};

} // namespace morse_exp_ui
