#pragma once

#include <escher/app.h>
#include "led_studio_controller.h"

namespace Led_studio {

class App : public Escher::App {
 public:
  class Descriptor : public Escher::App::Descriptor {
   public:
    I18n::Message name() const override;
    I18n::Message upperName() const override;
    Escher::ThemedImage icon() const override;
  };
  class Snapshot : public Escher::App::Snapshot {
   public:
    App* unpack(Escher::Container* container) override;
    const Descriptor* descriptor() const override;
    void reset() override;
  };

 private:
  App(Snapshot* snapshot);
  LedStudioController m_controller;
};

}  // namespace Led_studio
