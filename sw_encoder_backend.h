#pragma once

#include "video_encoder_backend.h"

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavutil/error.h>
#include <libavutil/mem.h>
#include <libavutil/opt.h>
}

namespace rck {

class SwBackend : public VideoEncoderBackend {
 public:
  StatusCode init(UniqueAVCodecContext& codecContext,
                  uint32_t width,
                  uint32_t height,
                  AVPixelFormat pixelFormat) override;

  void applyOptions(UniqueAVCodecContext& codecContext,
                    UIVideoSettingsController& settings) override;

  StatusCode sendFrame(UniqueAVCodecContext& codecContext, AVFrame* frame, int64_t pts) override;
};

} // namespace rck
