#pragma once

#include "video/video_encoder_backend.h"

#include "avutil/av_util.h"

struct AVFrame;

namespace rck {

class VaapiBackend : public VideoEncoderBackend {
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

 private:
  UniqueAVBufferRef hwDeviceContext_{nullptr};
  UniqueAVBufferRef hwFramesContext_{nullptr};
};

} // namespace rck
