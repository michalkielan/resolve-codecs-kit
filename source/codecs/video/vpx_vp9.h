// clang-format off
// AUTO-GENERATED - DO NOT EDIT
// Generated from codecs.yaml by tools/generator/generate_codec_info.py
#pragma once
#include "encoder/encoder_info.h"

namespace {

constexpr const std::array<std::string_view, 2> kLibVpxVp9InfoSupportedContainers = {
"mov", "mp4"};

constexpr const std::array<const std::string_view, 3> kLibVpxVp9InfoPresets = {
"good", "best", "realtime"};

} // namespace

namespace rck::encoders {

constexpr const EncoderInfo kLibVpxVp9Info = {
    .uuid = {0xf5, 0xec, 0x0e, 0x85, 0xd3, 0x6a, 0x4c, 0x04, 0xa8, 0x15, 0x9b, 0x1e, 0x37, 0xd3, 0x52, 0x1f},
    .codecGroup = "VP9",
    .codecName = "VP9 VP9 (rck)",
    .fourCC = 'vp09',
    .encoderName = "libvpx-vp9",
    .supportedContainers = kLibVpxVp9InfoSupportedContainers,
    .extra = VideoEncoderExtra{
        .hwAcceleration = HardwareAcceleration::None,
        .pixelFormat = PixelFormat::Yuv420P,
        .hSubsampling = 2,
        .vSubsampling = 2,
        .qualityModes = asInt(QualityMode::CRF) | asInt(QualityMode::VBR),
        .qp = {.min = 0, .max = 63, .defaultValue = 31},
        .presets = kLibVpxVp9InfoPresets,
        .defaultPreset = 0,
        .bitDepth = 8,
    }
};

} // namespace rck::encoders
