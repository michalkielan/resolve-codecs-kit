// clang-format off
// AUTO-GENERATED - DO NOT EDIT
// Generated from codecs.yaml by tools/generator/generate_plugin_info.py
#pragma once
#include "encoder/encoder_info.h"

namespace {

constexpr const std::array<std::string_view, 4> kH264AmfInfoSupportedContainers = {
"m4a", "mkv", "mov", "mp4"};

constexpr const std::array<const std::string_view, 4> kH264AmfInfoPresets = {
"speed", "balanced", "quality", "high_quality"};

constexpr const std::array<const std::string_view, 4> kH264AmfInfoPresetLabels = {
"Fastest", "Balanced", "Quality", "Highest Quality"};

} // namespace

namespace rck::encoders {

constexpr const EncoderInfo kH264AmfInfo = {
    .uuid = {0xce, 0x1e, 0x8f, 0xae, 0xd5, 0x18, 0x46, 0xbe, 0x9b, 0xe2, 0xc2, 0x26, 0xcb, 0x2d, 0xe2, 0x43},
    .codecGroup = "H.264",
    .codecName = "H264 AMF (rck)",
    .fourCC = 'avc1',
    .encoderName = "h264_amf",
    .supportedContainers = kH264AmfInfoSupportedContainers,
    .extra = VideoEncoderExtra{
        .hwAcceleration = HardwareAcceleration::Amf,
        .pixelFormat = PixelFormat::Nv12,
        .hSubsampling = 2,
        .vSubsampling = 2,
        .qualityModes = asInt(QualityMode::CQP) | asInt(QualityMode::VBR),
        .qp = {.min = 0, .max = 51, .defaultValue = 25},
        .presets = kH264AmfInfoPresets,
        .presetLabels = kH264AmfInfoPresetLabels,
        .defaultPreset = 1,
        .bitDepth = 8,
    }
};

} // namespace rck::encoders
