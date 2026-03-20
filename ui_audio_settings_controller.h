#pragma once

#include "wrapper/plugin_api.h"

#include <string_view>

struct UIAudioSettingsControllerConfig {
  std::string_view prefix;
  bool enableAfterBurner;
  bool enableDithering;
};

class UIAudioSettingsController {
 public:
  UIAudioSettingsController(UIAudioSettingsControllerConfig config);

  void load(IPropertyProvider* p_pValues);

  StatusCode render(HostListRef* p_pSettingsList);

  bool getAfterburner() const;
  int32_t getBitrate() const;
  bool getDithering() const;

 private:
  std::string makeConfigEntryName(std::string_view configEntryName) const;

  const UIAudioSettingsControllerConfig config_;
  int32_t bitrate_;
  bool afterburner_;
  bool dithering_;
};
