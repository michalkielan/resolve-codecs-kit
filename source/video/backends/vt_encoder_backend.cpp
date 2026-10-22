#include "video/backends/vt_encoder_backend.h"
#include "IOPluginDefs.h"
#include "common/util.h"
#include "logger/logger.h"
#include "ui/video_settings_controller.h"

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavutil/opt.h>
}

#include <cstdlib>
#include <utility>

namespace rck {

StatusCode VtBackend::init(UniqueAVCodecContext& codecContext,
                           uint32_t width,
                           uint32_t height,
                           AVPixelFormat pixelFormat) {
  codecContext->pix_fmt = pixelFormat;
  return StatusCode::errNone;
}

void VtBackend::applyOptions(UniqueAVCodecContext& codecContext,
                             const UIVideoSettingsController& settings,
                             const VideoEncoderExtra& videoEncoderExtra) {
  try {
    const auto& profile = util::safe_span_get(videoEncoderExtra.presets, settings.getPreset());
    LogWithContext(logLevelInfo, "Setting video profile to: {}", profile);
    av_opt_set(codecContext->priv_data, "profile", profile.data(), 0);
  } catch (const std::out_of_range& err) {
    LogWithContext(logLevelError, "Read profile failed: {}", err.what());
  }

  const auto qualityMode = settings.getQualityMode();
  LogWithContext(logLevelInfo, "Setting quality mode to: {}", asString(qualityMode));
  switch (qualityMode) {
  case QualityMode::CQP:
    codecContext->global_quality = settings.getQP();
    break;
  case QualityMode::VBR:
    codecContext->bit_rate = settings.getBitRate();
    break;
  default:
    LogWithContext(logLevelError, "Unsupported VideoToolbox quality mode: {}",
                   static_cast<int>(settings.getQualityMode()));
    std::abort();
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
