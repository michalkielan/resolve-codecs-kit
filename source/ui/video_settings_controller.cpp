#include "video_settings_controller.h"

#include "IOPluginDefs.h"
#include "common/constants.h"
#include "logger/logger.h"

#include <algorithm>

namespace {
constexpr const int kBitrateSliderMinValue{100};
constexpr const int kBitrateSliderMaxValue{100000};
constexpr const int kBitrateSliderStep{1};
constexpr const int32_t kDefaultBitrateKbps{6000};
} // namespace

namespace rck {

UIVideoSettingsController::UIVideoSettingsController(const EncoderInfo& encoderInfo) :
  encoderInfo_{encoderInfo} {
  initDefaults();
}

UIVideoSettingsController::UIVideoSettingsController(const HostCodecConfigCommon& commonProps,
                                                     const EncoderInfo& encoderInfo) :
  commonProps_{commonProps}, encoderInfo_{encoderInfo} {
  initDefaults();
}

void UIVideoSettingsController::load(IPropertyProvider* values) {
  uint8_t reset = 0;
  values->GetUINT8(makeConfigEntryName("reset").c_str(), reset);
  if (reset != 0) {
    *this = UIVideoSettingsController(encoderInfo_);
    return;
  }

  int32_t qualityMode = 0;
  values->GetINT32(videoEncoderParameters_.qualityMode.id.c_str(), qualityMode);
  videoEncoderParameters_.qualityMode.value = static_cast<QualityMode>(qualityMode);
  setFirstSupportedQualityMode();

  values->GetINT32(videoEncoderParameters_.qp.id.c_str(), videoEncoderParameters_.qp.value);
  values->GetINT32(videoEncoderParameters_.bitRate.id.c_str(),
                   videoEncoderParameters_.bitRate.value);
  values->GetINT32(videoEncoderParameters_.preset.id.c_str(), videoEncoderParameters_.preset.value);
  if (encoderInfo_.videoInfo().supportsSpatialAq) {
    uint8_t spatialAq = 0;
    values->GetUINT8(videoEncoderParameters_.spatialAq.id.c_str(), spatialAq);
    videoEncoderParameters_.spatialAq.value = spatialAq != 0;
  }
  if (encoderInfo_.videoInfo().supportsTemporalAq) {
    uint8_t temporalAq = 0;
    values->GetUINT8(videoEncoderParameters_.temporalAq.id.c_str(), temporalAq);
    videoEncoderParameters_.temporalAq.value = temporalAq != 0;
  }
  if (!encoderInfo_.videoInfo().multipassModes.empty()) {
    values->GetINT32(videoEncoderParameters_.multipass.id.c_str(),
                     videoEncoderParameters_.multipass.value);
  }
  if (!encoderInfo_.videoInfo().aqModes.empty()) {
    values->GetINT32(videoEncoderParameters_.aqMode.id.c_str(),
                     videoEncoderParameters_.aqMode.value);
  }
  if (!encoderInfo_.videoInfo().tuneModes.empty()) {
    values->GetINT32(videoEncoderParameters_.tuneMode.id.c_str(),
                     videoEncoderParameters_.tuneMode.value);
  }
  if (encoderInfo_.videoInfo().lookaheadRange.max > 0) {
    values->GetINT32(videoEncoderParameters_.lookahead.id.c_str(),
                     videoEncoderParameters_.lookahead.value);
  }
  if (encoderInfo_.videoInfo().keyframeIntervalRange.max > 0) {
    values->GetINT32(videoEncoderParameters_.keyframeMode.id.c_str(),
                     videoEncoderParameters_.keyframeMode.value);
    videoEncoderParameters_.keyframeMode.value =
        std::clamp(videoEncoderParameters_.keyframeMode.value, 0, 1);
    values->GetINT32(videoEncoderParameters_.keyframeInterval.id.c_str(),
                     videoEncoderParameters_.keyframeInterval.value);
  }
}

StatusCode UIVideoSettingsController::render(HostListRef* settingsList) const {
  StatusCode err = renderSettings(settingsList);
  if (err != errNone) {
    return err;
  }

  {
    HostUIConfigEntryRef item{makeConfigEntryName("reset")};
    item.MakeButton("Reset");
    item.SetTriggersUpdate(true);
    if (!item.IsSuccess() || !settingsList->Append(&item)) {
      LogWithContext(logLevelError, "Failed to populate the button entry");
      return errFail;
    }
  }

  return errNone;
}

void UIVideoSettingsController::initDefaults() {
  videoEncoderParameters_.qualityMode.value = QualityMode::CRF;
  setFirstSupportedQualityMode();

  videoEncoderParameters_.qp.value =
      encoderInfo_.videoInfo().qp.defaultValue.value_or(encoderInfo_.videoInfo().qp.min);
  videoEncoderParameters_.bitRate.value = kDefaultBitrateKbps;
  videoEncoderParameters_.preset.value = encoderInfo_.videoInfo().defaultPreset;

  videoEncoderParameters_.qualityMode.id = makeConfigEntryName("q_mode");
  videoEncoderParameters_.qp.id = makeConfigEntryName("qp");
  videoEncoderParameters_.bitRate.id = makeConfigEntryName("bitrate");
  videoEncoderParameters_.preset.id = makeConfigEntryName("preset");
  videoEncoderParameters_.spatialAq.id = makeConfigEntryName("spatial_aq");
  videoEncoderParameters_.temporalAq.id = makeConfigEntryName("temporal_aq");
  videoEncoderParameters_.multipass.id = makeConfigEntryName("multipass");
  videoEncoderParameters_.multipass.value = encoderInfo_.videoInfo().defaultMultipass;
  videoEncoderParameters_.aqMode.id = makeConfigEntryName("aq_mode");
  videoEncoderParameters_.aqMode.value = encoderInfo_.videoInfo().defaultAqMode;
  videoEncoderParameters_.tuneMode.id = makeConfigEntryName("tune");
  videoEncoderParameters_.tuneMode.value = encoderInfo_.videoInfo().defaultTuneMode;
  videoEncoderParameters_.lookahead.id = makeConfigEntryName("lookahead");
  videoEncoderParameters_.lookahead.value =
      encoderInfo_.videoInfo().lookaheadRange.defaultValue.value_or(
          encoderInfo_.videoInfo().lookaheadRange.min);
  videoEncoderParameters_.keyframeMode.id = makeConfigEntryName("keyframe_mode");
  videoEncoderParameters_.keyframeInterval.id = makeConfigEntryName("keyframe_interval");
  videoEncoderParameters_.keyframeMode.value = 0;
  videoEncoderParameters_.keyframeInterval.value =
      encoderInfo_.videoInfo().keyframeIntervalRange.defaultValue.value_or(
          encoderInfo_.videoInfo().keyframeIntervalRange.min);
}

void UIVideoSettingsController::setFirstSupportedQualityMode() {
  if ((static_cast<int32_t>(videoEncoderParameters_.qualityMode.value) &
       encoderInfo_.videoInfo().qualityModes) == 0) {
    if ((encoderInfo_.videoInfo().qualityModes & asInt(QualityMode::CRF)) != 0) {
      videoEncoderParameters_.qualityMode.value = QualityMode::CRF;
    } else if ((encoderInfo_.videoInfo().qualityModes & asInt(QualityMode::CQP)) != 0) {
      videoEncoderParameters_.qualityMode.value = QualityMode::CQP;
    } else if ((encoderInfo_.videoInfo().qualityModes & asInt(QualityMode::VBR)) != 0) {
      videoEncoderParameters_.qualityMode.value = QualityMode::VBR;
    }
  }
}

StatusCode UIVideoSettingsController::renderSettings(HostListRef* settingsList) const {
  {
    HostUIConfigEntryRef item{videoEncoderParameters_.preset.id};

    std::vector<std::string> textsVec;
    std::vector<int> valuesVec;
    const auto& videoInfo = encoderInfo_.videoInfo();

    for (int i = 0; i < videoInfo.presets.size(); i++) {
      valuesVec.push_back(i);
      const auto& label = videoInfo.presetLabels.empty() ? videoInfo.presets[i]
                                                         : videoInfo.presetLabels[i];
      textsVec.emplace_back(label);
    }

    item.MakeComboBox("Encoder Preset", textsVec, valuesVec, videoEncoderParameters_.preset.value);
    if (!item.IsSuccess() || !settingsList->Append(&item)) {
      LogWithContext(logLevelError, "Failed to populate encoder preset UI entry");
      return errFail;
    }
  }

  {
    HostUIConfigEntryRef item{videoEncoderParameters_.qualityMode.id};

    std::vector<std::string> textsVec;
    std::vector<int32_t> valuesVec;

    if ((encoderInfo_.videoInfo().qualityModes & asInt(QualityMode::CRF)) != 0) {
      textsVec.emplace_back("Constant Rate Factor");
      valuesVec.push_back(asInt(QualityMode::CRF));
    }

    if ((encoderInfo_.videoInfo().qualityModes & asInt(QualityMode::CQP)) != 0) {
      textsVec.emplace_back("Constant Quality");
      valuesVec.push_back(asInt(QualityMode::CQP));
    }

    if ((encoderInfo_.videoInfo().qualityModes & asInt(QualityMode::VBR)) != 0) {
      textsVec.emplace_back("Variable Rate");
      valuesVec.push_back(asInt(QualityMode::VBR));
    }

    int32_t qualityMode = asInt(videoEncoderParameters_.qualityMode.value);
    item.MakeRadioBox("Quality Control", textsVec, valuesVec, qualityMode);
    item.SetTriggersUpdate(true);

    if (!item.IsSuccess() || !settingsList->Append(&item)) {
      LogWithContext(logLevelError, "Failed to populate quality UI entry");
      return errFail;
    }
  }

  {
    HostUIConfigEntryRef item{videoEncoderParameters_.qp.id};
    std::string label{};
    if (encoderInfo_.videoInfo().hwAcceleration == HardwareAcceleration::Nvenc &&
        videoEncoderParameters_.qp.value == 0) {
      label = "(automatic)";
    } else if (videoEncoderParameters_.qp.value < encoderInfo_.videoInfo().qp.max / 3) {
      label = "(high)";
    } else if (videoEncoderParameters_.qp.value < encoderInfo_.videoInfo().qp.max * 2 / 3) {
      label = "(medium)";
    } else {
      label = "(low)";
    }
    const auto& qpRange = encoderInfo_.videoInfo().qp;
    item.MakeSlider("QP", label, videoEncoderParameters_.qp.value, qpRange.min, qpRange.max,
                    qpRange.defaultValue.value_or(qpRange.min));
    item.SetTriggersUpdate(true);
    item.SetHidden(videoEncoderParameters_.qualityMode.value == QualityMode::VBR);
    if (!item.IsSuccess() || !settingsList->Append(&item)) {
      LogWithContext(logLevelError, "Failed to populate QP slider");
      return errFail;
    }
  }

  {
    HostUIConfigEntryRef item{videoEncoderParameters_.bitRate.id};
    item.MakeSlider("Bit Rate", "kb/s", videoEncoderParameters_.bitRate.value,
                    kBitrateSliderMinValue, kBitrateSliderMaxValue, kBitrateSliderStep);
    item.SetHidden(videoEncoderParameters_.qualityMode.value != QualityMode::VBR);

    if (!item.IsSuccess() || !settingsList->Append(&item)) {
      LogWithContext(logLevelError, "Failed to populate bitrate slider UI entry");
      return errFail;
    }
  }

  if (encoderInfo_.videoInfo().supportsSpatialAq) {
    HostUIConfigEntryRef item{videoEncoderParameters_.spatialAq.id};
    item.MakeCheckBox("", "Spatial AQ", videoEncoderParameters_.spatialAq.value);
    item.SetTriggersUpdate(true);
    if (!item.IsSuccess() || !settingsList->Append(&item)) {
      LogWithContext(logLevelError, "Failed to populate spatial AQ checkbox UI entry");
      return errFail;
    }
  }

  if (encoderInfo_.videoInfo().supportsTemporalAq) {
    HostUIConfigEntryRef item{videoEncoderParameters_.temporalAq.id};
    item.MakeCheckBox("", "Temporal AQ", videoEncoderParameters_.temporalAq.value);
    item.SetTriggersUpdate(true);
    if (!item.IsSuccess() || !settingsList->Append(&item)) {
      LogWithContext(logLevelError, "Failed to populate temporal AQ checkbox UI entry");
      return errFail;
    }
  }

  const auto& videoInfo = encoderInfo_.videoInfo();
  if (!videoInfo.multipassModes.empty()) {
    HostUIConfigEntryRef item{videoEncoderParameters_.multipass.id};
    std::vector<std::string> textsVec;
    std::vector<int32_t> valuesVec;
    for (int32_t i = 0; i < videoInfo.multipassModes.size(); ++i) {
      valuesVec.push_back(i);
      const auto& label = videoInfo.multipassLabels.empty() ? videoInfo.multipassModes[i]
                                                            : videoInfo.multipassLabels[i];
      textsVec.emplace_back(label);
    }
    item.MakeComboBox("Multipass", textsVec, valuesVec, videoEncoderParameters_.multipass.value);
    item.SetTriggersUpdate(true);
    if (!item.IsSuccess() || !settingsList->Append(&item)) {
      LogWithContext(logLevelError, "Failed to populate multipass UI entry");
      return errFail;
    }
  }

  if (!videoInfo.aqModes.empty()) {
    HostUIConfigEntryRef item{videoEncoderParameters_.aqMode.id};
    std::vector<std::string> textsVec;
    std::vector<int32_t> valuesVec;
    for (int32_t i = 0; i < videoInfo.aqModes.size(); ++i) {
      valuesVec.push_back(i);
      const auto& label = videoInfo.aqModeLabels.empty() ? videoInfo.aqModes[i]
                                                         : videoInfo.aqModeLabels[i];
      textsVec.emplace_back(label);
    }
    item.MakeComboBox("AQ Mode", textsVec, valuesVec, videoEncoderParameters_.aqMode.value);
    item.SetTriggersUpdate(true);
    if (!item.IsSuccess() || !settingsList->Append(&item)) {
      LogWithContext(logLevelError, "Failed to populate AQ mode UI entry");
      return errFail;
    }
  }

  if (!videoInfo.tuneModes.empty()) {
    HostUIConfigEntryRef item{videoEncoderParameters_.tuneMode.id};
    std::vector<std::string> textsVec;
    std::vector<int32_t> valuesVec;
    for (int32_t i = 0; i < videoInfo.tuneModes.size(); ++i) {
      valuesVec.push_back(i);
      textsVec.emplace_back(videoInfo.tuneModes[i]);
    }
    item.MakeComboBox("Tune", textsVec, valuesVec, videoEncoderParameters_.tuneMode.value);
    item.SetTriggersUpdate(true);
    if (!item.IsSuccess() || !settingsList->Append(&item)) {
      LogWithContext(logLevelError, "Failed to populate tune UI entry");
      return errFail;
    }
  }

  if (videoInfo.lookaheadRange.max > 0) {
    HostUIConfigEntryRef item{videoEncoderParameters_.lookahead.id};
    const auto& range = videoInfo.lookaheadRange;
    item.MakeSlider("Lookahead", "frames", videoEncoderParameters_.lookahead.value, range.min,
                    range.max, range.defaultValue.value_or(range.min));
    item.SetTriggersUpdate(true);
    if (!item.IsSuccess() || !settingsList->Append(&item)) {
      LogWithContext(logLevelError, "Failed to populate lookahead slider UI entry");
      return errFail;
    }
  }

  if (videoInfo.keyframeIntervalRange.max > 0) {
    {
      HostUIConfigEntryRef item{videoEncoderParameters_.keyframeMode.id};
      const std::vector<std::string> texts{"Automatic", "Every N frames"};
      const std::vector<int32_t> values{0, 1};
      item.MakeRadioBox("Keyframes", texts, values, videoEncoderParameters_.keyframeMode.value);
      item.SetTriggersUpdate(true);
      if (!item.IsSuccess() || !settingsList->Append(&item)) {
        LogWithContext(logLevelError, "Failed to populate keyframe mode UI entry");
        return errFail;
      }
    }

    {
      HostUIConfigEntryRef item{videoEncoderParameters_.keyframeInterval.id};
      const auto& range = videoInfo.keyframeIntervalRange;
      item.MakeSlider("Keyframe interval", "frames", videoEncoderParameters_.keyframeInterval.value,
                      range.min, range.max, range.defaultValue.value_or(range.min));
      item.SetTriggersUpdate(true);
      item.SetDisabled(videoEncoderParameters_.keyframeMode.value == 0);
      if (!item.IsSuccess() || !settingsList->Append(&item)) {
        LogWithContext(logLevelError, "Failed to populate keyframe interval UI entry");
        return errFail;
      }
    }
  }

  return StatusCode::errNone;
}

const UIVideoEncoderParameters& UIVideoSettingsController::videoEncoderParameters() const noexcept {
  return videoEncoderParameters_;
}

std::string UIVideoSettingsController::makeConfigEntryName(std::string_view configEntryName) const {
  return std::string(kPluginPrefix) + "_" + std::string(encoderInfo_.encoderName) + "_" +
         std::string(configEntryName);
}

} // namespace rck
