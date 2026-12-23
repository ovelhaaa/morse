#include "morse_rasterizer.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>

namespace morse_exp_ui {
namespace {

constexpr double kPi = 3.14159265358979323846;
constexpr double kTwoPi = 6.28318530717958647692;

struct ClipRect {
  int x0;
  int y0;
  int x1;
  int y1;
};

struct Color {
  uint8_t r;
  uint8_t g;
  uint8_t b;
  uint8_t a;
};

inline Color unpackColor(uint32_t c) noexcept {
  return {
      static_cast<uint8_t>((c >> 24) & 0xFFu),
      static_cast<uint8_t>((c >> 16) & 0xFFu),
      static_cast<uint8_t>((c >> 8) & 0xFFu),
      static_cast<uint8_t>(c & 0xFFu),
  };
}

inline void blendPixel(uint8_t* rgba, int width, int x, int y, Color col, double coverage) noexcept {
  if (coverage <= 0.001) return;
  const double alpha = (static_cast<double>(col.a) / 255.0) * std::min(1.0, coverage);
  if (alpha <= 0.001) return;
  uint8_t* dst = rgba + (static_cast<size_t>(y) * static_cast<size_t>(width) + static_cast<size_t>(x)) * 4u;
  if (alpha >= 0.999) {
    dst[0] = col.r;
    dst[1] = col.g;
    dst[2] = col.b;
    dst[3] = 255;
    return;
  }
  const double inv = 1.0 - alpha;
  dst[0] = static_cast<uint8_t>(std::min(255.0, col.r * alpha + dst[0] * inv + 0.5));
  dst[1] = static_cast<uint8_t>(std::min(255.0, col.g * alpha + dst[1] * inv + 0.5));
  dst[2] = static_cast<uint8_t>(std::min(255.0, col.b * alpha + dst[2] * inv + 0.5));
  dst[3] = 255;
}

inline double roundedBoxSdf(double px, double py, double cx, double cy, double hx, double hy, double r) noexcept {
  const double qx = std::fabs(px - cx) - hx + r;
  const double qy = std::fabs(py - cy) - hy + r;
  const double ox = qx > 0.0 ? qx : 0.0;
  const double oy = qy > 0.0 ? qy : 0.0;
  const double outside = std::sqrt(ox * ox + oy * oy);
  const double inside = std::min(std::max(qx, qy), 0.0);
  return outside + inside - r;
}

void drawFillRect(Framebuffer& fb, const ClipRect& clip, double x, double y, double w, double h, Color col) noexcept {
  const int x0 = std::max(clip.x0, static_cast<int>(std::floor(x)));
  const int y0 = std::max(clip.y0, static_cast<int>(std::floor(y)));
  const int x1 = std::min(clip.x1, static_cast<int>(std::ceil(x + w)));
  const int y1 = std::min(clip.y1, static_cast<int>(std::ceil(y + h)));
  if (x0 >= x1 || y0 >= y1) return;

  if (col.a == 255 && x == std::floor(x) && y == std::floor(y) && w == std::floor(w) && h == std::floor(h)) {
    for (int py = y0; py < y1; ++py) {
      uint8_t* row = fb.rgba.data() + (static_cast<size_t>(py) * static_cast<size_t>(fb.width) + static_cast<size_t>(x0)) * 4u;
      for (int px = x0; px < x1; ++px) {
        row[0] = col.r;
        row[1] = col.g;
        row[2] = col.b;
        row[3] = 255;
        row += 4;
      }
    }
    return;
  }

  for (int py = y0; py < y1; ++py) {
    const double cy = std::min(y + h, static_cast<double>(py + 1)) - std::max(y, static_cast<double>(py));
    if (cy <= 0.0) continue;
    for (int px = x0; px < x1; ++px) {
      const double cx = std::min(x + w, static_cast<double>(px + 1)) - std::max(x, static_cast<double>(px));
      if (cx > 0.0) blendPixel(fb.rgba.data(), fb.width, px, py, col, cx * cy);
    }
  }
}

void drawRoundedRect(
    Framebuffer& fb,
    const ClipRect& clip,
    double x,
    double y,
    double w,
    double h,
    double radius,
    double strokeWidth,
    bool strokeOnly,
    Color col) noexcept {
  if (w <= 0.0 || h <= 0.0) return;
  const double r = std::max(0.0, std::min({ radius, w * 0.5, h * 0.5 }));
  const double pad = strokeOnly ? strokeWidth * 0.5 + 1.5 : 1.5;
  const int x0 = std::max(clip.x0, static_cast<int>(std::floor(x - pad)));
  const int y0 = std::max(clip.y0, static_cast<int>(std::floor(y - pad)));
  const int x1 = std::min(clip.x1, static_cast<int>(std::ceil(x + w + pad)));
  const int y1 = std::min(clip.y1, static_cast<int>(std::ceil(y + h + pad)));
  if (x0 >= x1 || y0 >= y1) return;

  const double cx = x + w * 0.5;
  const double cy = y + h * 0.5;
  const double hx = w * 0.5;
  const double hy = h * 0.5;
  const double halfStroke = strokeWidth * 0.5;

  const int innerX0 = static_cast<int>(std::ceil(x + r + 1.0));
  const int innerX1 = static_cast<int>(std::floor(x + w - r - 1.0));
  const int innerY0 = static_cast<int>(std::ceil(y + r + 1.0));
  const int innerY1 = static_cast<int>(std::floor(y + h - r - 1.0));
  const int flatX0 = static_cast<int>(std::ceil(x + 1.0));
  const int flatX1 = static_cast<int>(std::floor(x + w - 1.0));
  const int strokeSkipX0 = static_cast<int>(std::ceil(x + r + halfStroke + 1.5));
  const int strokeSkipX1 = static_cast<int>(std::floor(x + w - r - halfStroke - 1.5));
  const int strokeSkipY0 = static_cast<int>(std::ceil(y + r + halfStroke + 1.5));
  const int strokeSkipY1 = static_cast<int>(std::floor(y + h - r - halfStroke - 1.5));

  for (int py = y0; py < y1; ++py) {
    const double sy = static_cast<double>(py) + 0.5;
    if (!strokeOnly && col.a == 255 && py >= innerY0 && py < innerY1 && flatX0 < flatX1) {
      const int fx0 = std::max(x0, flatX0);
      const int fx1 = std::min(x1, flatX1);
      for (int px = x0; px < fx0; ++px) {
        const double d = roundedBoxSdf(static_cast<double>(px) + 0.5, sy, cx, cy, hx, hy, r);
        const double cov = std::clamp(0.5 - d, 0.0, 1.0);
        if (cov > 0.001) blendPixel(fb.rgba.data(), fb.width, px, py, col, cov);
      }
      uint8_t* row = fb.rgba.data() + (static_cast<size_t>(py) * static_cast<size_t>(fb.width) + static_cast<size_t>(fx0)) * 4u;
      for (int px = fx0; px < fx1; ++px) {
        row[0] = col.r;
        row[1] = col.g;
        row[2] = col.b;
        row[3] = 255;
        row += 4;
      }
      for (int px = fx1; px < x1; ++px) {
        const double d = roundedBoxSdf(static_cast<double>(px) + 0.5, sy, cx, cy, hx, hy, r);
        const double cov = std::clamp(0.5 - d, 0.0, 1.0);
        if (cov > 0.001) blendPixel(fb.rgba.data(), fb.width, px, py, col, cov);
      }
      continue;
    }

    if (strokeOnly && py >= strokeSkipY0 && py < strokeSkipY1 && strokeSkipX0 < strokeSkipX1) {
      const int sx0 = std::max(x0, strokeSkipX0);
      const int sx1 = std::min(x1, strokeSkipX1);
      for (int px = x0; px < sx0; ++px) {
        const double d = roundedBoxSdf(static_cast<double>(px) + 0.5, sy, cx, cy, hx, hy, r);
        const double cov = std::clamp(halfStroke + 0.5 - std::fabs(d), 0.0, 1.0);
        if (cov > 0.001) blendPixel(fb.rgba.data(), fb.width, px, py, col, cov);
      }
      for (int px = sx1; px < x1; ++px) {
        const double d = roundedBoxSdf(static_cast<double>(px) + 0.5, sy, cx, cy, hx, hy, r);
        const double cov = std::clamp(halfStroke + 0.5 - std::fabs(d), 0.0, 1.0);
        if (cov > 0.001) blendPixel(fb.rgba.data(), fb.width, px, py, col, cov);
      }
      continue;
    }

    for (int px = x0; px < x1; ++px) {
      if (!strokeOnly && col.a == 255 && px >= innerX0 && px < innerX1 && py >= innerY0 && py < innerY1) {
        uint8_t* dst = fb.rgba.data() + (static_cast<size_t>(py) * static_cast<size_t>(fb.width) + static_cast<size_t>(px)) * 4u;
        dst[0] = col.r;
        dst[1] = col.g;
        dst[2] = col.b;
        dst[3] = 255;
        continue;
      }
      const double sx = static_cast<double>(px) + 0.5;
      const double d = roundedBoxSdf(sx, sy, cx, cy, hx, hy, r);
      const double cov = strokeOnly
                             ? std::clamp(halfStroke + 0.5 - std::fabs(d), 0.0, 1.0)
                             : std::clamp(0.5 - d, 0.0, 1.0);
      if (cov > 0.001) {
        blendPixel(fb.rgba.data(), fb.width, px, py, col, cov);
      }
    }
  }
}

void drawCircle(Framebuffer& fb, const ClipRect& clip, double cx, double cy, double r, Color col) noexcept {
  const int x0 = std::max(clip.x0, static_cast<int>(std::floor(cx - r - 1.5)));
  const int y0 = std::max(clip.y0, static_cast<int>(std::floor(cy - r - 1.5)));
  const int x1 = std::min(clip.x1, static_cast<int>(std::ceil(cx + r + 1.5)));
  const int y1 = std::min(clip.y1, static_cast<int>(std::ceil(cy + r + 1.5)));
  for (int py = y0; py < y1; ++py) {
    const double dy = static_cast<double>(py) + 0.5 - cy;
    for (int px = x0; px < x1; ++px) {
      const double dx = static_cast<double>(px) + 0.5 - cx;
      const double dist = std::sqrt(dx * dx + dy * dy);
      const double cov = std::clamp(r + 0.5 - dist, 0.0, 1.0);
      if (cov > 0.001) blendPixel(fb.rgba.data(), fb.width, px, py, col, cov);
    }
  }
}

void drawLineSegment(
    Framebuffer& fb,
    const ClipRect& clip,
    double x1,
    double y1,
    double x2,
    double y2,
    double width,
    Color col) noexcept {
  const double halfW = std::max(0.5, width * 0.5);
  const double pad = halfW + 1.5;
  const int minX = std::max(clip.x0, static_cast<int>(std::floor(std::min(x1, x2) - pad)));
  const int minY = std::max(clip.y0, static_cast<int>(std::floor(std::min(y1, y2) - pad)));
  const int maxX = std::min(clip.x1, static_cast<int>(std::ceil(std::max(x1, x2) + pad)));
  const int maxY = std::min(clip.y1, static_cast<int>(std::ceil(std::max(y1, y2) + pad)));
  const double vx = x2 - x1;
  const double vy = y2 - y1;
  const double len2 = vx * vx + vy * vy;

  for (int py = minY; py < maxY; ++py) {
    const double sy = static_cast<double>(py) + 0.5;
    for (int px = minX; px < maxX; ++px) {
      const double sx = static_cast<double>(px) + 0.5;
      const double t = len2 > 1e-9 ? std::clamp(((sx - x1) * vx + (sy - y1) * vy) / len2, 0.0, 1.0) : 0.0;
      const double dx = sx - (x1 + t * vx);
      const double dy = sy - (y1 + t * vy);
      const double dist = std::sqrt(dx * dx + dy * dy);
      const double cov = std::clamp(halfW + 0.5 - dist, 0.0, 1.0);
      if (cov > 0.001) blendPixel(fb.rgba.data(), fb.width, px, py, col, cov);
    }
  }
}

void drawFilledPolygon(
    Framebuffer& fb,
    const ClipRect& clip,
    const double* polyX,
    const double* polyY,
    int start,
    int count,
    double scale,
    Color col) noexcept {
  if (count < 3) return;
  double minY = polyY[start] * scale;
  double maxY = minY;
  for (int i = 1; i < count; ++i) {
    const double py = polyY[start + i] * scale;
    if (py < minY) minY = py;
    if (py > maxY) maxY = py;
  }
  const int y0 = std::max(clip.y0, static_cast<int>(std::floor(minY)));
  const int y1 = std::min(clip.y1, static_cast<int>(std::ceil(maxY)));
  if (y0 >= y1) return;

  std::vector<double> nodes;
  nodes.reserve(16);

  for (int py = y0; py < y1; ++py) {
    const double sy = static_cast<double>(py) + 0.5;
    nodes.clear();
    int j = count - 1;
    for (int i = 0; i < count; ++i) {
      const double xi = polyX[start + i] * scale;
      const double yi = polyY[start + i] * scale;
      const double xj = polyX[start + j] * scale;
      const double yj = polyY[start + j] * scale;
      if ((yi < sy && yj >= sy) || (yj < sy && yi >= sy)) {
        const double denom = yj - yi;
        if (std::fabs(denom) > 1e-9) {
          nodes.push_back(xi + ((sy - yi) / denom) * (xj - xi));
        }
      }
      j = i;
    }
    if (nodes.size() < 2) continue;
    std::sort(nodes.begin(), nodes.end());
    for (size_t k = 0; k + 1 < nodes.size(); k += 2) {
      const double xStart = nodes[k];
      const double xEnd = nodes[k + 1];
      const int ix0 = std::max(clip.x0, static_cast<int>(std::floor(xStart)));
      const int ix1 = std::min(clip.x1, static_cast<int>(std::ceil(xEnd)));
      for (int px = ix0; px < ix1; ++px) {
        const double cov = std::min(xEnd, static_cast<double>(px + 1)) - std::max(xStart, static_cast<double>(px));
        if (cov > 0.001) {
          blendPixel(fb.rgba.data(), fb.width, px, py, col, cov);
        }
      }
    }
  }
}

void drawThickArc(
    Framebuffer& fb,
    const ClipRect& clip,
    double cx,
    double cy,
    double r,
    double startA,
    double endA,
    double width,
    Color col) noexcept {
  const double halfW = std::max(0.5, width * 0.5);
  const double outer = r + halfW + 1.5;
  const int x0 = std::max(clip.x0, static_cast<int>(std::floor(cx - outer)));
  const int y0 = std::max(clip.y0, static_cast<int>(std::floor(cy - outer)));
  const int x1 = std::min(clip.x1, static_cast<int>(std::ceil(cx + outer)));
  const int y1 = std::min(clip.y1, static_cast<int>(std::ceil(cy + outer)));

  double sweep = endA - startA;
  if (sweep <= 0.0) return;
  if (sweep > kTwoPi) sweep = kTwoPi;

  const double sx0 = cx + std::cos(startA) * r;
  const double sy0 = cy + std::sin(startA) * r;
  const double ex0 = cx + std::cos(endA) * r;
  const double ey0 = cy + std::sin(endA) * r;

  for (int py = y0; py < y1; ++py) {
    const double pyf = static_cast<double>(py) + 0.5;
    const double dy = pyf - cy;
    for (int px = x0; px < x1; ++px) {
      const double pxf = static_cast<double>(px) + 0.5;
      const double dx = pxf - cx;
      const double dist = std::sqrt(dx * dx + dy * dy);
      if (std::fabs(dist - r) > halfW + 1.5) continue;

      double ang = std::atan2(dy, dx) - startA;
      while (ang < 0.0) ang += kTwoPi;
      while (ang >= kTwoPi) ang -= kTwoPi;

      double dArc = 0.0;
      if (ang <= sweep) {
        dArc = std::fabs(dist - r);
      } else {
        const double ds = std::hypot(pxf - sx0, pyf - sy0);
        const double de = std::hypot(pxf - ex0, pyf - ey0);
        dArc = std::min(ds, de);
      }
      const double cov = std::clamp(halfW + 0.5 - dArc, 0.0, 1.0);
      if (cov > 0.001) blendPixel(fb.rgba.data(), fb.width, px, py, col, cov);
    }
  }
}

// Compact crisp 5x7 uppercase + digits + punctuation bitmap font (7 rows, low 5 bits per row, MSB left)
const uint8_t* glyph5x7(char c) noexcept {
  if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
  static constexpr uint8_t kSpace[7] = { 0, 0, 0, 0, 0, 0, 0 };
  static constexpr uint8_t kDigits[10][7] = {
      { 0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E }, // 0
      { 0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E }, // 1
      { 0x0E, 0x11, 0x01, 0x06, 0x08, 0x10, 0x1F }, // 2
      { 0x1E, 0x01, 0x01, 0x0E, 0x01, 0x01, 0x1E }, // 3
      { 0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02 }, // 4
      { 0x1F, 0x10, 0x1E, 0x01, 0x01, 0x11, 0x0E }, // 5
      { 0x06, 0x08, 0x10, 0x1E, 0x11, 0x11, 0x0E }, // 6
      { 0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08 }, // 7
      { 0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E }, // 8
      { 0x0E, 0x11, 0x11, 0x0F, 0x01, 0x02, 0x0C }, // 9
  };
  static constexpr uint8_t kLetters[26][7] = {
      { 0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11 }, // A
      { 0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E }, // B
      { 0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E }, // C
      { 0x1C, 0x12, 0x11, 0x11, 0x11, 0x12, 0x1C }, // D
      { 0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F }, // E
      { 0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10 }, // F
      { 0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0F }, // G
      { 0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11 }, // H
      { 0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E }, // I
      { 0x07, 0x02, 0x02, 0x02, 0x02, 0x12, 0x0C }, // J
      { 0x11, 0x12, 0x14, 0x18, 0x14, 0x12, 0x11 }, // K
      { 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F }, // L
      { 0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11 }, // M
      { 0x11, 0x19, 0x15, 0x13, 0x11, 0x11, 0x11 }, // N
      { 0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E }, // O
      { 0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10 }, // P
      { 0x0E, 0x11, 0x11, 0x11, 0x15, 0x12, 0x0D }, // Q
      { 0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11 }, // R
      { 0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E }, // S
      { 0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04 }, // T
      { 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E }, // U
      { 0x11, 0x11, 0x11, 0x11, 0x11, 0x0A, 0x04 }, // V
      { 0x11, 0x11, 0x11, 0x15, 0x15, 0x1B, 0x11 }, // W
      { 0x11, 0x11, 0x0A, 0x04, 0x0A, 0x11, 0x11 }, // X
      { 0x11, 0x11, 0x0A, 0x04, 0x04, 0x04, 0x04 }, // Y
      { 0x1F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x1F }, // Z
  };
  static constexpr uint8_t kSlash[7] = { 0x01, 0x02, 0x02, 0x04, 0x08, 0x08, 0x10 };
  static constexpr uint8_t kPercent[7] = { 0x19, 0x19, 0x02, 0x04, 0x08, 0x13, 0x13 };
  static constexpr uint8_t kColon[7] = { 0x00, 0x04, 0x04, 0x00, 0x04, 0x04, 0x00 };
  static constexpr uint8_t kMinus[7] = { 0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00 };
  static constexpr uint8_t kPlus[7] = { 0x00, 0x04, 0x04, 0x1F, 0x04, 0x04, 0x00 };
  static constexpr uint8_t kAmp[7] = { 0x0C, 0x12, 0x14, 0x08, 0x15, 0x12, 0x0D };
  static constexpr uint8_t kPipe[7] = { 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04 };
  static constexpr uint8_t kDot[7] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x06 };
  static constexpr uint8_t kComma[7] = { 0x00, 0x00, 0x00, 0x00, 0x04, 0x04, 0x08 };
  static constexpr uint8_t kLt[7] = { 0x02, 0x04, 0x08, 0x10, 0x08, 0x04, 0x02 };
  static constexpr uint8_t kGt[7] = { 0x08, 0x04, 0x02, 0x01, 0x02, 0x04, 0x08 };
  static constexpr uint8_t kStar[7] = { 0x00, 0x15, 0x0E, 0x1F, 0x0E, 0x15, 0x00 };
  static constexpr uint8_t kLParen[7] = { 0x02, 0x04, 0x08, 0x08, 0x08, 0x04, 0x02 };
  static constexpr uint8_t kRParen[7] = { 0x08, 0x04, 0x02, 0x02, 0x02, 0x04, 0x08 };
  static constexpr uint8_t kLBrack[7] = { 0x0E, 0x08, 0x08, 0x08, 0x08, 0x08, 0x0E };
  static constexpr uint8_t kRBrack[7] = { 0x0E, 0x02, 0x02, 0x02, 0x02, 0x02, 0x0E };
  static constexpr uint8_t kQuest[7] = { 0x0E, 0x11, 0x01, 0x06, 0x04, 0x00, 0x04 };
  static constexpr uint8_t kUnder[7] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1F };
  static constexpr uint8_t kExcl[7] = { 0x04, 0x04, 0x04, 0x04, 0x04, 0x00, 0x04 };
  static constexpr uint8_t kEq[7] = { 0x00, 0x00, 0x1F, 0x00, 0x1F, 0x00, 0x00 };

  if (c >= '0' && c <= '9') return kDigits[c - '0'];
  if (c >= 'A' && c <= 'Z') return kLetters[c - 'A'];
  if (c == '/') return kSlash;
  if (c == '%') return kPercent;
  if (c == ':') return kColon;
  if (c == '-') return kMinus;
  if (c == '+') return kPlus;
  if (c == '&') return kAmp;
  if (c == '|') return kPipe;
  if (c == '.') return kDot;
  if (c == ',') return kComma;
  if (c == '<') return kLt;
  if (c == '>') return kGt;
  if (c == '*') return kStar;
  if (c == '(') return kLParen;
  if (c == ')') return kRParen;
  if (c == '[') return kLBrack;
  if (c == ']') return kRBrack;
  if (c == '?') return kQuest;
  if (c == '_') return kUnder;
  if (c == '!') return kExcl;
  if (c == '=') return kEq;
  return kSpace;
}

void drawTextRun(
    Framebuffer& fb,
    const ClipRect& clip,
    double x,
    double baselineY,
    double sizePx,
    int align,
    bool bold,
    Color col,
    const char* text,
    int len) noexcept {
  if (len <= 0) return;
  const double unit = std::max(0.85, (sizePx * 0.78) / 7.0);
  const double charAdvance = 6.0 * unit;
  const double totalW = static_cast<double>(len) * charAdvance - 1.0 * unit;

  double startX = x;
  if (align == 1) startX -= totalW * 0.5;
  else if (align == 2) startX -= totalW;

  // Match Canvas 2D / VSTGUI alphabetic baseline positioning
  const double topY = baselineY - 6.8 * unit;
  const double pxW = bold ? unit * 1.18 : unit * 0.96;
  const double pxH = unit * 0.98;

  for (int i = 0; i < len; ++i) {
    const uint8_t* rows = glyph5x7(text[i]);
    const double gx = startX + static_cast<double>(i) * charAdvance;
    for (int r = 0; r < 7; ++r) {
      const uint8_t bits = rows[r];
      if (!bits) continue;
      for (int c = 0; c < 5; ++c) {
        if ((bits & (1u << (4 - c))) != 0) {
          drawFillRect(fb, clip, gx + c * unit, topY + r * unit, pxW, pxH, col);
        }
      }
    }
  }
}

uint32_t crc32Update(uint32_t crc, const uint8_t* data, size_t len) noexcept {
  uint32_t c = crc ^ 0xFFFFFFFFu;
  for (size_t i = 0; i < len; ++i) {
    c ^= data[i];
    for (int k = 0; k < 8; ++k) {
      c = (c & 1u) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
    }
  }
  return c ^ 0xFFFFFFFFu;
}

void writeBe32(std::vector<uint8_t>& out, uint32_t v) {
  out.push_back(static_cast<uint8_t>((v >> 24) & 0xFFu));
  out.push_back(static_cast<uint8_t>((v >> 16) & 0xFFu));
  out.push_back(static_cast<uint8_t>((v >> 8) & 0xFFu));
  out.push_back(static_cast<uint8_t>(v & 0xFFu));
}

void appendPngChunk(std::vector<uint8_t>& png, const char type[4], const uint8_t* data, size_t len) {
  writeBe32(png, static_cast<uint32_t>(len));
  const size_t typeStart = png.size();
  png.insert(png.end(), type, type + 4);
  if (len > 0) png.insert(png.end(), data, data + len);
  const uint32_t crc = crc32Update(0u, png.data() + typeStart, 4u + len);
  writeBe32(png, crc);
}

} // namespace

void rasterizeCommands(const CommandSnapshot& cmds, Framebuffer& fb, double scale) noexcept {
  if (fb.width <= 0 || fb.height <= 0 || fb.rgba.size() < static_cast<size_t>(fb.width) * static_cast<size_t>(fb.height) * 4u) {
    return;
  }

  const ClipRect clip{ 0, 0, fb.width, fb.height };

  for (int i = 0; i < cmds.count; ++i) {
    const RenderCommand& cmd = cmds.commands[i];
    const Color col = unpackColor(cmd.color);

    switch (cmd.opcode) {
      case kCmdClear:
        drawFillRect(fb, clip, 0.0, 0.0, static_cast<double>(fb.width), static_cast<double>(fb.height), col);
        break;
      case kCmdFillRect:
        drawFillRect(fb, clip, cmd.x * scale, cmd.y * scale, cmd.w * scale, cmd.h * scale, col);
        break;
      case kCmdStrokeRect:
        drawRoundedRect(fb, clip, cmd.x * scale, cmd.y * scale, cmd.w * scale, cmd.h * scale,
                        0.0, std::max(1.0, cmd.p0) * scale, true, col);
        break;
      case kCmdFillRoundedRect:
        drawRoundedRect(fb, clip, cmd.x * scale, cmd.y * scale, cmd.w * scale, cmd.h * scale,
                        cmd.p0 * scale, 0.0, false, col);
        break;
      case kCmdStrokeRoundedRect:
        drawRoundedRect(fb, clip, cmd.x * scale, cmd.y * scale, cmd.w * scale, cmd.h * scale,
                        cmd.p0 * scale, std::max(1.0, cmd.p1) * scale, true, col);
        break;
      case kCmdFillCircle:
        drawCircle(fb, clip, cmd.x * scale, cmd.y * scale, cmd.p0 * scale, col);
        break;
      case kCmdStrokeCircle:
        drawThickArc(fb, clip, cmd.x * scale, cmd.y * scale, cmd.p0 * scale, 0.0, kTwoPi,
                     std::max(1.0, cmd.p1) * scale, col);
        break;
      case kCmdDrawArc:
        drawThickArc(fb, clip, cmd.x * scale, cmd.y * scale, cmd.w * scale, cmd.p0, cmd.p1,
                     std::max(1.0, cmd.h) * scale, col);
        break;
      case kCmdDrawLine:
        drawLineSegment(fb, clip, cmd.x * scale, cmd.y * scale, cmd.w * scale, cmd.h * scale,
                        std::max(1.0, cmd.p0) * scale, col);
        break;
      case kCmdDrawText: {
        if (cmd.textOffset >= 0 && cmd.textLength > 0 && cmd.textOffset + cmd.textLength <= cmds.textArenaUsed) {
          // Match RenderCommandBuffer.ts & MorseVstguiRenderer.cpp: w=fontSize, p0=align, p1=bold
          drawTextRun(fb, clip, cmd.x * scale, cmd.y * scale, cmd.w * scale,
                      static_cast<int>(std::lround(cmd.p0)), cmd.p1 >= 0.5, col,
                      cmds.textArena + cmd.textOffset, cmd.textLength);
        }
        break;
      }
      case kCmdDrawProgressBar: {
        const Color fillCol = unpackColor(cmd.color2);
        const double radius = cmd.p1 * scale;
        drawRoundedRect(fb, clip, cmd.x * scale, cmd.y * scale, cmd.w * scale, cmd.h * scale,
                        radius, 0.0, false, col);
        const double fillW = std::clamp(cmd.p0, 0.0, 1.0) * cmd.w * scale;
        if (fillW > 0.5) {
          drawRoundedRect(fb, clip, cmd.x * scale, cmd.y * scale, fillW, cmd.h * scale,
                          radius, 0.0, false, fillCol);
        }
        break;
      }
      case kCmdStrokePolyline: {
        const int start = static_cast<int>(std::lround(cmd.x));
        const int count = static_cast<int>(std::lround(cmd.y));
        const double sw = std::max(1.0, cmd.w) * scale;
        if (count >= 2 && start >= 0 && start + count <= cmds.polyUsed) {
          for (int k = 0; k + 1 < count; ++k) {
            drawLineSegment(
                fb, clip,
                cmds.polyX[start + k] * scale, cmds.polyY[start + k] * scale,
                cmds.polyX[start + k + 1] * scale, cmds.polyY[start + k + 1] * scale,
                sw, col);
          }
        }
        break;
      }
      case kCmdFillPolygon: {
        const int start = static_cast<int>(std::lround(cmd.x));
        const int count = static_cast<int>(std::lround(cmd.y));
        if (count >= 3 && start >= 0 && start + count <= cmds.polyUsed) {
          drawFilledPolygon(fb, clip, cmds.polyX, cmds.polyY, start, count, scale, col);
        }
        break;
      }
      default:
        break;
    }
  }
}

bool writeRgbaPng(const char* filePath, const Framebuffer& fb) {
  if (!filePath || fb.width <= 0 || fb.height <= 0) return false;

  const size_t rowBytes = static_cast<size_t>(fb.width) * 4u;
  const size_t rawSize = static_cast<size_t>(fb.height) * (rowBytes + 1u);
  std::vector<uint8_t> raw(rawSize);
  for (int y = 0; y < fb.height; ++y) {
    uint8_t* dst = raw.data() + static_cast<size_t>(y) * (rowBytes + 1u);
    dst[0] = 0u;
    std::memcpy(dst + 1u, fb.rgba.data() + static_cast<size_t>(y) * rowBytes, rowBytes);
  }

  std::vector<uint8_t> zstream;
  zstream.reserve(rawSize + (rawSize / 65535u + 2u) * 5u + 6u);
  zstream.push_back(0x78u);
  zstream.push_back(0x01u);

  size_t pos = 0;
  uint32_t s1 = 1u;
  uint32_t s2 = 0u;
  while (pos < raw.size()) {
    const size_t chunk = std::min<size_t>(65535u, raw.size() - pos);
    const bool finalBlock = (pos + chunk >= raw.size());
    zstream.push_back(finalBlock ? 0x01u : 0x00u);
    const uint16_t len16 = static_cast<uint16_t>(chunk);
    const uint16_t nlen16 = static_cast<uint16_t>(~len16);
    zstream.push_back(static_cast<uint8_t>(len16 & 0xFFu));
    zstream.push_back(static_cast<uint8_t>((len16 >> 8) & 0xFFu));
    zstream.push_back(static_cast<uint8_t>(nlen16 & 0xFFu));
    zstream.push_back(static_cast<uint8_t>((nlen16 >> 8) & 0xFFu));
    const uint8_t* src = raw.data() + pos;
    zstream.insert(zstream.end(), src, src + chunk);
    for (size_t i = 0; i < chunk; ++i) {
      s1 += src[i];
      if (s1 >= 65521u) s1 -= 65521u;
      s2 += s1;
      if (s2 >= 65521u) s2 -= 65521u;
    }
    pos += chunk;
  }
  const uint32_t adler = (s2 << 16) | s1;
  writeBe32(zstream, adler);

  static constexpr uint8_t kPngSig[8] = { 137, 80, 78, 71, 13, 10, 26, 10 };
  std::vector<uint8_t> png;
  png.reserve(zstream.size() + 64u);
  png.insert(png.end(), kPngSig, kPngSig + 8);

  std::vector<uint8_t> ihdr;
  writeBe32(ihdr, static_cast<uint32_t>(fb.width));
  writeBe32(ihdr, static_cast<uint32_t>(fb.height));
  ihdr.push_back(8u);
  ihdr.push_back(6u);
  ihdr.push_back(0u);
  ihdr.push_back(0u);
  ihdr.push_back(0u);
  appendPngChunk(png, "IHDR", ihdr.data(), ihdr.size());
  appendPngChunk(png, "IDAT", zstream.data(), zstream.size());
  appendPngChunk(png, "IEND", nullptr, 0);

  FILE* f = std::fopen(filePath, "wb");
  if (!f) return false;
  const size_t written = std::fwrite(png.data(), 1, png.size(), f);
  std::fclose(f);
  return written == png.size();
}

} // namespace morse_exp_ui
