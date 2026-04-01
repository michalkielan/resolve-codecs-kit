#pragma once

#include "IOPluginDefs.h"

#include "av_util.h"
#include "ui_video_settings_controller.h"

extern "C" {
#include <libavutil/pixfmt.h>
}

#include <cstdint>

namespace rck {

class VideoEncoderBackend {
 public:
  virtual ~VideoEncoderBackend() = default;

  /// @brief Called during DoOpen after AVCodecContext allocated
  virtual IOPlugin::StatusCode init(UniqueAVCodecContext& codecContext,
                                    uint32_t width,
                                    uint32_t height,
                                    AVPixelFormat pixelFormat) = 0;

  /// @brief Apply CQP/CRF/VBR settings
  virtual void applyOptions(UniqueAVCodecContext& codecContext,
                            UIVideoSettingsController& settings) = 0;

  /// @brief Called when sending a frame
  virtual IOPlugin::StatusCode sendFrame(UniqueAVCodecContext& codecContext,
                                         AVFrame* frame,
                                         int64_t pts) = 0;
};

} // namespace rck
