// clang-format off
// AUTO-GENERATED - DO NOT EDIT
// Generated from codecs.yaml by tools/generator/generate_plugin_info.py
#pragma once
#include "encoder/encoder_info.h"

namespace {

constexpr const std::array<std::string_view, 4> kHevcAmfInfoSupportedContainers = {
"m4a", "mkv", "mov", "mp4"};

constexpr const std::array<const std::string_view, 4> kHevcAmfInfoPresets = {
"speed", "balanced", "quality", "high_quality"};

constexpr const std::array<const std::string_view, 4> kHevcAmfInfoPresetLabels = {
"Fastest", "Balanced", "Quality", "Highest Quality"};

} // namespace

namespace rck::encoders {

constexpr const EncoderInfo kHevcAmfInfo = {
    .uuid = {0x7a, 0xe7, 0xd1, 0x27, 0xb1, 0x77, 0x4d, 0xa0, 0xbe, 0xfa, 0xd8, 0x13, 0x7a, 0x42, 0xf2, 0xbd},
    .codecGroup = "H.265",
    .codecName = "H265 AMF (rck)",
    .fourCC = 'hvc1',
    .encoderName = "hevc_amf",
    .supportedContainers = kHevcAmfInfoSupportedContainers,
    .extra = VideoEncoderExtra{
        .hwAcceleration = HardwareAcceleration::Amf,
        .pixelFormat = PixelFormat::Nv12,
        .hSubsampling = 2,
        .vSubsampling = 2,
        .qualityModes = asInt(QualityMode::CQP) | asInt(QualityMode::VBR),
        .qp = {.min = 0, .max = 51, .defaultValue = 25},
        .presets = kHevcAmfInfoPresets,
        .presetLabels = kHevcAmfInfoPresetLabels,
        .defaultPreset = 1,
        .bitDepth = 8,
    }
};

} // namespace rck::encoders
