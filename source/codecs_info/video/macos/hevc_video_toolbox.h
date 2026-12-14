// clang-format off
// AUTO-GENERATED - DO NOT EDIT
// Generated from codecs.yaml by tools/generator/generate_plugin_info.py
#pragma once
#include "encoder/encoder_info.h"

namespace {

constexpr const std::array<std::string_view, 4> kHevcVideoToolboxInfoSupportedContainers = {
"m4a", "mkv", "mov", "mp4"};

constexpr const std::array<const std::string_view, 1> kHevcVideoToolboxInfoPresets = {
"main"};

} // namespace

namespace rck::encoders {

constexpr const EncoderInfo kHevcVideoToolboxInfo = {
    .uuid = {0x3c, 0xcc, 0xf2, 0x45, 0x60, 0x69, 0x4e, 0xde, 0x8b, 0x2b, 0x64, 0x46, 0xb6, 0x44, 0xd7, 0x67},
    .codecGroup = "H.265",
    .codecName = "HEVC VideoToolbox (rck)",
    .fourCC = 'hvc1',
    .encoderName = "hevc_videotoolbox",
    .supportedContainers = kHevcVideoToolboxInfoSupportedContainers,
    .extra = VideoEncoderExtra{
        .hwAcceleration = HardwareAcceleration::VideoToolbox,
        .pixelFormat = PixelFormat::Nv12,
        .hSubsampling = 2,
        .vSubsampling = 2,
        .qualityModes = asInt(QualityMode::CQP) | asInt(QualityMode::VBR),
        .qp = {.min = 1, .max = 51, .defaultValue = 25},
        .presets = kHevcVideoToolboxInfoPresets,
        .defaultPreset = 0,
        .bitDepth = 8,
    }
};

} // namespace rck::encoders
