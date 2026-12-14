// clang-format off
// AUTO-GENERATED - DO NOT EDIT
// Generated from codecs.yaml by tools/generator/generate_plugin_info.py
#pragma once
#include "encoder/encoder_info.h"

namespace {

constexpr const std::array<std::string_view, 4> kLibX265InfoSupportedContainers = {
"m4a", "mkv", "mov", "mp4"};

constexpr const std::array<const std::string_view, 10> kLibX265InfoPresets = {
"ultrafast", "superfast", "veryfast", "faster", "fast", "medium", "slow", "slower", "veryslow", "placebo"};

constexpr const std::array<const std::string_view, 5> kLibX265InfoAqModes = {
"0", "1", "2", "3", "4"};

constexpr const std::array<const std::string_view, 5> kLibX265InfoAqModeLabels = {
"Disabled", "Variance AQ", "Auto-variance AQ", "Auto-variance AQ (dark scenes)", "Auto-variance AQ (edge directed)"};

constexpr const std::array<const std::string_view, 7> kLibX265InfoTuneModes = {
"none", "animation", "grain", "fastdecode", "zerolatency", "psnr", "ssim"};

} // namespace

namespace rck::encoders {

constexpr const EncoderInfo kLibX265Info = {
    .uuid = {0x59, 0x3d, 0x31, 0x60, 0x80, 0xac, 0x4e, 0xe0, 0xa3, 0x50, 0x93, 0x25, 0x80, 0x47, 0x35, 0xc9},
    .codecGroup = "H.265",
    .codecName = "X265 (rck)",
    .fourCC = 'hvc1',
    .encoderName = "libx265",
    .supportedContainers = kLibX265InfoSupportedContainers,
    .extra = VideoEncoderExtra{
        .hwAcceleration = HardwareAcceleration::None,
        .pixelFormat = PixelFormat::Yuv420P,
        .hSubsampling = 2,
        .vSubsampling = 2,
        .qualityModes = asInt(QualityMode::CQP) | asInt(QualityMode::CRF) | asInt(QualityMode::VBR),
        .qp = {.min = 0, .max = 51, .defaultValue = 28},
        .presets = kLibX265InfoPresets,
        .defaultPreset = 5,
        .bitDepth = 8,
        .aqModes = kLibX265InfoAqModes,
        .aqModeLabels = kLibX265InfoAqModeLabels,
        .defaultAqMode = 1,
        .tuneModes = kLibX265InfoTuneModes,
        .defaultTuneMode = 0,
    }
};

} // namespace rck::encoders
