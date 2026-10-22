#include "audio_settings_controller.h"

#include "common/constants.h"
#include "encoder/encoder_info.h"

namespace rck {

static constexpr const std::string_view kBitrateEntryName{"bitrate"};
static constexpr const std::string_view kAfterburnerEntryName{"afterburner"};
static constexpr const std::string_view kDitheringEntryName{"dithering"};

static constexpr const int32_t kDefaultBitrateKbps{128};
static constexpr const bool kDefaultAfterburner{true};
static constexpr const bool kDefaultDithering{false};

UIAudioSettingsController::UIAudioSettingsController(const EncoderInfo& encoderInfo) :
  encoderInfo_{encoderInfo},
  bitrateKbps_{kDefaultBitrateKbps},
  afterburner_{kDefaultAfterburner},
  dithering_{kDefaultDithering} {}

void UIAudioSettingsController::load(IPropertyProvider* properties) {
  properties->GetINT32(makeConfigEntryName(kBitrateEntryName).c_str(), bitrateKbps_);
  if (encoderInfo_.audioInfo().supportedAfterBurner) {
    uint8_t afterburner = 1;
    properties->GetUINT8(makeConfigEntryName(kAfterburnerEntryName).c_str(), afterburner);
    afterburner_ = afterburner != 0;
  }
  if (encoderInfo_.audioInfo().supportedDithering) {
    uint8_t dithering = 0;
    properties->GetUINT8(makeConfigEntryName(kDitheringEntryName).c_str(), dithering);
    dithering_ = dithering != 0;
  }
}

StatusCode UIAudioSettingsController::render(HostListRef* settingsList) {
  HostUIConfigEntryRef bitrateItem(makeConfigEntryName(kBitrateEntryName).c_str());
  bitrateItem.MakeSlider("Bit Rate", "kbps", bitrateKbps_, /*MinVal=*/64, /*MaxVal=*/512,
                         /*DefVal=*/kDefaultBitrateKbps, /*Step=*/32);
  bitrateItem.SetTriggersUpdate(true);
  if (!bitrateItem.IsSuccess() || !settingsList->Append(&bitrateItem)) {
    g_Log(logLevelError, "%s: Failed to populate bitrate slider UI entry", kPluginName.data());
    return errFail;
  }

  if (encoderInfo_.audioInfo().supportedAfterBurner) {
    HostUIConfigEntryRef afterburnerItem(makeConfigEntryName(kAfterburnerEntryName).c_str());
    afterburnerItem.MakeCheckBox("", "Afterburner", afterburner_);
    afterburnerItem.SetTriggersUpdate(true);
    if (!afterburnerItem.IsSuccess() || !settingsList->Append(&afterburnerItem)) {
      g_Log(logLevelError, "%s: Failed to populate afterburner checkbox UI entry",
            kPluginName.data());
      return errFail;
    }
  }

  if (encoderInfo_.audioInfo().supportedDithering) {
    HostUIConfigEntryRef ditheringItem(makeConfigEntryName(kDitheringEntryName).c_str());
    ditheringItem.MakeCheckBox("", "Dithering", dithering_);
    ditheringItem.SetTriggersUpdate(false);
    if (!ditheringItem.IsSuccess() || !settingsList->Append(&ditheringItem)) {
      g_Log(logLevelError, "%s: Failed to populate dithering checkbox UI entry",
            kPluginName.data());
      return errFail;
    }
  }

  return errNone;
}

bool UIAudioSettingsController::getAfterburner() const noexcept {
  if (encoderInfo_.audioInfo().supportedAfterBurner) {
    return afterburner_;
  } else {
    return false;
  }
}

int32_t UIAudioSettingsController::getBitrateKbps() const noexcept {
  return bitrateKbps_;
}

bool UIAudioSettingsController::getDithering() const noexcept {
  if (encoderInfo_.audioInfo().supportedDithering) {
    return dithering_;
  } else {
    return false;
  }
}

std::string UIAudioSettingsController::makeConfigEntryName(std::string_view configEntryName) const {
  return std::string(kPluginPrefix) + "_" + std::string(encoderInfo_.encoderName) + "_" +
         std::string(configEntryName);
}

} // namespace rck
