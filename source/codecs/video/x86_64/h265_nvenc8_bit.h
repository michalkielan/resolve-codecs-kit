// clang-format off
// AUTO-GENERATED - DO NOT EDIT
// Generated from codecs.yaml by tools/generator/generate_codec_info.py
#pragma once
#include "encoder/encoder_info.h"

namespace {

constexpr const std::array<std::string_view, 4> kH265NvencInfo8BitSupportedContainers = {
"m4a", "mkv", "mov", "mp4"};

constexpr const std::array<const std::string_view, 7> kH265NvencInfo8BitPresets = {
"p1", "p2", "p3", "p4", "p5", "p6", "p7"};

constexpr const std::array<const std::string_view, 7> kH265NvencInfo8BitPresetLabels = {
"fastest", "faster", "fast", "medium", "slow", "slower", "slowest"};

constexpr const std::array<const std::string_view, 3> kH265NvencInfo8BitMultipassModes = {
"disabled", "qres", "fullres"};

constexpr const std::array<const std::string_view, 3> kH265NvencInfo8BitMultipassLabels = {
"Disable", "Quarter", "Full"};

} // namespace

namespace rck::encoders {

constexpr const EncoderInfo kH265NvencInfo8Bit = {
    .uuid = {0x92, 0x86, 0x10, 0xc1, 0x0e, 0xf9, 0x43, 0xc3, 0xa7, 0xc8, 0x6b, 0xc5, 0x17, 0x8b, 0xd7, 0x51},
    .codecGroup = "H.265",
    .codecName = "H265 NVENC 8 bit (rck)",
    .fourCC = 'hvc1',
    .encoderName = "hevc_nvenc",
    .supportedContainers = kH265NvencInfo8BitSupportedContainers,
    .extra = VideoEncoderExtra{
        .hwAcceleration = HardwareAcceleration::Nvenc,
        .pixelFormat = PixelFormat::Nv12,
        .hSubsampling = 2,
        .vSubsampling = 2,
        .qualityModes = asInt(QualityMode::CQP) | asInt(QualityMode::VBR),
        .qp = {0, 0, 51},
        .presets = kH265NvencInfo8BitPresets,
        .presetLabels = kH265NvencInfo8BitPresetLabels,
        .defaultPreset = 3,
        .bitDepth = 8,
        .supportsSpatialAq = true,
        .supportsTemporalAq = true,
        .multipassModes = kH265NvencInfo8BitMultipassModes,
        .multipassLabels = kH265NvencInfo8BitMultipassLabels,
        .defaultMultipass = 0,
        .lookaheadRange = {0, 32},
        .defaultLookahead = 0,
        .keyframeIntervalRange = {1, 1000},
        .defaultKeyframeInterval = 60,
    }
};

} // namespace rck::encoders
