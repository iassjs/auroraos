#include "led_studio_controller.h"

#include <algorithm>

using namespace Escher;

namespace Led_studio {

LedStudioController::LedView::LedView()
    : View(), m_color(KDColor::RGB24(0x7C5CFF)), m_brightness(80), m_selection(0), m_mode(1) {}

void LedStudioController::LedView::setSelection(int s) {
  m_selection = s;
  markRectAsDirty(bounds());
}

void LedStudioController::LedView::setColor(KDColor c) {
  m_color = c;
  markRectAsDirty(bounds());
}

void LedStudioController::LedView::setBrightness(int b) {
  if (b < 0) b = 0;
  if (b > 100) b = 100;
  m_brightness = b;
  markRectAsDirty(bounds());
}

void LedStudioController::LedView::setMode(int m) {
  if (m < 0) m = 0;
  if (m > 1) m = 1;
  m_mode = m;
  markRectAsDirty(bounds());
}

static void drawRow(KDContext* ctx, int y, const char* label, int value, bool selected) {
  KDColor bg = selected ? KDColor::RGB24(0x232833) : KDColor::RGB24(0x0F1115);
  KDColor fg = selected ? KDColor::RGB24(0x7C5CFF) : KDColor::RGB24(0xF3F5F7);
  ctx->fillRect(KDRect(10, y, 300, 22), bg);
  ctx->drawString(label, KDPoint(14, y + 3), KDGlyph::Style{.glyphColor = fg, .backgroundColor = bg, .font = KDFont::Size::Small});
  char buf[12];
  int n = value;
  if (n < 0) n = 0;
  int i = 0;
  if (n == 0) { buf[i++] = '0'; }
  else { char tmp[12]; int j = 0; while (n > 0) { tmp[j++] = '0' + (n % 10); n /= 10; } while (j > 0) buf[i++] = tmp[--j]; }
  buf[i] = 0;
  ctx->drawString(buf, KDPoint(220, y + 3), KDGlyph::Style{.glyphColor = fg, .backgroundColor = bg, .font = KDFont::Size::Small});
}

void LedStudioController::LedView::drawRect(KDContext* ctx, KDRect rect) const {
  ctx->fillRect(rect, KDColor::RGB24(0x0F1115));
  ctx->drawString("Aurora LED Studio", KDPoint(14, 10), KDGlyph::Style{.glyphColor = KDColor::RGB24(0x7C5CFF), .backgroundColor = KDColor::RGB24(0x0F1115), .font = KDFont::Size::Large});
  ctx->fillRect(KDRect(14, 40, 60, 30), m_color);
  ctx->strokeRect(KDRect(14, 40, 60, 30), KDColor::RGB24(0xF3F5F7));
  const char* modeName = m_mode == 0 ? "OFF" : "SOLID";
  ctx->drawString("Mode:", KDPoint(84, 46), KDGlyph::Style{.glyphColor = KDColor::RGB24(0xA7B0BD), .backgroundColor = KDColor::RGB24(0x0F1115), .font = KDFont::Size::Small});
  ctx->drawString(modeName, KDPoint(130, 46), KDGlyph::Style{.glyphColor = KDColor::RGB24(0xF3F5F7), .backgroundColor = KDColor::RGB24(0x0F1115), .font = KDFont::Size::Small});

  drawRow(ctx, 86, "Rouge (R)", m_color.red(), m_selection == 0);
  drawRow(ctx, 112, "Vert (G)", m_color.green(), m_selection == 1);
  drawRow(ctx, 138, "Bleu (B)", m_color.blue(), m_selection == 2);
  drawRow(ctx, 164, "Luminosite", m_brightness, m_selection == 3);
  drawRow(ctx, 190, "Mode 0/1", m_mode, m_selection == 4);
  ctx->drawString("Fleches:+/-  OK/EXE:appliquer  Back:quitter", KDPoint(10, 218), KDGlyph::Style{.glyphColor = KDColor::RGB24(0xA7B0BD), .backgroundColor = KDColor::RGB24(0x0F1115), .font = KDFont::Size::Small});
}

LedStudioController::LedStudioController(Responder* parentResponder)
    : ViewController(parentResponder), m_view() {}

View* LedStudioController::view() { return &m_view; }

void LedStudioController::viewWillAppear() {
  m_view.setColor(Ion::LED::getColor());
  applyLed();
}

void LedStudioController::applyLed() {
  KDColor c = m_view.color();
  if (m_view.mode() == 0) {
    Ion::LED::setColor(KDColor::RGB24(0x000000));
    return;
  }
  int b = m_view.brightness();
  uint8_t r = static_cast<uint8_t>((c.red() * b) / 100);
  uint8_t g = static_cast<uint8_t>((c.green() * b) / 100);
  uint8_t bl = static_cast<uint8_t>((c.blue() * b) / 100);
  Ion::LED::setColor(KDColor::RGB888(r, g, bl));
}

bool LedStudioController::handleEvent(Ion::Events::Event event) {
  int sel = m_view.selection();
  if (event == Ion::Events::Up) {
    m_view.setSelection(sel > 0 ? sel - 1 : 4);
    return true;
  }
  if (event == Ion::Events::Down) {
    m_view.setSelection(sel < 4 ? sel + 1 : 0);
    return true;
  }
  int delta = 0;
  int step = (sel <= 2) ? 16 : 5;
  if (event == Ion::Events::Right || event == Ion::Events::Plus) delta = step;
  if (event == Ion::Events::Left || event == Ion::Events::Minus) delta = -step;
  if (delta != 0) {
    KDColor c = m_view.color();
    int r = c.red(), g = c.green(), bl = c.blue();
    if (sel == 0) { r = std::max(0, std::min(255, r + delta)); m_view.setColor(KDColor::RGB888(r, g, bl)); }
    if (sel == 1) { g = std::max(0, std::min(255, g + delta)); m_view.setColor(KDColor::RGB888(r, g, bl)); }
    if (sel == 2) { bl = std::max(0, std::min(255, bl + delta)); m_view.setColor(KDColor::RGB888(r, g, bl)); }
    if (sel == 3) { m_view.setBrightness(m_view.brightness() + delta); }
    if (sel == 4) { m_view.setMode(m_view.mode() + (delta > 0 ? 1 : -1)); }
    applyLed();
    return true;
  }
  if (event == Ion::Events::OK || event == Ion::Events::EXE) {
    applyLed();
    return true;
  }
  return false;
}

}  // namespace Led_studio
