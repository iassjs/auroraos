#include "app.h"

#include <apps/i18n.h>
#include <escher/container.h>
#include <apps/icons/led_studio_icon.h>

using namespace Escher;

namespace Led_studio {

I18n::Message App::Descriptor::name() const { return I18n::Message::LedStudioApp; }

I18n::Message App::Descriptor::upperName() const {
  return I18n::Message::LedStudioAppCapital;
}

ThemedImage App::Descriptor::icon() const { return *ImageStore::LedStudioIcon; }

App* App::Snapshot::unpack(Container* container) {
  return new (container->currentAppBuffer()) App(this);
}

constexpr static App::Descriptor sDescriptor;

const App::Descriptor* App::Snapshot::descriptor() const { return &sDescriptor; }

void App::Snapshot::reset() {}

App::App(Snapshot* snapshot)
    : Escher::App(snapshot, &m_controller), m_controller(&m_modalViewController) {}

}  // namespace Led_studio
