#pragma once

#include <array>
#include <cstdint>
#include <span>
#include <string_view>

#include "common/constants.h"

enum AudioEncoderCodecType { Aac, FdkAac, AacAt, Unknown };

struct AudioEncoderInfo {
  std::array<uint8_t, kUuidLength> uuid; // A unique 16-byte identifier for encoder definition.
  std::string_view codecGroup; // The category name shown in the Resolve.
  std::string_view codecName; // Codec name displayed in Resolve.
  uint32_t fourCC; // A four character codec code.
  std::string_view encoderName; // Exact encooder name passed to ffmpeg.
  int defaultBitRateBps; // Default audio bitrate in bits per second.
  std::span<const std::string_view> supportedContainers; // List of supported containers.
  AudioEncoderCodecType audioEncoderCodecType; // Codec identifier.
};
