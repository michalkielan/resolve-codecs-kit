#pragma once

#include "common/util.h"
#include "video/video_encoder_backend.h"

#include "avutil/av_util.h"

struct AVFrame;

namespace rck {

class VaapiBackend : public VideoEncoderBackend {
 public:
  IOPlugin::StatusCode init(UniqueAVCodecContext& codecContext,
                            util::FrameSize frameSize,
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
