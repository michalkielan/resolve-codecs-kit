#pragma once

#include "encoder_info.h"

namespace {
constexpr const std::array<std::string_view, 4> kAACInfoSupportedContainers = {"m4a", "mkv", "mov",
                                                                               "mp4"};
constexpr const int kDefaultBitrate = 12800;
} // namespace

constexpr const EncoderInfo kAacInfo = {
    .uuid = {0xA0, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D,
             0x0E, 0x0F},
    .codecGroup = "Audio (resolve-codecs-kit)",
    .codecName = "AAC (resolve-codecs-kit)",
    .fourCC = 'aac ',
    .encoderName = "aac",
    .supportedContainers = kAACInfoSupportedContainers,
    .extra = AudioEncoderExtra{.defaultBitRateBps = kDefaultBitrate,
                               .audioEncoderCodecType = AudioEncoderCodecType::Aac}

};

constexpr const EncoderInfo kFdkAacInfo = {
    .uuid = {0xA0, 0x03, 0x12, 0x23, 0x34, 0x0C, 0x07, 0x03, 0x0D, 0x0E, 0x1A, 0x4B, 0x2C, 0x1D,
             0x0E, 0x0F},
    .codecGroup = "Audio (resolve-codecs-kit)",
    .codecName = "FDK AAC (resolve-codecs-kit)",
    .fourCC = 'aac ',
    .encoderName = "libfdk_aac",
    .supportedContainers = kAACInfoSupportedContainers,
    .extra = AudioEncoderExtra{.defaultBitRateBps = kDefaultBitrate,
                               .audioEncoderCodecType = AudioEncoderCodecType::FdkAac}

};

constexpr const EncoderInfo kAacAtInfo = {
    .uuid = {0x7F, 0x4E, 0xB2, 0x91, 0xC3, 0x5A, 0xD8, 0x46, 0xE2, 0x0B, 0x93, 0xF1, 0x6D, 0x2E,
             0x47, 0xA5},
    .codecGroup = "Audio (resolve-codecs-kit)",
    .codecName = "AAC AudioToolbox (resolve-codecs-kit)",
    .fourCC = 'aac ',
    .encoderName = "aac_at",
    .supportedContainers = kAACInfoSupportedContainers,
    .extra = AudioEncoderExtra{.defaultBitRateBps = kDefaultBitrate,
                               .audioEncoderCodecType = AudioEncoderCodecType::AacAt}

};
