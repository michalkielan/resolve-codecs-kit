#pragma once

#include "encoder_info.h"
#include "wrapper/host_api.h"

enum class QualityMode : int32_t {
  CQP = 1 << 0,
  CRF = 1 << 1,
  VBR = 1 << 2,
};

constexpr inline int32_t asInt(const QualityMode mode) {
  return static_cast<int32_t>(mode);
}

class UIVideoSettingsController {
 public:
  explicit UIVideoSettingsController(const EncoderInfo& encoderInfo);
  UIVideoSettingsController(const HostCodecConfigCommon& commonProps,
                            const EncoderInfo& encoderInfo);
  void load(IPropertyProvider* values);
  StatusCode render(HostListRef* settingsList) const;

 private:
  void initDefaults();
  void setFirstSupportedQualityMode();
  StatusCode renderQuality(HostListRef* settingsList) const;
  std::string makeConfigEntryName(std::string_view configEntryName) const;

 public:
  QualityMode getQualityMode() const noexcept;
  int32_t getQP() const noexcept;
  int32_t getBitRate() const noexcept;
  int32_t getPreset() const noexcept;

 private:
  HostCodecConfigCommon commonProps_;
  EncoderInfo encoderInfo_;

  QualityMode qualityMode_{};
  int32_t qp_{};
  int32_t bitRate_{};
  int32_t preset_{};

  std::string qualityModeId_;
  std::string qpId_;
  std::string bitrateId_;
  std::string presetId_;
};
