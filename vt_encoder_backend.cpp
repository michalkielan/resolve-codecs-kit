#include "vt_encoder_backend.h"

#include "codecs/video/macos/h264_video_toolbox.h"
#include "logger/logger.h"
#include "ui_video_settings_controller.h"

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavutil/opt.h>
}

namespace rck {

constexpr const std::string_view kSoftwareCqpParam = "qp";

StatusCode VtBackend::init(UniqueAVCodecContext& codecContext,
                           uint32_t width,
                           uint32_t height,
                           AVPixelFormat pixelFormat) {
  codecContext->pix_fmt = pixelFormat;
  return StatusCode::errNone;
}

void VtBackend::applyOptions(UniqueAVCodecContext& codecContext,
                             UIVideoSettingsController& settings) {
  const auto& encoderInfo = encoders::kH264VideoToolboxInfo;
  av_opt_set(codecContext->priv_data, "profile",
             encoderInfo.videoInfo().presets[settings.getPreset()].data(), 0);

  switch (settings.getQualityMode()) {
  case QualityMode::CQP:
    codecContext->global_quality = settings.getQP();
    break;
  case QualityMode::VBR:
    codecContext->bit_rate = settings.getBitRate();
    break;
  default:
    std::unreachable();
    break;
  }
}

StatusCode VtBackend::sendFrame(UniqueAVCodecContext& codecContext, AVFrame* frame, int64_t pts) {
  frame->pts = pts;
  const int ret = avcodec_send_frame(codecContext.get(), frame);
  if (ret < 0) {
    LogWithContext(logLevelError, "Failed to encode frame. {}", avMakeErrorString(ret));
    return StatusCode::errFail;
  }
  return StatusCode::errNone;
}

} // namespace rck
