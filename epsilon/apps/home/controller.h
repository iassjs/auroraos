#pragma once

#include <escher/view_controller.h>
#include <escher/view.h>
#include <escher/selectable_table_view_data_source.h>
#include <ion/events.h>
#include <apps/i18n.h>

namespace Home {

class Controller : public Escher::ViewController {
 public:
  Controller(Escher::Responder* parentResponder,
             Escher::SelectableTableViewDataSource* selectionDataSource);

  Escher::View* view() override { return &m_view; }
  bool handleEvent(Ion::Events::Event event) override;
  void viewWillAppear() override;

 protected:
  void handleResponderChainEvent(ResponderChainEvent event) override;

 private:
  class DashboardView : public Escher::View {
   public:
    DashboardView();
    void drawRect(KDContext* ctx, KDRect rect) const override;
    void setSelection(int sel);
    int selection() const { return m_selection; }
    void setScroll(int s);
    int scroll() const { return m_scroll; }
   private:
    int m_selection;
    int m_scroll;
  };

  int numberOfIcons() const;
  void switchToSelectedApp();
  bool appIsForbidden(I18n::Message appName) const;
  I18n::Message forbiddenAppMessage() const;
  void ensureVisible();

  DashboardView m_view;
  int m_selection;
  int m_scroll;
  Escher::SelectableTableViewDataSource* m_selectionDataSource;
};

}  // namespace Home
