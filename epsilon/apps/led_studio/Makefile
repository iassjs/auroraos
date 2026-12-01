SOURCES_apps += $(addprefix $(PATH_apps)/led_studio/, \
  app.cpp \
  led_studio_controller.cpp \
)

$(call depends_on_transparent_themed_image,apps,$(PATH_apps)/led_studio/app.cpp,$(PATH_apps)/icons/light/led_studio_light_icon.png,$(PATH_apps)/icons/dark/led_studio_dark_icon.png,:-test)

$(call i18n_without_universal,led_studio/i18n/base)
