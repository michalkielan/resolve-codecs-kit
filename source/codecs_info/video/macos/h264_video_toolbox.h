// clang-format off
// AUTO-GENERATED - DO NOT EDIT
// Generated from codecs.yaml by tools/generator/generate_plugin_info.py
#pragma once
#include "encoder/encoder_info.h"

namespace {

constexpr const std::array<std::string_view, 4> kH264VideoToolboxInfoSupportedContainers = {
"m4a", "mkv", "mov", "mp4"};

constexpr const std::array<const std::string_view, 6> kH264VideoToolboxInfoPresets = {
"baseline", "constrained_baseline", "main", "extended", "high", "constrained_high"};

} // namespace

namespace rck::encoders {

constexpr const EncoderInfo kH264VideoToolboxInfo = {
    .uuid = {0x00, 0x42, 0x86, 0x77, 0xba, 0x3b, 0x4e, 0x04, 0xac, 0x73, 0xdf, 0xb3, 0x4d, 0x47, 0xe6, 0xbe},
    .codecGroup = "H.264",
    .codecName = "H264 VideoToolbox (rck)",
    .fourCC = 'avc1',
    .encoderName = "h264_videotoolbox",
    .supportedContainers = kH264VideoToolboxInfoSupportedContainers,
    .extra = VideoEncoderExtra{
        .hwAcceleration = HardwareAcceleration::VideoToolbox,
        .pixelFormat = PixelFormat::Nv12,
        .hSubsampling = 2,
        .vSubsampling = 2,
        .qualityModes = asInt(QualityMode::CQP) | asInt(QualityMode::VBR),
        .qp = {.min = 1, .max = 51, .defaultValue = 25},
        .presets = kH264VideoToolboxInfoPresets,
        .defaultPreset = 4,
        .bitDepth = 8,
    }
};

} // namespace rck::encoders
