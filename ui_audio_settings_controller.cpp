#include "ui_audio_settings_controller.h"

static constexpr std::string_view kPluginName = "resolve-codecs-kit";
static constexpr std::string_view kPluginPrefix = "rck";

static constexpr std::string_view kBitrateEntryName = "bitrate";
static constexpr std::string_view kAfterburnerEntryName = "afterburner";

static constexpr const int32_t kDefaultBitrate{128};
static constexpr bool kDefaultAfterburner{true};

UIAudioSettingsController::UIAudioSettingsController(UIAudioSettingsControllerConfig config) :
  config_{std::move(config)}, bitrate_{kDefaultBitrate}, afterburner_{kDefaultAfterburner} {}

void UIAudioSettingsController::load(IPropertyProvider* p_pValues) {
  p_pValues->GetINT32(makeConfigEntryName(kBitrateEntryName).c_str(), bitrate_);
  if (config_.enableAfterBurner) {
    uint8_t afterburner = 1;
    p_pValues->GetUINT8(makeConfigEntryName(kAfterburnerEntryName).c_str(), afterburner);
    afterburner_ = afterburner != 0;
  }
}

StatusCode UIAudioSettingsController::render(HostListRef* p_pSettingsList) {
  HostUIConfigEntryRef bitrateItem(makeConfigEntryName(kBitrateEntryName).c_str());
  bitrateItem.MakeSlider("Bit Rate", "kbps", bitrate_, /*MinVal=*/64, /*MaxVal=*/512,
                         /*DefVal=*/kDefaultBitrate, /*Step=*/32);
  bitrateItem.SetTriggersUpdate(true);
  if (!bitrateItem.IsSuccess() || !p_pSettingsList->Append(&bitrateItem)) {
    g_Log(logLevelError, "%s: Failed to populate bitrate slider UI entry", kPluginName.data());
    return errFail;
  }

  if (config_.enableAfterBurner) {
    HostUIConfigEntryRef afterburnerItem(makeConfigEntryName(kAfterburnerEntryName).c_str());
    afterburnerItem.MakeCheckBox("Afterburner", "", afterburner_);
    afterburnerItem.SetTriggersUpdate(true);
    if (!afterburnerItem.IsSuccess() || !p_pSettingsList->Append(&afterburnerItem)) {
      g_Log(logLevelError, "%s: Failed to populate afterburner checkbox UI entry",
            kPluginName.data());
      return errFail;
    }
  }

  return errNone;
}

bool UIAudioSettingsController::getAfterburner() const {
  if (config_.enableAfterBurner) {
    return afterburner_;
  } else {
    return false;
  }
}

int32_t UIAudioSettingsController::getBitrate() const {
  return bitrate_;
}

std::string UIAudioSettingsController::makeConfigEntryName(std::string_view configEntryName) const {
  return std::string(kPluginPrefix) + "_" + std::string(config_.prefix) + "_" +
         std::string(configEntryName);
}
