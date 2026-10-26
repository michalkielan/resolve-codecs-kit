#include "video_settings_controller.h"

#include "IOPluginDefs.h"
#include "logger/logger.h"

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
  values->GetINT32(qualityModeId_.c_str(), qualityMode);
  qualityMode_ = static_cast<QualityMode>(qualityMode);
  setFirstSupportedQualityMode();

  values->GetINT32(qpId_.c_str(), qp_);
  values->GetINT32(bitrateId_.c_str(), bitRate_);
  values->GetINT32(presetId_.c_str(), preset_);
  if (encoderInfo_.videoInfo().supportsSpatialAq) {
    uint8_t spatialAq = 0;
    values->GetUINT8(spatialAqId_.c_str(), spatialAq);
    spatialAq_ = spatialAq != 0;
  }
  if (encoderInfo_.videoInfo().supportsTemporalAq) {
    uint8_t temporalAq = 0;
    values->GetUINT8(temporalAqId_.c_str(), temporalAq);
    temporalAq_ = temporalAq != 0;
  }
  if (!encoderInfo_.videoInfo().multipassModes.empty()) {
    values->GetINT32(multipassId_.c_str(), multipass_);
  }
  if (encoderInfo_.videoInfo().lookaheadRange[1] > 0) {
    values->GetINT32(lookaheadId_.c_str(), lookahead_);
  }
  if (encoderInfo_.videoInfo().keyframeIntervalRange[1] > 0) {
    values->GetINT32(keyframeModeId_.c_str(), keyframeMode_);
    keyframeMode_ = std::clamp(keyframeMode_, 0, 1);
    values->GetINT32(keyframeIntervalId_.c_str(), keyframeInterval_);
  }
}

StatusCode UIVideoSettingsController::render(HostListRef* settingsList) const {
  StatusCode err = renderQuality(settingsList);
  if (err != errNone) {
    return err;
  }

  {
    HostUIConfigEntryRef item(makeConfigEntryName("reset"));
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
  qualityMode_ = QualityMode::CRF;
  setFirstSupportedQualityMode();

  qp_ = encoderInfo_.videoInfo().qp[1];
  bitRate_ = 6000;
  preset_ = encoderInfo_.videoInfo().defaultPreset;

  qualityModeId_ = makeConfigEntryName("q_mode");
  qpId_ = makeConfigEntryName("qp");
  bitrateId_ = makeConfigEntryName("bitrate");
  presetId_ = makeConfigEntryName("preset");
  spatialAqId_ = makeConfigEntryName("spatial_aq");
  temporalAqId_ = makeConfigEntryName("temporal_aq");
  multipassId_ = makeConfigEntryName("multipass");
  multipass_ = encoderInfo_.videoInfo().defaultMultipass;
  lookaheadId_ = makeConfigEntryName("lookahead");
  lookahead_ = encoderInfo_.videoInfo().defaultLookahead;
  keyframeModeId_ = makeConfigEntryName("keyframe_mode");
  keyframeIntervalId_ = makeConfigEntryName("keyframe_interval");
  keyframeMode_ = 0;
  keyframeInterval_ = encoderInfo_.videoInfo().defaultKeyframeInterval;
}

void UIVideoSettingsController::setFirstSupportedQualityMode() {
  if (!(static_cast<int32_t>(qualityMode_) & encoderInfo_.videoInfo().qualityModes)) {
    if (encoderInfo_.videoInfo().qualityModes & asInt(QualityMode::CRF)) {
      qualityMode_ = QualityMode::CRF;
    } else if (encoderInfo_.videoInfo().qualityModes & asInt(QualityMode::CQP)) {
      qualityMode_ = QualityMode::CQP;
    } else if (encoderInfo_.videoInfo().qualityModes & asInt(QualityMode::VBR)) {
      qualityMode_ = QualityMode::VBR;
    }
  }
}

StatusCode UIVideoSettingsController::renderQuality(HostListRef* settingsList) const {
  {
    HostUIConfigEntryRef item(presetId_);

    std::vector<std::string> textsVec;
    std::vector<int> valuesVec;
    const auto& videoInfo = encoderInfo_.videoInfo();

    for (int i = 0; i < videoInfo.presets.size(); i++) {
      valuesVec.push_back(i);
      const auto& label = videoInfo.presetLabels.empty() ? videoInfo.presets[i]
                                                         : videoInfo.presetLabels[i];
      textsVec.emplace_back(label);
    }

    item.MakeComboBox("Encoder Preset", textsVec, valuesVec, preset_);
    if (!item.IsSuccess() || !settingsList->Append(&item)) {
      LogWithContext(logLevelError, "Failed to populate encoder preset UI entry");
      return errFail;
    }
  }

  {
    HostUIConfigEntryRef item(qualityModeId_);

    std::vector<std::string> textsVec;
    std::vector<int32_t> valuesVec;

    if (encoderInfo_.videoInfo().qualityModes & asInt(QualityMode::CRF)) {
      textsVec.emplace_back("Constant Rate Factor");
      valuesVec.push_back(asInt(QualityMode::CRF));
    }

    if (encoderInfo_.videoInfo().qualityModes & asInt(QualityMode::CQP)) {
      textsVec.emplace_back("Constant Quality");
      valuesVec.push_back(asInt(QualityMode::CQP));
    }

    if (encoderInfo_.videoInfo().qualityModes & asInt(QualityMode::VBR)) {
      textsVec.emplace_back("Variable Rate");
      valuesVec.push_back(asInt(QualityMode::VBR));
    }

    int32_t qualityMode = asInt(qualityMode_);
    item.MakeRadioBox("Quality Control", textsVec, valuesVec, qualityMode);
    item.SetTriggersUpdate(true);

    if (!item.IsSuccess() || !settingsList->Append(&item)) {
      LogWithContext(logLevelError, "Failed to populate quality UI entry");
      return errFail;
    }
  }

  {
    HostUIConfigEntryRef item{qpId_};
    std::string label{};
    if (encoderInfo_.videoInfo().hwAcceleration == HardwareAcceleration::Nvenc && qp_ == 0) {
      label = "(automatic)";
    } else if (qp_ < encoderInfo_.videoInfo().qp[2] / 3) {
      label = "(high)";
    } else if (qp_ < encoderInfo_.videoInfo().qp[2] * 2 / 3) {
      label = "(medium)";
    } else {
      label = "(low)";
    }
    item.MakeSlider("QP", label, qp_, encoderInfo_.videoInfo().qp[0],
                    encoderInfo_.videoInfo().qp[2], encoderInfo_.videoInfo().qp[1]);
    item.SetTriggersUpdate(true);
    item.SetHidden(qualityMode_ == QualityMode::VBR);
    if (!item.IsSuccess() || !settingsList->Append(&item)) {
      LogWithContext(logLevelError, "Failed to populate QP slider");
      return errFail;
    }
  }

  {
    HostUIConfigEntryRef item{bitrateId_};
    item.MakeSlider("Bit Rate", "kb/s", bitRate_, 100, 100000, 1);
    item.SetHidden(qualityMode_ != QualityMode::VBR);

    if (!item.IsSuccess() || !settingsList->Append(&item)) {
      LogWithContext(logLevelError, "Failed to populate bitrate slider UI entry");
      return errFail;
    }
  }

  if (encoderInfo_.videoInfo().supportsSpatialAq) {
    HostUIConfigEntryRef item(spatialAqId_);
    item.MakeCheckBox("", "Spatial AQ", spatialAq_);
    item.SetTriggersUpdate(true);
    if (!item.IsSuccess() || !settingsList->Append(&item)) {
      LogWithContext(logLevelError, "Failed to populate spatial AQ checkbox UI entry");
      return errFail;
    }
  }

  if (encoderInfo_.videoInfo().supportsTemporalAq) {
    HostUIConfigEntryRef item(temporalAqId_);
    item.MakeCheckBox("", "Temporal AQ", temporalAq_);
    item.SetTriggersUpdate(true);
    if (!item.IsSuccess() || !settingsList->Append(&item)) {
      LogWithContext(logLevelError, "Failed to populate temporal AQ checkbox UI entry");
      return errFail;
    }
  }

  const auto& videoInfo = encoderInfo_.videoInfo();
  if (!videoInfo.multipassModes.empty()) {
    HostUIConfigEntryRef item(multipassId_);
    std::vector<std::string> textsVec;
    std::vector<int32_t> valuesVec;
    for (int32_t i = 0; i < videoInfo.multipassModes.size(); ++i) {
      valuesVec.push_back(i);
      const auto& label = videoInfo.multipassLabels.empty() ? videoInfo.multipassModes[i]
                                                            : videoInfo.multipassLabels[i];
      textsVec.emplace_back(label);
    }
    item.MakeComboBox("Multipass", textsVec, valuesVec, multipass_);
    item.SetTriggersUpdate(true);
    if (!item.IsSuccess() || !settingsList->Append(&item)) {
      LogWithContext(logLevelError, "Failed to populate multipass UI entry");
      return errFail;
    }
  }

  if (videoInfo.lookaheadRange[1] > 0) {
    HostUIConfigEntryRef item(lookaheadId_);
    item.MakeSlider("Lookahead", "frames", lookahead_, videoInfo.lookaheadRange[0],
                    videoInfo.lookaheadRange[1], videoInfo.defaultLookahead);
    item.SetTriggersUpdate(true);
    if (!item.IsSuccess() || !settingsList->Append(&item)) {
      LogWithContext(logLevelError, "Failed to populate lookahead slider UI entry");
      return errFail;
    }
  }

  if (videoInfo.keyframeIntervalRange[1] > 0) {
    {
      HostUIConfigEntryRef item(keyframeModeId_);
      const std::vector<std::string> texts{"Automatic", "Every N frames"};
      const std::vector<int32_t> values{0, 1};
      item.MakeRadioBox("Keyframes", texts, values, keyframeMode_);
      item.SetTriggersUpdate(true);
      if (!item.IsSuccess() || !settingsList->Append(&item)) {
        LogWithContext(logLevelError, "Failed to populate keyframe mode UI entry");
        return errFail;
      }
    }

    {
      HostUIConfigEntryRef item(keyframeIntervalId_);
      item.MakeSlider("Keyframe interval", "frames", keyframeInterval_,
                      videoInfo.keyframeIntervalRange[0], videoInfo.keyframeIntervalRange[1],
                      videoInfo.defaultKeyframeInterval);
      item.SetTriggersUpdate(true);
      item.SetDisabled(keyframeMode_ == 0);
      if (!item.IsSuccess() || !settingsList->Append(&item)) {
        LogWithContext(logLevelError, "Failed to populate keyframe interval UI entry");
        return errFail;
      }
    }
  }

  return StatusCode::errNone;
}

QualityMode UIVideoSettingsController::getQualityMode() const noexcept {
  return qualityMode_;
}

int32_t UIVideoSettingsController::getQP() const noexcept {
  return std::max<int>(0, qp_);
}

int32_t UIVideoSettingsController::getBitRate() const noexcept {
  return bitRate_ * 1000;
}

int32_t UIVideoSettingsController::getPreset() const noexcept {
  return preset_;
}

bool UIVideoSettingsController::getSpatialAq() const noexcept {
  return encoderInfo_.videoInfo().supportsSpatialAq && spatialAq_;
}

bool UIVideoSettingsController::getTemporalAq() const noexcept {
  return encoderInfo_.videoInfo().supportsTemporalAq && temporalAq_;
}

int32_t UIVideoSettingsController::getMultipass() const noexcept {
  return multipass_;
}

int32_t UIVideoSettingsController::getLookahead() const noexcept {
  const auto& range = encoderInfo_.videoInfo().lookaheadRange;
  return std::clamp(lookahead_, static_cast<int32_t>(range[0]), static_cast<int32_t>(range[1]));
}

int32_t UIVideoSettingsController::getKeyframeInterval() const noexcept {
  if (keyframeMode_ == 0 || encoderInfo_.videoInfo().keyframeIntervalRange[1] == 0) {
    return 0;
  }
  const auto& range = encoderInfo_.videoInfo().keyframeIntervalRange;
  return std::clamp(keyframeInterval_, static_cast<int32_t>(range[0]),
                    static_cast<int32_t>(range[1]));
}

std::string UIVideoSettingsController::makeConfigEntryName(std::string_view configEntryName) const {
  return std::string(kPluginPrefix) + "_" + std::string(encoderInfo_.encoderName) + "_" +
         std::string(configEntryName);
}

} // namespace rck
