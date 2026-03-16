#pragma once

#include "wrapper/plugin_api.h"

#include <string_view>

struct UIAudioSettingsControllerConfig {
  std::string_view prefix;
  bool enableAfterBurner;
};

class UIAudioSettingsController {
 public:
  UIAudioSettingsController(UIAudioSettingsControllerConfig config);

  void load(IPropertyProvider* p_pValues);

  StatusCode render(HostListRef* p_pSettingsList);

  bool getAfterburner() const;
  int32_t getBitrate() const;

 private:
  std::string makeConfigEntryName(std::string_view configEntryName) const;

  const UIAudioSettingsControllerConfig config_;
  int32_t bitrate_;
  bool afterburner_;
};
