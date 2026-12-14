// clang-format off
// AUTO-GENERATED - DO NOT EDIT
// Generated from codecs.yaml by tools/generator/generate_plugin_info.py
#pragma once
#include "encoder/encoder_info.h"

namespace {

constexpr const std::array<std::string_view, 4> kH264VaapiInfoSupportedContainers = {
"m4a", "mkv", "mov", "mp4"};

constexpr const std::array<const std::string_view, 3> kH264VaapiInfoPresets = {
"Speed", "Balanced", "Quality"};

} // namespace

namespace rck::encoders {

constexpr const EncoderInfo kH264VaapiInfo = {
    .uuid = {0x56, 0x75, 0xf1, 0x8d, 0xbc, 0x94, 0xb7, 0x7f, 0x2f, 0x16, 0xcb, 0xcb, 0x77, 0xcb, 0xd8, 0xab},
    .codecGroup = "H.264",
    .codecName = "H264 VAAPI (rck)",
    .fourCC = 'avc1',
    .encoderName = "h264_vaapi",
    .supportedContainers = kH264VaapiInfoSupportedContainers,
    .extra = VideoEncoderExtra{
        .hwAcceleration = HardwareAcceleration::Vaapi,
        .pixelFormat = PixelFormat::Nv12,
        .hSubsampling = 2,
        .vSubsampling = 2,
        .qualityModes = asInt(QualityMode::CQP) | asInt(QualityMode::VBR),
        .qp = {.min = 1, .max = 51, .defaultValue = 25},
        .presets = kH264VaapiInfoPresets,
        .defaultPreset = 1,
        .bitDepth = 8,
    }
};

} // namespace rck::encoders
