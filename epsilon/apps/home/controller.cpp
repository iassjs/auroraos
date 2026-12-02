#include "controller.h"

#include <apps/apps_container.h>
#include <apps/exam_mode_manager.h>
#include <apps/home/apps_layout.h>
#include <ion/led.h>
#include <ion/battery.h>
#include <escher/theme/color_picker.h>

#include <algorithm>
#include <assert.h>

#include "app.h"

using namespace Escher;

namespace Home {

static constexpr int kHeaderHeight = 26;
static constexpr int kCardHeight = 44;
static constexpr int kRowHeight = 26;
static constexpr int kVisibleRows = 5;
static constexpr int kLeftMargin = 8;

Controller::DashboardView::DashboardView() : View(), m_selection(0), m_scroll(0) {}

void Controller::DashboardView::setSelection(int sel) { m_selection = sel; markRectAsDirty(bounds()); }
void Controller::DashboardView::setScroll(int s) { m_scroll = s; markRectAsDirty(bounds()); }

void Controller::DashboardView::drawRect(KDContext* ctx, KDRect rect) const {
  KDColor bg = KDColor::RGB24(0x0F1115);
  KDColor surface = KDColor::RGB24(0x181C22);
  KDColor surface2 = KDColor::RGB24(0x232833);
  KDColor accent = KDColor::RGB24(0x7C5CFF);
  KDColor text = KDColor::RGB24(0xF3F5F7);
  KDColor muted = KDColor::RGB24(0xA7B0BD);
  ctx->fillRect(rect, bg);

  // Header
  ctx->fillRect(KDRect(0, 0, 320, kHeaderHeight), KDColor::RGB24(0x141821));
  ctx->drawString("AURORA", KDPoint(kLeftMargin, 4), KDGlyph::Style{.glyphColor = accent, .backgroundColor = KDColor::RGB24(0x141821), .font = KDFont::Size::Large});
  ctx->drawString("OS", KDPoint(kLeftMargin + 72, 7), KDGlyph::Style{.glyphColor = muted, .backgroundColor = KDColor::RGB24(0x141821), .font = KDFont::Size::Small});
  // LED indicator
  KDColor led = Ion::LED::getColor();
  ctx->fillRect(KDRect(286, 7, 10, 10), led);
  ctx->strokeRect(KDRect(286, 7, 10, 10), muted);
  // Battery
  const char* batt = Ion::Battery::isCharging() ? "CHG" : "BAT";
  ctx->drawString(batt, KDPoint(250, 6), KDGlyph::Style{.glyphColor = muted, .backgroundColor = KDColor::RGB24(0x141821), .font = KDFont::Size::Small});

  // Info card
  int cardY = kHeaderHeight + 4;
  ctx->fillRect(KDRect(kLeftMargin, cardY, 304, kCardHeight), surface);
  ctx->drawString("Dashboard", KDPoint(kLeftMargin + 8, cardY + 4), KDGlyph::Style{.glyphColor = text, .backgroundColor = surface, .font = KDFont::Size::Small});
  ctx->drawString("Nouveau shell Aurora - selectionne une app", KDPoint(kLeftMargin + 8, cardY + 22), KDGlyph::Style{.glyphColor = muted, .backgroundColor = surface, .font = KDFont::Size::Small});
  ctx->fillRect(KDRect(kLeftMargin, cardY, 3, kCardHeight), accent);

  // App list
  AppsContainer* container = AppsContainer::sharedAppsContainer();
  int total = container->numberOfApps() - 1;
  int y0 = cardY + kCardHeight + 6;
  for (int i = 0; i < kVisibleRows; i++) {
    int idx = m_scroll + i;
    if (idx >= total) break;
    int y = y0 + i * kRowHeight;
    bool selected = (idx == m_selection);
    KDColor rowBg = selected ? surface2 : (i % 2 == 0 ? surface : bg);
    ctx->fillRect(KDRect(kLeftMargin, y, 304, kRowHeight - 2), rowBg);
    if (selected) ctx->fillRect(KDRect(kLeftMargin, y, 4, kRowHeight - 2), accent);

    int appIdx = idx + 1;
    I18n::Message msg = I18n::Message::Default;
    if (appIdx < container->numberOfBuiltinApps()) {
      const ::App::Descriptor* desc = container->appSnapshotAtIndex(PermutedAppSnapshotIndex(appIdx))->descriptor();
      msg = desc->upperName();
    }
    if (msg != I18n::Message::Default) {
      ctx->drawString(I18n::translate(msg), KDPoint(kLeftMargin + 14, y + 5), KDGlyph::Style{.glyphColor = selected ? accent : text, .backgroundColor = rowBg, .font = KDFont::Size::Small});
    } else {
      ctx->drawString("EXTERNAL", KDPoint(kLeftMargin + 14, y + 5), KDGlyph::Style{.glyphColor = selected ? accent : text, .backgroundColor = rowBg, .font = KDFont::Size::Small});
    }
    char num[2] = {0, 0};
    if (idx < 9) num[0] = static_cast<char>('1' + idx);
    else if (idx == 9) num[0] = '0';
    if (num[0]) ctx->drawString(num, KDPoint(296, y + 5), KDGlyph::Style{.glyphColor = muted, .backgroundColor = rowBg, .font = KDFont::Size::Small});
  }

  int fy = y0 + kVisibleRows * kRowHeight + 2;
  if (fy < 240) {
    ctx->fillRect(KDRect(0, fy, 320, 240 - fy), KDColor::RGB24(0x141821));
    ctx->drawString("OK:ouvrir  Fleches:naviguer  0-9:raccourci", KDPoint(8, fy + 3), KDGlyph::Style{.glyphColor = muted, .backgroundColor = KDColor::RGB24(0x141821), .font = KDFont::Size::Small});
  }
}

Controller::Controller(Responder* parentResponder,
                       SelectableTableViewDataSource* selectionDataSource)
    : ViewController(parentResponder), m_view(), m_selection(0), m_scroll(0),
      m_selectionDataSource(selectionDataSource) {}

int Controller::numberOfIcons() const {
  AppsContainer* container = AppsContainer::sharedAppsContainer();
  assert(container->numberOfApps() > 0);
  return container->numberOfApps() - 1;
}

void Controller::ensureVisible() {
  if (m_selection < m_scroll) m_scroll = m_selection;
  if (m_selection >= m_scroll + kVisibleRows) m_scroll = m_selection - kVisibleRows + 1;
  if (m_scroll < 0) m_scroll = 0;
  m_view.setSelection(m_selection);
  m_view.setScroll(m_scroll);
}

bool Controller::handleEvent(Ion::Events::Event event) {
  int total = numberOfIcons();
  if (event == Ion::Events::Down) {
    if (m_selection < total - 1) { m_selection++; ensureVisible(); }
    return true;
  }
  if (event == Ion::Events::Up) {
    if (m_selection > 0) { m_selection--; ensureVisible(); }
    return true;
  }
  if (event == Ion::Events::Right) {
    if (m_selection < total - 1) { m_selection = std::min(total - 1, m_selection + kVisibleRows); ensureVisible(); }
    return true;
  }
  if (event == Ion::Events::Left) {
    if (m_selection > 0) { m_selection = std::max(0, m_selection - kVisibleRows); ensureVisible(); }
    return true;
  }
  if (event == Ion::Events::OK || event == Ion::Events::EXE) {
    switchToSelectedApp();
    return true;
  }
  if (event == Ion::Events::Home || event == Ion::Events::Back) {
    m_selection = 0; m_scroll = 0; ensureVisible();
    return true;
  }
  const char* t = event.text();
  if (t != nullptr && t[0] != 0 && t[1] == 0 && t[0] >= '0' && t[0] <= '9') {
    int iconIndex = (t[0] == '0') ? (total - 1 - AppsContainer::sharedAppsContainer()->numberOfExternalApps()) : (t[0] - '1');
    if (iconIndex >= 0 && iconIndex < total) {
      if (iconIndex == m_selection) switchToSelectedApp();
      else { m_selection = iconIndex; ensureVisible(); }
      return true;
    }
  }
  return false;
}

void Controller::handleResponderChainEvent(ResponderChainEvent event) {
  if (event.type == ResponderChainEventType::HasBecomeFirst) {
    App::app()->setFirstResponder(this);
  } else {
    ViewController::handleResponderChainEvent(event);
  }
}

void Controller::viewWillAppear() { ViewController::viewWillAppear(); ensureVisible(); }

void Controller::switchToSelectedApp() {
  AppsContainer* container = AppsContainer::sharedAppsContainer();
  int appIdx = m_selection + 1;
  if (appIdx < container->numberOfBuiltinApps()) {
    ::App::Snapshot* selectedSnapshot = container->appSnapshotAtIndex(PermutedAppSnapshotIndex(appIdx));
    if (appIsForbidden(selectedSnapshot->descriptor()->name())) {
      App::app()->displayWarning(forbiddenAppMessage());
    } else {
      container->switchToBuiltinApp(selectedSnapshot);
    }
  } else {
    assert(ExamModeManager::ExamMode().ruleset() == Poincare::ExamMode::Ruleset::Off);
    m_view.setSelection(m_selection);
    m_view.setScroll(m_scroll);
    Ion::ExternalApps::App a = container->externalAppAtIndex(appIdx - container->numberOfBuiltinApps());
    container->switchToExternalApp(a);
  }
}

bool Controller::appIsForbidden(I18n::Message appName) const {
  Poincare::ExamMode examMode = ExamModeManager::ExamMode();
  return (appName == I18n::Message::CodeApp && examMode.forbidCodeApp()) ||
         (appName == I18n::Message::ElementsApp && examMode.forbidElementsApp()) ||
         (appName == I18n::Message::SolverApp && examMode.forbidSolverApp());
}

I18n::Message Controller::forbiddenAppMessage() const {
  Poincare::ExamMode mode = ExamModeManager::ExamMode();
  if (mode.ruleset() == Poincare::ExamMode::Ruleset::PressToTest) return I18n::Message::ForbiddenAppInPressToTestMode;
  assert(mode.isActive());
  return I18n::Message::ForbiddenAppInExamMode;
}

}  // namespace Home
