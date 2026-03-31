#pragma once

#include "encoder_info.h"

namespace {
constexpr const std::array<std::string_view, 4> kAacInfoSupportedContainers = {"m4a", "mkv", "mov",
                                                                               "mp4"};
} // namespace

constexpr const EncoderInfo kAacInfo = {.uuid = {0xe9, 0x9d, 0x4e, 0x44, 0xe6, 0xac, 0xf7, 0x44,
                                                 0xa2, 0x7d, 0x5c, 0x48, 0xed, 0xfc, 0xd3, 0xef},
                                        .codecGroup = "Audio (resolve-codecs-kit)",
                                        .codecName = "AAC (resolve-codecs-kit)",
                                        .fourCC = 'aac ',
                                        .encoderName = "aac",
                                        .supportedContainers = kAacInfoSupportedContainers,
                                        .extra =
                                            AudioEncoderExtra{
                                                .defaultBitRateBps = 128000,
                                                .audioEncoderCodecType = AudioEncoderCodecType::Aac,
                                                .sampleFormat = AudioSampleFormat::FloatPlanar,
                                                .supportedAfterBurner = false,
                                                .supportedDithering = false,
                                            }

};
