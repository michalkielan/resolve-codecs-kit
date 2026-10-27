#pragma once

#include "encoder/encoder_info.h"
#include "wrapper/host_api.h"

namespace rck {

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
  StatusCode renderSettings(HostListRef* settingsList) const;
  std::string makeConfigEntryName(std::string_view configEntryName) const;

 public:
  QualityMode getQualityMode() const noexcept;
  int32_t getQP() const noexcept;
  int32_t getBitRate() const noexcept;
  int32_t getPreset() const noexcept;
  bool getSpatialAq() const noexcept;
  bool getTemporalAq() const noexcept;
  int32_t getMultipass() const noexcept;
  int32_t getAqMode() const noexcept;
  int32_t getTune() const noexcept;
  int32_t getTuneMode() const noexcept;
  int32_t getLookahead() const noexcept;
  int32_t getKeyframeInterval() const noexcept;

 private:
  HostCodecConfigCommon commonProps_;
  EncoderInfo encoderInfo_;

  QualityMode qualityMode_{};
  int32_t qp_{};
  int32_t bitRate_{};
  int32_t preset_{};
  bool spatialAq_{};
  bool temporalAq_{};
  int32_t multipass_{};
  int32_t aqMode_{};
  int32_t tuneMode_{};
  int32_t lookahead_{};
  int32_t keyframeMode_{};
  int32_t keyframeInterval_{};

  std::string qualityModeId_;
  std::string qpId_;
  std::string bitrateId_;
  std::string presetId_;
  std::string spatialAqId_;
  std::string temporalAqId_;
  std::string multipassId_;
  std::string aqModeId_;
  std::string tuneModeId_;
  std::string lookaheadId_;
  std::string keyframeModeId_;
  std::string keyframeIntervalId_;
};

} // namespace rck
