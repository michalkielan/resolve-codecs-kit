#pragma once

#include "video_encoder_backend.h"

namespace rck {

class VaapiBackend : public VideoEncoderBackend {
 public:
  StatusCode init(UniqueAVCodecContext& codecContext,
                  uint32_t width,
                  uint32_t height,
                  AVPixelFormat pixelFormat) override;

  void applyOptions(UniqueAVCodecContext& codecContext,
                    UIVideoSettingsController& settings) override;

  StatusCode sendFrame(UniqueAVCodecContext& codecContext, AVFrame* frame, int64_t pts) override;

 private:
  UniqueAVBufferRef hwDeviceContext_{nullptr};
  UniqueAVBufferRef hwFramesContext_{nullptr};
};

} // namespace rck
