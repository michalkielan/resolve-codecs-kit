#pragma once

#include "encoder/encoder_info.h"
#include "host_api.h"

#include <string_view>

namespace rck {

class UIAudioSettingsController {
 public:
  UIAudioSettingsController(const EncoderInfo& encoderInfo);

  void load(IPropertyProvider* settingsList);
  StatusCode render(HostListRef* settingsList);

  bool getAfterburner() const noexcept;
  int32_t getBitrateKbps() const noexcept;
  bool getDithering() const noexcept;

 private:
  std::string makeConfigEntryName(std::string_view configEntryName) const;

  const EncoderInfo& encoderInfo_;
  int32_t bitrateKbps_;
  bool afterburner_;
  bool dithering_;
};

} // namespace rck
