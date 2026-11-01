#pragma once

#include "encoder/encoder_info.h"
#include "host_api.h"
#include "ui/encoder_parameter.h"

#include <string_view>

namespace rck {

/// UI-configurable audio encoder settings.
struct UIAudioEncoderParameters {
  /// Target bitrate in kilobits per second.
  UIEncoderParameter<int32_t> bitrateKbps;
  /// Whether AAC afterburner is enabled.
  UIEncoderParameter<bool> afterburner;
  /// Whether dithering is enabled.
  UIEncoderParameter<bool> dithering;
};

class UIAudioSettingsController {
 public:
  UIAudioSettingsController(const EncoderInfo& encoderInfo);

  void load(IPropertyProvider* properties);
  StatusCode render(HostListRef* settingsList);
  const UIAudioEncoderParameters& audioEncoderParameters() const noexcept;

 private:
  std::string makeConfigEntryName(std::string_view configEntryName) const;

  const EncoderInfo& encoderInfo_;
  UIAudioEncoderParameters audioEncoderParameters_;
};

} // namespace rck
