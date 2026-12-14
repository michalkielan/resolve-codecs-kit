// clang-format off
// AUTO-GENERATED - DO NOT EDIT
// Generated from codecs.yaml by tools/generator/generate_plugin_info.py
#pragma once
#include "encoder/encoder_info.h"

namespace {

constexpr const std::array<std::string_view, 1> kOpusInfoSupportedContainers = {
"mkv"};

} // namespace

namespace rck::encoders {

constexpr const EncoderInfo kOpusInfo = {
    .uuid = {0x88, 0xa1, 0x88, 0x85, 0xbf, 0xfc, 0x47, 0x14, 0xbc, 0x90, 0xcc, 0x09, 0x9b, 0x34, 0x60, 0x8b},
    .codecGroup = "Audio",
    .codecName = "Opus (rck)",
    .fourCC = 'Opus',
    .encoderName = "libopus",
    .supportedContainers = kOpusInfoSupportedContainers,
    .extra = AudioEncoderExtra{
        .defaultBitRateBps = 128000,
        .sampleFormat = AudioSampleFormat::FloatPlanar,
        .supportedAfterBurner = false,
        .supportedDithering = false,
    }
};

} // namespace rck::encoders
