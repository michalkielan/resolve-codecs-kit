#pragma once

#include "video/video_encoder_backend.h"

namespace rck {

class VtBackend : public VideoEncoderBackend {
 public:
  IOPlugin::StatusCode init(UniqueAVCodecContext& codecContext,
                            uint32_t width,
                            uint32_t height,
                            AVPixelFormat pixelFormat) override;

  void applyOptions(UniqueAVCodecContext& codecContext,
                    const UIVideoSettingsController& settings,
                    const VideoEncoderExtra& videoEncoderExtra) override;

  IOPlugin::StatusCode sendFrame(UniqueAVCodecContext& codecContext,
                                 AVFrame* frame,
                                 int64_t pts) override;
};

} // namespace rck
