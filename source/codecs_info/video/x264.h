// clang-format off
// AUTO-GENERATED - DO NOT EDIT
// Generated from codecs.yaml by tools/generator/generate_plugin_info.py
#pragma once
#include "encoder/encoder_info.h"

namespace {

constexpr const std::array<std::string_view, 4> kLibX264InfoSupportedContainers = {
"m4a", "mkv", "mov", "mp4"};

constexpr const std::array<const std::string_view, 9> kLibX264InfoPresets = {
"ultrafast", "superfast", "veryfast", "faster", "fast", "medium", "slow", "slower", "veryslow"};

constexpr const std::array<const std::string_view, 4> kLibX264InfoAqModes = {
"0", "1", "2", "3"};

constexpr const std::array<const std::string_view, 4> kLibX264InfoAqModeLabels = {
"Disabled", "Variance AQ", "Auto-variance AQ", "Auto-variance AQ (dark scenes)"};

constexpr const std::array<const std::string_view, 9> kLibX264InfoTuneModes = {
"none", "film", "animation", "grain", "stillimage", "fastdecode", "zerolatency", "psnr", "ssim"};

} // namespace

namespace rck::encoders {

constexpr const EncoderInfo kLibX264Info = {
    .uuid = {0x8e, 0x5f, 0x24, 0x41, 0xe2, 0x62, 0xad, 0x38, 0x58, 0x79, 0x2f, 0x12, 0x58, 0x8b, 0x2c, 0xd9},
    .codecGroup = "H.264",
    .codecName = "X264 (rck)",
    .fourCC = 'avc1',
    .encoderName = "libx264",
    .supportedContainers = kLibX264InfoSupportedContainers,
    .extra = VideoEncoderExtra{
        .hwAcceleration = HardwareAcceleration::None,
        .pixelFormat = PixelFormat::Nv12,
        .hSubsampling = 2,
        .vSubsampling = 2,
        .qualityModes = asInt(QualityMode::CQP) | asInt(QualityMode::CRF) | asInt(QualityMode::VBR),
        .qp = {.min = 0, .max = 51, .defaultValue = 23},
        .presets = kLibX264InfoPresets,
        .defaultPreset = 5,
        .bitDepth = 8,
        .aqModes = kLibX264InfoAqModes,
        .aqModeLabels = kLibX264InfoAqModeLabels,
        .defaultAqMode = 1,
        .tuneModes = kLibX264InfoTuneModes,
        .defaultTuneMode = 0,
    }
};

} // namespace rck::encoders
