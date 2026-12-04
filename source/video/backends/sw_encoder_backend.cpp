#include "video/backends/sw_encoder_backend.h"
#include "common/constants.h"
#include "common/util.h"
#include "logger/logger.h"
#include "ui/video_settings_controller.h"

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavutil/opt.h>
}

#include <algorithm>
#include <string>
#include <string_view>

namespace rck {

StatusCode SwBackend::init(UniqueAVCodecContext& codecContext,
                           util::FrameSize /*frameSize*/,
                           AVPixelFormat pixelFormat) {
  codecContext->pix_fmt = pixelFormat;
  return StatusCode::errNone;
}

void SwBackend::applyOptions(UniqueAVCodecContext& codecContext,
                             const UIVideoSettingsController& settings,
                             const VideoEncoderExtra& videoEncoderExtra) {
  if (!videoEncoderExtra.presets.empty()) {
    try {
      const auto& preset = util::safe_span_get(videoEncoderExtra.presets,
                                               settings.videoEncoderParameters().preset.value);
      const std::string presetStr{preset};
      if (codecContext->codec_id == AV_CODEC_ID_VP9) {
        av_opt_set(codecContext->priv_data, "deadline", presetStr.c_str(), /*search_flags=*/0);
      } else {
        av_opt_set(codecContext->priv_data, "preset", presetStr.c_str(), /*search_flags=*/0);
      }
    } catch (const std::out_of_range& err) {
      LogWithContext(logLevelError, "Read preset failed: {}", err.what());
    }
  }

  const auto qualityMode = settings.videoEncoderParameters().qualityMode.value;
  switch (qualityMode) {
  case QualityMode::CRF:
    if (codecContext->codec_id == AV_CODEC_ID_VP9) {
      codecContext->bit_rate = 0;
    }
    av_opt_set_int(codecContext->priv_data, "crf",
                   std::max<int32_t>(0, settings.videoEncoderParameters().qp.value),
                   /*search_flags=*/0);
    break;
  case QualityMode::CQP:
    av_opt_set_int(codecContext->priv_data, "qp",
                   std::max<int32_t>(0, settings.videoEncoderParameters().qp.value),
                   /*search_flags=*/0);
    break;
  case QualityMode::VBR:
    codecContext->bit_rate = settings.videoEncoderParameters().bitRate.value * kBitsPerKilobit;
    break;
  default:
    break;
  }

  if (!videoEncoderExtra.aqModes.empty()) {
    try {
      const auto& aqMode = util::safe_span_get(videoEncoderExtra.aqModes,
                                               settings.videoEncoderParameters().aqMode.value);
      int ret = 0;
      if (std::string{codecContext->codec->name} == "libx265") {
        const std::string param{"aq-mode=" + std::string(aqMode)};
        ret = av_opt_set(codecContext->priv_data, "x265-params", param.c_str(), 0);
      } else {
        const std::string aqModeStr{std::string(aqMode)};
        ret = av_opt_set(codecContext->priv_data, "aq-mode", aqModeStr.c_str(), 0);
      }
      if (ret < 0) {
        LogWithContext(logLevelError, "Failed to set aq-mode: {}", avMakeErrorString(ret));
      }
    } catch (const std::out_of_range& err) {
      LogWithContext(logLevelError, "Read aq-mode failed: {}", err.what());
    }
  }

  if (!videoEncoderExtra.tuneModes.empty()) {
    try {
      const auto& tune = util::safe_span_get(videoEncoderExtra.tuneModes,
                                             settings.videoEncoderParameters().tuneMode.value);
      if (tune != "none") {
        const std::string tuneStr{std::string(tune)};
        const int ret =
            av_opt_set(codecContext->priv_data, "tune", tuneStr.c_str(), /*search_flags=*/0);
        if (ret < 0) {
          LogWithContext(logLevelError, "Failed to set tune: {}", avMakeErrorString(ret));
        }
      }
    } catch (const std::out_of_range& err) {
      LogWithContext(logLevelError, "Read tune failed: {}", err.what());
    }
  }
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
