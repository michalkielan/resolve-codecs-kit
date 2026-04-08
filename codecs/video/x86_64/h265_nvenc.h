// clang-format off
// AUTO-GENERATED - DO NOT EDIT
// Generated from codecs.yaml by generate_codec_info.py
#pragma once
#include "encoder_info.h"

namespace {

constexpr const std::array<std::string_view, 4> kH265NvencInfoSupportedContainers = {
"m4a", "mkv", "mov", "mp4"};

constexpr const std::array<const std::string_view, 6> kH265NvencInfoPresets = {
"p1", "p3", "p4", "p5", "p6", "p7"};

} // namespace

namespace rck::encoders {

constexpr const EncoderInfo kH265NvencInfo = {
    .uuid = {0xbc, 0xe4, 0x2d, 0x8b, 0x87, 0x2b, 0x4e, 0x81, 0xbb, 0x52, 0x1d, 0x70, 0xe9, 0x00, 0xe4, 0xe0},
    .codecGroup = "H.265",
    .codecName = "H265 NVENC (rck)",
    .fourCC = 'hvc1',
    .encoderName = "hevc_nvenc",
    .supportedContainers = kH265NvencInfoSupportedContainers,
    .extra = VideoEncoderExtra{
        .hwAcceleration = HardwareAcceleration::Nvenc,
        .pixelFormat = PixelFormat::Nv12,
        .hSubsampling = 2,
        .vSubsampling = 2,
        .qualityModes = asInt(QualityMode::CQP) | asInt(QualityMode::VBR),
        .qp = {0, 0, 51},
        .presets = kH265NvencInfoPresets,
        .defaultPreset = 3,
        .bitDepth = 8,
    }
};

} // namespace rck::encoders
