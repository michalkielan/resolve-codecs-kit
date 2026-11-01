#pragma once

#include "encoder/encoder_info.h"
#include "ui/encoder_parameter.h"
#include "wrapper/host_api.h"

namespace rck {

/// UI-configurable video encoder settings.
struct UIVideoEncoderParameters {
  /// Selected rate-control mode.
  UIEncoderParameter<QualityMode> qualityMode;
  /// Quantization parameter.
  UIEncoderParameter<int32_t> qp;
  /// Target bitrate in kilobits per second.
  UIEncoderParameter<int32_t> bitRate;
  /// Selected encoder preset index.
  UIEncoderParameter<int32_t> preset;
  /// Whether spatial adaptive quantization is enabled.
  UIEncoderParameter<bool> spatialAq;
  /// Whether temporal adaptive quantization is enabled.
  UIEncoderParameter<bool> temporalAq;
  /// Selected multipass mode index.
  UIEncoderParameter<int32_t> multipass;
  /// Selected adaptive quantization mode index.
  UIEncoderParameter<int32_t> aqMode;
  /// Selected tune mode index.
  UIEncoderParameter<int32_t> tuneMode;
  /// Lookahead depth in frames.
  UIEncoderParameter<int32_t> lookahead;
  /// Whether keyframe interval is automatic or explicitly configured.
  UIEncoderParameter<int32_t> keyframeMode;
  /// Keyframe interval in frames.
  UIEncoderParameter<int32_t> keyframeInterval;
};

class UIVideoSettingsController {
 public:
  explicit UIVideoSettingsController(const EncoderInfo& encoderInfo);
  UIVideoSettingsController(const HostCodecConfigCommon& commonProps,
                            const EncoderInfo& encoderInfo);
  void load(IPropertyProvider* values);
  StatusCode render(HostListRef* settingsList) const;
  const UIVideoEncoderParameters& videoEncoderParameters() const noexcept;

 private:
  void initDefaults();
  void setFirstSupportedQualityMode();
  StatusCode renderSettings(HostListRef* settingsList) const;
  std::string makeConfigEntryName(std::string_view configEntryName) const;

 private:
  HostCodecConfigCommon commonProps_;
  EncoderInfo encoderInfo_;
  UIVideoEncoderParameters videoEncoderParameters_;
};

} // namespace rck
