#include "nvenc_encoder_backend.h"

#include "ui_video_settings_controller.h"

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavutil/error.h>
#include <libavutil/mem.h>
#include <libavutil/opt.h>
}

#include <string_view>

using namespace IOPlugin;

namespace rck {

constexpr const std::string_view kNvencCqParam = "cq";

StatusCode NvencBackend::init(UniqueAVCodecContext& codecContext,
                              uint32_t width,
                              uint32_t height,
                              AVPixelFormat pixelFormat) {
  codecContext->pix_fmt = pixelFormat;
  return StatusCode::errNone;
}

void NvencBackend::applyOptions(UniqueAVCodecContext& codecContext,
                                UIVideoSettingsController& settings) {
  av_opt_set_int(codecContext->priv_data, kNvencCqParam.data(), settings.getQP(), 0);
}

StatusCode NvencBackend::sendFrame(UniqueAVCodecContext& codecContext,
                                   AVFrame* frame,
                                   int64_t pts) {
  frame->pts = pts;
  int ret = avcodec_send_frame(codecContext.get(), frame);
  if (ret < 0)
    return StatusCode::errFail;
  return StatusCode::errNone;
}

} // namespace rck
