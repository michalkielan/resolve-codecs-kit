#pragma once

#include "encoder_info.h"

namespace {
constexpr const std::array<std::string_view, 4> kAacAtInfoSupportedContainers = {"m4a", "mkv",
                                                                                 "mov", "mp4"};
} // namespace

constexpr const EncoderInfo kAacAtInfo = {
    .uuid = {0xe1, 0xe6, 0x88, 0x61, 0x62, 0xcf, 0x88, 0xf7, 0x61, 0x23, 0x3e, 0xca, 0x94, 0xb8,
             0xf8, 0x31},
    .codecGroup = "Audio (resolve-codecs-kit)",
    .codecName = "AAC AudioToolbox (resolve-codecs-kit)",
    .fourCC = 'aac ',
    .encoderName = "aac_at",
    .supportedContainers = kAacAtInfoSupportedContainers,
    .extra =
        AudioEncoderExtra{
            .defaultBitRateBps = 128000,
            .audioEncoderCodecType = AudioEncoderCodecType::AacAt,
            .sampleFormat = AudioSampleFormat::Int16Interleaved,
            .supportedAfterBurner = false,
            .supportedDithering = true,
        }

};
