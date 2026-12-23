#include "MorseVstguiRenderer.h"

#include "vstgui/lib/cgraphicspath.h"
#include "vstgui/lib/clinestyle.h"
#include "vstgui/lib/cstring.h"

#include <algorithm>
#include <cmath>
#include <string>

namespace morse_vst3 {

using namespace VSTGUI;

namespace {

static constexpr double kRadToDeg = 180.0 / 3.14159265358979323846;

inline bool rectsOverlap(const CRect& a, const CRect& b) noexcept {
  return !(a.right < b.left || a.left > b.right || a.bottom < b.top || a.top > b.bottom);
}

} // namespace

MorseVstguiRenderer::~MorseVstguiRenderer() {
  for (auto& kv : fontCache_) {
    if (kv.second) {
      kv.second->forget();
    }
  }
  fontCache_.clear();
}

CColor MorseVstguiRenderer::unpackColor(uint32_t rgba) noexcept {
  return CColor(
      static_cast<uint8_t>((rgba >> 24) & 0xFFu),
      static_cast<uint8_t>((rgba >> 16) & 0xFFu),
      static_cast<uint8_t>((rgba >> 8) & 0xFFu),
      static_cast<uint8_t>(rgba & 0xFFu));
}

CFontRef MorseVstguiRenderer::getCachedFont(double scaledPx, bool bold) {
  const int32_t sizeKey = std::max<int32_t>(7, static_cast<int32_t>(std::lround(scaledPx)));
  const uint32_t key = (static_cast<uint32_t>(sizeKey) << 1) | (bold ? 1u : 0u);
  auto it = fontCache_.find(key);
  if (it != fontCache_.end()) {
    return it->second;
  }
  const int32_t style = bold ? kBoldFace : kNormalFace;
  // Cross-platform clean sans-serif font family (DejaVu Sans on Linux, Segoe UI / Arial on Windows)
#if defined(_WIN32)
  auto* font = new CFontDesc("Segoe UI", static_cast<CCoord>(sizeKey), style);
#else
  auto* font = new CFontDesc("DejaVu Sans", static_cast<CCoord>(sizeKey), style);
#endif
  fontCache_[key] = font;
  return font;
}

void MorseVstguiRenderer::render(
    CDrawContext* ctx,
    const morse_exp_ui::CommandSnapshot& snap,
    const CRect& viewRect,
    const CRect& updateRect) {
  if (!ctx || snap.count <= 0) return;

  const double sx = viewRect.getWidth() / static_cast<double>(morse_exp_ui::kBaseWidth);
  const double sy = viewRect.getHeight() / static_cast<double>(morse_exp_ui::kBaseHeight);
  const double scale = std::min(sx, sy);
  const double ox = viewRect.left;
  const double oy = viewRect.top;

  auto mapX = [&](double x) -> CCoord { return static_cast<CCoord>(ox + x * sx); };
  auto mapY = [&](double y) -> CCoord { return static_cast<CCoord>(oy + y * sy); };
  auto mapRect = [&](double x, double y, double w, double h) -> CRect {
    return CRect(mapX(x), mapY(y), mapX(x + w), mapY(y + h));
  };

  ctx->setDrawMode(kAntiAliasing);
  ctx->setLineStyle(CLineStyle(CLineStyle::kLineCapRound, CLineStyle::kLineJoinRound));

  uint64_t drawn = 0;
  uint64_t culled = 0;

  for (int32_t i = 0; i < snap.count; ++i) {
    const auto& c = snap.commands[i];
    switch (c.opcode) {
      case morse_exp_ui::kCmdClear: {
        ctx->setFillColor(unpackColor(c.color));
        CRect clip = updateRect;
        clip.bound(viewRect);
        ctx->drawRect(clip, kDrawFilled);
        ++drawn;
        break;
      }

      case morse_exp_ui::kCmdFillRect: {
        const CRect r = mapRect(c.x, c.y, c.w, c.h);
        if (!rectsOverlap(r, updateRect)) { ++culled; break; }
        ctx->setFillColor(unpackColor(c.color));
        ctx->drawRect(r, kDrawFilled);
        ++drawn;
        break;
      }

      case morse_exp_ui::kCmdStrokeRect: {
        const CRect r = mapRect(c.x, c.y, c.w, c.h);
        CRect bounds = r;
        const CCoord sw = std::max<CCoord>(1.0, static_cast<CCoord>(c.p0 * scale));
        bounds.extend(sw, sw);
        if (!rectsOverlap(bounds, updateRect)) { ++culled; break; }
        ctx->setFrameColor(unpackColor(c.color));
        ctx->setLineWidth(sw);
        ctx->drawRect(r, kDrawStroked);
        ++drawn;
        break;
      }

      case morse_exp_ui::kCmdFillRoundedRect: {
        const CRect r = mapRect(c.x, c.y, c.w, c.h);
        if (!rectsOverlap(r, updateRect)) { ++culled; break; }
        const CCoord rad = static_cast<CCoord>(c.p0 * scale);
        if (auto path = owned(ctx->createRoundRectGraphicsPath(r, rad))) {
          ctx->setFillColor(unpackColor(c.color));
          ctx->drawGraphicsPath(path, CDrawContext::kPathFilled);
        } else {
          ctx->setFillColor(unpackColor(c.color));
          ctx->drawRect(r, kDrawFilled);
        }
        ++drawn;
        break;
      }

      case morse_exp_ui::kCmdStrokeRoundedRect: {
        const CRect r = mapRect(c.x, c.y, c.w, c.h);
        const CCoord sw = std::max<CCoord>(1.0, static_cast<CCoord>(c.p1 * scale));
        CRect bounds = r;
        bounds.extend(sw, sw);
        if (!rectsOverlap(bounds, updateRect)) { ++culled; break; }
        const CCoord rad = static_cast<CCoord>(c.p0 * scale);
        if (auto path = owned(ctx->createRoundRectGraphicsPath(r, rad))) {
          ctx->setFrameColor(unpackColor(c.color));
          ctx->setLineWidth(sw);
          ctx->drawGraphicsPath(path, CDrawContext::kPathStroked);
        } else {
          ctx->setFrameColor(unpackColor(c.color));
          ctx->setLineWidth(sw);
          ctx->drawRect(r, kDrawStroked);
        }
        ++drawn;
        break;
      }

      case morse_exp_ui::kCmdFillCircle: {
        const CCoord rx = static_cast<CCoord>(c.p0 * sx);
        const CCoord ry = static_cast<CCoord>(c.p0 * sy);
        const CCoord cx = mapX(c.x);
        const CCoord cy = mapY(c.y);
        const CRect r(cx - rx, cy - ry, cx + rx, cy + ry);
        if (!rectsOverlap(r, updateRect)) { ++culled; break; }
        ctx->setFillColor(unpackColor(c.color));
        ctx->drawEllipse(r, kDrawFilled);
        ++drawn;
        break;
      }

      case morse_exp_ui::kCmdStrokeCircle: {
        const CCoord rx = static_cast<CCoord>(c.p0 * sx);
        const CCoord ry = static_cast<CCoord>(c.p0 * sy);
        const CCoord cx = mapX(c.x);
        const CCoord cy = mapY(c.y);
        const CCoord sw = std::max<CCoord>(1.0, static_cast<CCoord>(c.p1 * scale));
        CRect r(cx - rx, cy - ry, cx + rx, cy + ry);
        CRect bounds = r;
        bounds.extend(sw, sw);
        if (!rectsOverlap(bounds, updateRect)) { ++culled; break; }
        ctx->setFrameColor(unpackColor(c.color));
        ctx->setLineWidth(sw);
        ctx->drawEllipse(r, kDrawStroked);
        ++drawn;
        break;
      }

      case morse_exp_ui::kCmdDrawArc: {
        const CCoord rx = static_cast<CCoord>(c.w * sx);
        const CCoord ry = static_cast<CCoord>(c.w * sy);
        const CCoord cx = mapX(c.x);
        const CCoord cy = mapY(c.y);
        const CCoord sw = std::max<CCoord>(1.0, static_cast<CCoord>(c.h * scale));
        CRect r(cx - rx, cy - ry, cx + rx, cy + ry);
        CRect bounds = r;
        bounds.extend(sw + 2.0, sw + 2.0);
        if (!rectsOverlap(bounds, updateRect)) { ++culled; break; }
        if (auto path = owned(ctx->createGraphicsPath())) {
          const double startDeg = c.p0 * kRadToDeg;
          const double endDeg = c.p1 * kRadToDeg;
          path->addArc(r, startDeg, endDeg, true);
          ctx->setFrameColor(unpackColor(c.color));
          ctx->setLineWidth(sw);
          ctx->drawGraphicsPath(path, CDrawContext::kPathStroked);
        }
        ++drawn;
        break;
      }

      case morse_exp_ui::kCmdDrawLine: {
        const CPoint p1(mapX(c.x), mapY(c.y));
        const CPoint p2(mapX(c.w), mapY(c.h));
        const CCoord sw = std::max<CCoord>(1.0, static_cast<CCoord>(c.p0 * scale));
        CRect bounds(std::min(p1.x, p2.x) - sw, std::min(p1.y, p2.y) - sw,
                     std::max(p1.x, p2.x) + sw, std::max(p1.y, p2.y) + sw);
        if (!rectsOverlap(bounds, updateRect)) { ++culled; break; }
        ctx->setFrameColor(unpackColor(c.color));
        ctx->setLineWidth(sw);
        ctx->drawLine(p1, p2);
        ++drawn;
        break;
      }

      case morse_exp_ui::kCmdDrawProgressBar: {
        const CRect r = mapRect(c.x, c.y, c.w, c.h);
        if (!rectsOverlap(r, updateRect)) { ++culled; break; }
        const CCoord rad = static_cast<CCoord>(c.p1 * scale);
        if (auto bgPath = owned(ctx->createRoundRectGraphicsPath(r, rad))) {
          ctx->setFillColor(unpackColor(c.color));
          ctx->drawGraphicsPath(bgPath, CDrawContext::kPathFilled);
        } else {
          ctx->setFillColor(unpackColor(c.color));
          ctx->drawRect(r, kDrawFilled);
        }
        const double frac = std::clamp(c.p0, 0.0, 1.0);
        if (frac > 0.002) {
          CRect fg(r.left, r.top, r.left + r.getWidth() * frac, r.bottom);
          if (auto fgPath = owned(ctx->createRoundRectGraphicsPath(fg, std::min(rad, fg.getWidth() * 0.5)))) {
            ctx->setFillColor(unpackColor(c.color2));
            ctx->drawGraphicsPath(fgPath, CDrawContext::kPathFilled);
          } else {
            ctx->setFillColor(unpackColor(c.color2));
            ctx->drawRect(fg, kDrawFilled);
          }
        }
        ++drawn;
        break;
      }

      case morse_exp_ui::kCmdDrawText: {
        if (c.textLength <= 0 || c.textOffset < 0 ||
            c.textOffset + c.textLength > snap.textArenaUsed) {
          break;
        }
        const double fontSizePx = std::max(7.0, c.w * scale);
        const bool bold = (c.p1 >= 0.5);
        const int32_t align = static_cast<int32_t>(std::lround(c.p0));
        const CCoord anchorX = mapX(c.x);
        const CCoord baselineY = mapY(c.y);
        const CCoord boxH = static_cast<CCoord>(fontSizePx * 1.45);
        const CCoord estW = static_cast<CCoord>(std::max(180.0 * sx, c.textLength * fontSizePx * 0.85 + 24.0));

        CRect textBox;
        CHoriTxtAlign hAlign = kLeftText;
        if (align == 1) {
          hAlign = kCenterText;
          textBox = CRect(anchorX - estW * 0.5, baselineY - boxH * 0.78, anchorX + estW * 0.5, baselineY + boxH * 0.28);
        } else if (align == 2) {
          hAlign = kRightText;
          textBox = CRect(anchorX - estW, baselineY - boxH * 0.78, anchorX, baselineY + boxH * 0.28);
        } else {
          hAlign = kLeftText;
          textBox = CRect(anchorX, baselineY - boxH * 0.78, anchorX + estW, baselineY + boxH * 0.28);
        }

        if (!rectsOverlap(textBox, updateRect)) { ++culled; break; }

        std::string txt(snap.textArena + c.textOffset, static_cast<size_t>(c.textLength));
        ctx->setFont(getCachedFont(fontSizePx, bold));
        ctx->setFontColor(unpackColor(c.color));
        ctx->drawString(UTF8String(txt), textBox, hAlign, true);
        ++drawn;
        break;
      }

      case morse_exp_ui::kCmdStrokePolyline: {
        const int32_t start = static_cast<int32_t>(std::lround(c.x));
        const int32_t count = static_cast<int32_t>(std::lround(c.y));
        if (count < 2 || start < 0 || start + count > snap.polyUsed) break;
        const CCoord sw = std::max<CCoord>(1.0, static_cast<CCoord>(c.w * scale));
        CCoord minX = mapX(snap.polyX[start]);
        CCoord maxX = minX;
        CCoord minY = mapY(snap.polyY[start]);
        CCoord maxY = minY;
        for (int32_t k = 1; k < count; ++k) {
          const CCoord px = mapX(snap.polyX[start + k]);
          const CCoord py = mapY(snap.polyY[start + k]);
          if (px < minX) minX = px;
          if (px > maxX) maxX = px;
          if (py < minY) minY = py;
          if (py > maxY) maxY = py;
        }
        CRect bounds(minX - sw - 2.0, minY - sw - 2.0, maxX + sw + 2.0, maxY + sw + 2.0);
        if (!rectsOverlap(bounds, updateRect)) { ++culled; break; }
        if (auto path = owned(ctx->createGraphicsPath())) {
          path->beginSubpath(CPoint(mapX(snap.polyX[start]), mapY(snap.polyY[start])));
          for (int32_t k = 1; k < count; ++k) {
            path->addLine(CPoint(mapX(snap.polyX[start + k]), mapY(snap.polyY[start + k])));
          }
          ctx->setFrameColor(unpackColor(c.color));
          ctx->setLineWidth(sw);
          ctx->drawGraphicsPath(path, CDrawContext::kPathStroked);
        }
        ++drawn;
        break;
      }

      case morse_exp_ui::kCmdFillPolygon: {
        const int32_t start = static_cast<int32_t>(std::lround(c.x));
        const int32_t count = static_cast<int32_t>(std::lround(c.y));
        if (count < 3 || start < 0 || start + count > snap.polyUsed) break;
        CCoord minX = mapX(snap.polyX[start]);
        CCoord maxX = minX;
        CCoord minY = mapY(snap.polyY[start]);
        CCoord maxY = minY;
        for (int32_t k = 1; k < count; ++k) {
          const CCoord px = mapX(snap.polyX[start + k]);
          const CCoord py = mapY(snap.polyY[start + k]);
          if (px < minX) minX = px;
          if (px > maxX) maxX = px;
          if (py < minY) minY = py;
          if (py > maxY) maxY = py;
        }
        CRect bounds(minX - 2.0, minY - 2.0, maxX + 2.0, maxY + 2.0);
        if (!rectsOverlap(bounds, updateRect)) { ++culled; break; }
        if (auto path = owned(ctx->createGraphicsPath())) {
          path->beginSubpath(CPoint(mapX(snap.polyX[start]), mapY(snap.polyY[start])));
          for (int32_t k = 1; k < count; ++k) {
            path->addLine(CPoint(mapX(snap.polyX[start + k]), mapY(snap.polyY[start + k])));
          }
          path->closeSubpath();
          ctx->setFillColor(unpackColor(c.color));
          ctx->drawGraphicsPath(path, CDrawContext::kPathFilled);
        }
        ++drawn;
        break;
      }

      default:
        break;
    }
  }

  lastDrawnCommands_ = drawn;
  lastCulledCommands_ = culled;
}

} // namespace morse_vst3
