// clang-format off
// AUTO-GENERATED - DO NOT EDIT
// Generated from codecs.yaml by tools/generator/generate_codec_info.py
#pragma once
#include "encoder/encoder_info.h"

namespace {

constexpr const std::array<std::string_view, 4> kH264NvencInfoSupportedContainers = {
"m4a", "mkv", "mov", "mp4"};

constexpr const std::array<const std::string_view, 7> kH264NvencInfoPresets = {
"p1", "p2", "p3", "p4", "p5", "p6", "p7"};

constexpr const std::array<const std::string_view, 7> kH264NvencInfoPresetLabels = {
"fastest", "faster", "fast", "medium", "slow", "slower", "slowest"};

constexpr const std::array<const std::string_view, 3> kH264NvencInfoMultipassModes = {
"disabled", "qres", "fullres"};

constexpr const std::array<const std::string_view, 3> kH264NvencInfoMultipassLabels = {
"Disable", "Quarter", "Full"};

} // namespace

namespace rck::encoders {

constexpr const EncoderInfo kH264NvencInfo = {
    .uuid = {0xe9, 0x6b, 0xfb, 0x3d, 0xf1, 0x04, 0x43, 0x0f, 0x86, 0x64, 0x28, 0xde, 0x37, 0xc2, 0xa3, 0x41},
    .codecGroup = "H.264",
    .codecName = "H264 NVENC (rck)",
    .fourCC = 'avc1',
    .encoderName = "h264_nvenc",
    .supportedContainers = kH264NvencInfoSupportedContainers,
    .extra = VideoEncoderExtra{
        .hwAcceleration = HardwareAcceleration::Nvenc,
        .pixelFormat = PixelFormat::Nv12,
        .hSubsampling = 2,
        .vSubsampling = 2,
        .qualityModes = asInt(QualityMode::CQP) | asInt(QualityMode::VBR),
        .qp = {0, 0, 51},
        .presets = kH264NvencInfoPresets,
        .presetLabels = kH264NvencInfoPresetLabels,
        .defaultPreset = 3,
        .bitDepth = 8,
        .supportsSpatialAq = true,
        .supportsTemporalAq = true,
        .multipassModes = kH264NvencInfoMultipassModes,
        .multipassLabels = kH264NvencInfoMultipassLabels,
        .defaultMultipass = 0,
        .lookaheadRange = {0, 32},
        .defaultLookahead = 0,
        .keyframeIntervalRange = {1, 1000},
        .defaultKeyframeInterval = 60,
    }
};

} // namespace rck::encoders
