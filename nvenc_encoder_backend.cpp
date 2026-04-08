#include "nvenc_encoder_backend.h"

#include "IOPluginDefs.h"
#include "av_util.h"
#include "logger/logger.h"
#include "ui_video_settings_controller.h"

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavutil/error.h>
#include <libavutil/mem.h>
#include <libavutil/opt.h>
}

using namespace IOPlugin;

namespace rck {

StatusCode NvencBackend::init(UniqueAVCodecContext& codecContext,
                              uint32_t width,
                              uint32_t height,
                              AVPixelFormat pixelFormat) {
  codecContext->pix_fmt = pixelFormat;
  return StatusCode::errNone;
}

void NvencBackend::applyOptions(UniqueAVCodecContext& codecContext,
                                const UIVideoSettingsController& settings,
                                const VideoEncoderExtra& /*videoEncoderExtra*/) {
  av_opt_set_int(codecContext->priv_data, "cq", settings.getQP(), 0);
}

StatusCode NvencBackend::sendFrame(UniqueAVCodecContext& codecContext,
                                   AVFrame* frame,
                                   int64_t pts) {
  frame->pts = pts;
  const int ret = avcodec_send_frame(codecContext.get(), frame);
  if (ret < 0) {
    LogWithContext(logLevelError, "Failed to send frame: {}", avMakeErrorString(ret));
    return StatusCode::errFail;
  }
  return StatusCode::errNone;
}

} // namespace rck
