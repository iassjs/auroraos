#pragma once

#include <escher/view_controller.h>
#include <escher/view.h>
#include <ion/led.h>
#include <kandinsky/color.h>

namespace Led_studio {

class LedStudioController : public Escher::ViewController {
 public:
  LedStudioController(Escher::Responder* parentResponder);
  Escher::View* view() override;
  bool handleEvent(Ion::Events::Event event) override;
  void viewWillAppear() override;

 private:
  class LedView : public Escher::View {
   public:
    LedView();
    void drawRect(KDContext* ctx, KDRect rect) const override;
    void setSelection(int s);
    int selection() const { return m_selection; }
    void setColor(KDColor c);
    KDColor color() const { return m_color; }
    void setBrightness(int b);
    int brightness() const { return m_brightness; }
    void setMode(int m);
    int mode() const { return m_mode; }

   private:
    KDColor m_color;
    int m_brightness;
    int m_selection;  // 0:R 1:G 2:B 3:brightness 4:mode
    int m_mode;       // 0:off 1:solid
  };

  void applyLed();
  LedView m_view;
};

}  // namespace Led_studio
