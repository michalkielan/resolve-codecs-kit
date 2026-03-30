#pragma once

#include "encoder_info.h"

#include "IOPluginProps.h"
#include "ui_video_settings_controller.h"

extern "C" {
#include <libavutil/pixfmt.h>
}

namespace {
constexpr const std::array<std::string_view, 4> kH264SupportedContainers = {"m4a", "mkv", "mov",
                                                                            "mp4"};
constexpr const std::array<const std::string_view, 9> kLibX264InfoPresets = {
    "ultrafast", "superfast", "veryfast", "faster", "fast", "medium", "slow", "slower", "veryslow",
};

constexpr const std::array<const std::string_view, 3> kH264VaapiInfoPresets = {
    {"Speed", "Balanced", "Quality"},
};

} // namespace

constexpr const EncoderInfo kLibX264Info = {
    .uuid = {0x8e, 0x5f, 0x24, 0x41, 0xe2, 0x62, 0xad, 0x38, 0x58, 0x79, 0x2f, 0x12, 0x58, 0x8b,
             0x2c, 0xd9},
    .codecGroup = "H.264",
    .codecName = "X264 (resolve-codecs-kit)",
    .fourCC = 'avc1',
    .encoderName = "libx264",
    .extra = VideoEncoderExtra{.hwAcceleration = HardwareAcceleration::None,
                               .pixelFormat = AVPixelFormat::AV_PIX_FMT_NV12,
                               .colorModel = IOPlugin::ComponentOrder::clrNV12,
                               .hSubsampling = 2,
                               .vSubsampling = 2,
                               .qualityModes = asInt(QualityMode::CQP) | asInt(QualityMode::CRF) |
                                               asInt(QualityMode::VBR),
                               .qp = {0, 23, 51},
                               .presets = kLibX264InfoPresets,
                               .defaultPreset = 5}};

constexpr const EncoderInfo kH264VaapiInfo = {
    .uuid = {0x56, 0x75, 0xf1, 0x8d, 0xbc, 0x94, 0xb7, 0x7f, 0x2f, 0x16, 0xcb, 0xcb, 0x77, 0xcb,
             0xd8, 0xab},
    .codecGroup = "H.264",
    .codecName = "H264 VAAPI (resolve-codecs-kit)",
    .fourCC = 'avc1',
    .encoderName = "h264_vaapi",
    .extra = VideoEncoderExtra{.hwAcceleration = HardwareAcceleration::Vaapi,
                               .pixelFormat = AVPixelFormat::AV_PIX_FMT_NV12,
                               .colorModel = IOPlugin::ComponentOrder::clrNV12,
                               .hSubsampling = 2,
                               .vSubsampling = 2,
                               .qualityModes = asInt(QualityMode::CQP) | asInt(QualityMode::VBR),
                               .qp = {1, 25, 51},
                               .presets = kH264VaapiInfoPresets,
                               .defaultPreset = 1}};
