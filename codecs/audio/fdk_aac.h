#pragma once

#include "encoder_info.h"

namespace {
constexpr const std::array<std::string_view, 4> kFdkAacInfoSupportedContainers = {"m4a", "mkv",
                                                                                  "mov", "mp4"};
} // namespace

constexpr const EncoderInfo kFdkAacInfo = {
    .uuid = {0xc3, 0xac, 0xb4, 0x94, 0x4b, 0xa2, 0xff, 0xc7, 0x2c, 0xfe, 0x44, 0x7c, 0x51, 0xe4,
             0xaa, 0x7d},
    .codecGroup = "Audio (resolve-codecs-kit)",
    .codecName = "FDK AAC (resolve-codecs-kit)",
    .fourCC = 'aac ',
    .encoderName = "libfdk_aac",
    .supportedContainers = kFdkAacInfoSupportedContainers,
    .extra =
        AudioEncoderExtra{
            .defaultBitRateBps = 128000,
            .audioEncoderCodecType = AudioEncoderCodecType::FdkAac,
            .sampleFormat = AudioSampleFormat::Int16Interleaved,
            .supportedAfterBurner = true,
            .supportedDithering = true,
        }

};
