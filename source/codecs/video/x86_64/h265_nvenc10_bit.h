// clang-format off
// AUTO-GENERATED - DO NOT EDIT
// Generated from codecs.yaml by tools/generator/generate_codec_info.py
#pragma once
#include "encoder/encoder_info.h"

namespace {

constexpr const std::array<std::string_view, 4> kH265NvencInfo10BitSupportedContainers = {
"m4a", "mkv", "mov", "mp4"};

constexpr const std::array<const std::string_view, 7> kH265NvencInfo10BitPresets = {
"p1", "p2", "p3", "p4", "p5", "p6", "p7"};

constexpr const std::array<const std::string_view, 7> kH265NvencInfo10BitPresetLabels = {
"fastest", "faster", "fast", "medium", "slow", "slower", "slowest"};

constexpr const std::array<const std::string_view, 3> kH265NvencInfo10BitMultipassModes = {
"disabled", "qres", "fullres"};

constexpr const std::array<const std::string_view, 3> kH265NvencInfo10BitMultipassLabels = {
"Disable", "Quarter", "Full"};

} // namespace

namespace rck::encoders {

constexpr const EncoderInfo kH265NvencInfo10Bit = {
    .uuid = {0xa3, 0x26, 0x27, 0x3b, 0xc7, 0x54, 0x4b, 0x39, 0xa5, 0x15, 0xd3, 0x5d, 0xa7, 0x51, 0x7e, 0xcf},
    .codecGroup = "H.265",
    .codecName = "H265 NVENC 10 bit (rck)",
    .fourCC = 'hvc1',
    .encoderName = "hevc_nvenc",
    .supportedContainers = kH265NvencInfo10BitSupportedContainers,
    .extra = VideoEncoderExtra{
        .hwAcceleration = HardwareAcceleration::Nvenc,
        .pixelFormat = PixelFormat::P010,
        .hSubsampling = 2,
        .vSubsampling = 2,
        .qualityModes = asInt(QualityMode::CQP) | asInt(QualityMode::VBR),
        .qp = {0, 0, 51},
        .presets = kH265NvencInfo10BitPresets,
        .presetLabels = kH265NvencInfo10BitPresetLabels,
        .defaultPreset = 3,
        .bitDepth = 10,
        .supportsSpatialAq = true,
        .supportsTemporalAq = true,
        .multipassModes = kH265NvencInfo10BitMultipassModes,
        .multipassLabels = kH265NvencInfo10BitMultipassLabels,
        .defaultMultipass = 0,
        .lookaheadRange = {0, 32},
        .defaultLookahead = 0,
        .keyframeIntervalRange = {1, 1000},
        .defaultKeyframeInterval = 60,
    }
};

} // namespace rck::encoders
