// clang-format off
// AUTO-GENERATED - DO NOT EDIT
// Generated from codecs.yaml by tools/generator/generate_plugin_info.py
#pragma once
#include "encoder/encoder_info.h"

namespace {

constexpr const std::array<std::string_view, 4> kHevcVaapiInfoSupportedContainers = {
"m4a", "mkv", "mov", "mp4"};

constexpr const std::array<const std::string_view, 3> kHevcVaapiInfoPresets = {
"Speed", "Balanced", "Quality"};

} // namespace

namespace rck::encoders {

constexpr const EncoderInfo kHevcVaapiInfo = {
    .uuid = {0x3d, 0x80, 0x21, 0xb8, 0x54, 0xd1, 0x4d, 0xc8, 0xa5, 0xe7, 0xd1, 0x44, 0xbd, 0x4c, 0x17, 0xcf},
    .codecGroup = "H.265",
    .codecName = "H265 VAAPI (rck)",
    .fourCC = 'hvc1',
    .encoderName = "hevc_vaapi",
    .supportedContainers = kHevcVaapiInfoSupportedContainers,
    .extra = VideoEncoderExtra{
        .hwAcceleration = HardwareAcceleration::Vaapi,
        .pixelFormat = PixelFormat::Nv12,
        .hSubsampling = 2,
        .vSubsampling = 2,
        .qualityModes = asInt(QualityMode::CQP) | asInt(QualityMode::VBR),
        .qp = {.min = 1, .max = 51, .defaultValue = 25},
        .presets = kHevcVaapiInfoPresets,
        .defaultPreset = 1,
        .bitDepth = 8,
    }
};

} // namespace rck::encoders
