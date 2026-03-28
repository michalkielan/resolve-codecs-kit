#pragma once

#include "encoder_info.h"

namespace {
constexpr const std::array<std::string_view, 4> kAACInfoSupportedContainers = {"m4a", "mkv", "mov",
                                                                               "mp4"};
constexpr const int kDefaultBitrate = 128000;
} // namespace

constexpr const EncoderInfo kAacInfo = {.uuid = {0xe9, 0x9d, 0x4e, 0x44, 0xe6, 0xac, 0xf7, 0x44,
                                                 0xa2, 0x7d, 0x5c, 0x48, 0xed, 0xfc, 0xd3, 0xef},
                                        .codecGroup = "Audio (resolve-codecs-kit)",
                                        .codecName = "AAC (resolve-codecs-kit)",
                                        .fourCC = 'aac ',
                                        .encoderName = "aac",
                                        .supportedContainers = kAACInfoSupportedContainers,
                                        .extra =
                                            AudioEncoderExtra{
                                                .defaultBitRateBps = kDefaultBitrate,
                                                .audioEncoderCodecType = AudioEncoderCodecType::Aac,
                                                .sampleFormat = AudioSampleFormat::FloatPlanar,
                                                .supportedAfterBurner = false,
                                                .supportedDithering = false,
                                            }

};

constexpr const EncoderInfo kFdkAacInfo = {
    .uuid = {0xc3, 0xac, 0xb4, 0x94, 0x4b, 0xa2, 0xff, 0xc7, 0x2c, 0xfe, 0x44, 0x7c, 0x51, 0xe4,
             0xaa, 0x7d},
    .codecGroup = "Audio (resolve-codecs-kit)",
    .codecName = "FDK AAC (resolve-codecs-kit)",
    .fourCC = 'aac ',
    .encoderName = "libfdk_aac",
    .supportedContainers = kAACInfoSupportedContainers,
    .extra =
        AudioEncoderExtra{
            .defaultBitRateBps = kDefaultBitrate,
            .audioEncoderCodecType = AudioEncoderCodecType::FdkAac,
            .sampleFormat = AudioSampleFormat::Int16Interleaved,
            .supportedAfterBurner = true,
            .supportedDithering = true,
        }

};

constexpr const EncoderInfo kAacAtInfo = {
    .uuid = {0xe1, 0xe6, 0x88, 0x61, 0x62, 0xcf, 0x88, 0xf7, 0x61, 0x23, 0x3e, 0xca, 0x94, 0xb8,
             0xf8, 0x31},
    .codecGroup = "Audio (resolve-codecs-kit)",
    .codecName = "AAC AudioToolbox (resolve-codecs-kit)",
    .fourCC = 'aac ',
    .encoderName = "aac_at",
    .supportedContainers = kAACInfoSupportedContainers,
    .extra =
        AudioEncoderExtra{
            .defaultBitRateBps = kDefaultBitrate,
            .audioEncoderCodecType = AudioEncoderCodecType::AacAt,
            .sampleFormat = AudioSampleFormat::Int16Interleaved,
            .supportedAfterBurner = false,
            .supportedDithering = true,
        }

};
