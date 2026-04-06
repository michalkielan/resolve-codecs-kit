#include "sw_encoder_backend.h"

#include "logger/logger.h"
#include "ui_video_settings_controller.h"

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavutil/opt.h>
}

namespace rck {

constexpr const std::string_view kSoftwareCqpParam = "qp";

StatusCode SwBackend::init(UniqueAVCodecContext& codecContext,
                           uint32_t width,
                           uint32_t height,
                           AVPixelFormat pixelFormat) {
  codecContext->pix_fmt = pixelFormat;
  return StatusCode::errNone;
}

void SwBackend::applyOptions(UniqueAVCodecContext& codecContext,
                             UIVideoSettingsController& settings) {
  av_opt_set_int(codecContext->priv_data, kSoftwareCqpParam.data(), settings.getQP(), 0);
}

StatusCode SwBackend::sendFrame(UniqueAVCodecContext& codecContext, AVFrame* frame, int64_t pts) {
  frame->pts = pts;
  const int ret = avcodec_send_frame(codecContext.get(), frame);
  if (ret < 0) {
    LogWithContext(logLevelError, "Failed to encode frame. {}", avMakeErrorString(ret));
    return StatusCode::errFail;
  }
  return StatusCode::errNone;
}

} // namespace rck
