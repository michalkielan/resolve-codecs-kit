#include "audio_settings_controller.h"

#include "common/constants.h"
#include "encoder/encoder_info.h"
#include "logger/logger.h"

namespace rck {

static constexpr const std::string_view kBitrateEntryName{"bitrate"};
static constexpr const std::string_view kAfterburnerEntryName{"afterburner"};
static constexpr const std::string_view kDitheringEntryName{"dithering"};

static constexpr const int32_t kDefaultBitrateKbps{128};
static constexpr const bool kDefaultAfterburner{true};
static constexpr const bool kDefaultDithering{false};
static constexpr const int kBitrateSliderMinValue = 64;
static constexpr const int kBitrateSliderMaxValue = 512;
static constexpr const int kBitrateSliderStep = 32;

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
  HostUIConfigEntryRef bitrateItem{makeConfigEntryName(kBitrateEntryName)};
  bitrateItem.MakeSlider("Bit Rate", "kbps", bitrateKbps_, kBitrateSliderMinValue,
                         kBitrateSliderMaxValue, kDefaultBitrateKbps, kBitrateSliderStep);
  bitrateItem.SetTriggersUpdate(true);
  if (!bitrateItem.IsSuccess() || !settingsList->Append(&bitrateItem)) {
    LogWithContext(logLevelError, "Failed to populate bitrate slider UI entry");
    return errFail;
  }

  if (encoderInfo_.audioInfo().supportedAfterBurner) {
    HostUIConfigEntryRef afterburnerItem{makeConfigEntryName(kAfterburnerEntryName)};
    afterburnerItem.MakeCheckBox("", "Afterburner", afterburner_);
    afterburnerItem.SetTriggersUpdate(true);
    if (!afterburnerItem.IsSuccess() || !settingsList->Append(&afterburnerItem)) {
      LogWithContext(logLevelError, "Failed to populate afterburner checkbox UI entry");
      return errFail;
    }
  }

  if (encoderInfo_.audioInfo().supportedDithering) {
    HostUIConfigEntryRef ditheringItem{makeConfigEntryName(kDitheringEntryName)};
    ditheringItem.MakeCheckBox("", "Dithering", dithering_);
    ditheringItem.SetTriggersUpdate(false);
    if (!ditheringItem.IsSuccess() || !settingsList->Append(&ditheringItem)) {
      LogWithContext(logLevelError, "Failed to populate dithering checkbox UI entry");
      return errFail;
    }
  }

  return errNone;
}

bool UIAudioSettingsController::getAfterburner() const noexcept {
  if (encoderInfo_.audioInfo().supportedAfterBurner) {
    return afterburner_;
  }
  return false;
}

int32_t UIAudioSettingsController::getBitrateKbps() const noexcept {
  return bitrateKbps_;
}

bool UIAudioSettingsController::getDithering() const noexcept {
  if (encoderInfo_.audioInfo().supportedDithering) {
    return dithering_;
  }
  return false;
}

std::string UIAudioSettingsController::makeConfigEntryName(std::string_view configEntryName) const {
  return std::string(kPluginPrefix) + "_" + std::string(encoderInfo_.encoderName) + "_" +
         std::string(configEntryName);
}

} // namespace rck
