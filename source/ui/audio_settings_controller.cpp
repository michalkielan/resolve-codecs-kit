#include "audio_settings_controller.h"

#include "common/constants.h"
#include "encoder/encoder_info.h"
#include "logger/logger.h"

namespace {
constexpr const std::string_view kBitrateEntryName{"bitrate"};
constexpr const std::string_view kAfterburnerEntryName{"afterburner"};
constexpr const std::string_view kDitheringEntryName{"dithering"};

constexpr const int32_t kDefaultBitrateKbps{128};
constexpr const bool kDefaultAfterburner{true};
constexpr const bool kDefaultDithering{false};
constexpr const int kBitrateSliderMinValue{64};
constexpr const int kBitrateSliderMaxValue{512};
constexpr const int kBitrateSliderStep{32};
} // namespace

namespace rck {

UIAudioSettingsController::UIAudioSettingsController(const EncoderInfo& encoderInfo) :
  encoderInfo_{encoderInfo},
  audioEncoderParameters_{
      .bitrateKbps = {.id = makeConfigEntryName(kBitrateEntryName), .value = kDefaultBitrateKbps},
      .afterburner = {.id = makeConfigEntryName(kAfterburnerEntryName),
                      .value = kDefaultAfterburner},
      .dithering = {.id = makeConfigEntryName(kDitheringEntryName), .value = kDefaultDithering},

  } {}

void UIAudioSettingsController::load(IPropertyProvider* properties) {
  properties->GetINT32(audioEncoderParameters_.bitrateKbps.id.c_str(),
                       audioEncoderParameters_.bitrateKbps.value);
  if (encoderInfo_.audioInfo().supportedAfterBurner) {
    uint8_t afterburner = 1;
    properties->GetUINT8(audioEncoderParameters_.afterburner.id.c_str(), afterburner);
    audioEncoderParameters_.afterburner.value = afterburner != 0;
  }
  if (encoderInfo_.audioInfo().supportedDithering) {
    uint8_t dithering = 0;
    properties->GetUINT8(audioEncoderParameters_.dithering.id.c_str(), dithering);
    audioEncoderParameters_.dithering.value = dithering != 0;
  }
}

StatusCode UIAudioSettingsController::render(HostListRef* settingsList) {
  {
    HostUIConfigEntryRef item{audioEncoderParameters_.bitrateKbps.id};
    item.MakeSlider("Bit Rate", "kbps", audioEncoderParameters_.bitrateKbps.value,
                    kBitrateSliderMinValue, kBitrateSliderMaxValue, kDefaultBitrateKbps,
                    kBitrateSliderStep);
    item.SetTriggersUpdate(true);
    if (!item.IsSuccess() || !settingsList->Append(&item)) {
      LogWithContext(logLevelError, "Failed to populate bitrate slider UI entry");
      return errFail;
    }
  }

  if (encoderInfo_.audioInfo().supportedAfterBurner) {
    HostUIConfigEntryRef item{audioEncoderParameters_.afterburner.id};
    item.MakeCheckBox("", "Afterburner", audioEncoderParameters_.afterburner.value);
    item.SetTriggersUpdate(true);
    if (!item.IsSuccess() || !settingsList->Append(&item)) {
      LogWithContext(logLevelError, "Failed to populate afterburner checkbox UI entry");
      return errFail;
    }
  }

  if (encoderInfo_.audioInfo().supportedDithering) {
    HostUIConfigEntryRef item{audioEncoderParameters_.dithering.id};
    item.MakeCheckBox("", "Dithering", audioEncoderParameters_.dithering.value);
    item.SetTriggersUpdate(false);
    if (!item.IsSuccess() || !settingsList->Append(&item)) {
      LogWithContext(logLevelError, "Failed to populate dithering checkbox UI entry");
      return errFail;
    }
  }

  return errNone;
}

const UIAudioEncoderParameters& UIAudioSettingsController::audioEncoderParameters() const noexcept {
  return audioEncoderParameters_;
}

std::string UIAudioSettingsController::makeConfigEntryName(std::string_view configEntryName) const {
  return std::string(kPluginPrefix) + "_" + std::string(encoderInfo_.encoderName) + "_" +
         std::string(configEntryName);
}

} // namespace rck
