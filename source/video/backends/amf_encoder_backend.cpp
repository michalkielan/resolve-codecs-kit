#include "video/backends/amf_encoder_backend.h"
#include "IOPluginDefs.h"
#include "avutil/av_util.h"
#include "common/constants.h"
#include "common/util.h"
#include "logger/logger.h"
#include "ui/video_settings_controller.h"

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavutil/error.h>
#include <libavutil/mem.h>
#include <libavutil/opt.h>
}

#include <algorithm>
#include <string>

using namespace IOPlugin;

namespace rck {

StatusCode AmfBackend::init(UniqueAVCodecContext& codecContext,
                            util::FrameSize /*frameSize*/,
                            AVPixelFormat pixelFormat) {
  // The AMF encoder accepts software frames directly. No hardware device context has to be set up.
  codecContext->pix_fmt = pixelFormat;
  return StatusCode::errNone;
}

void AmfBackend::applyOptions(UniqueAVCodecContext& codecContext,
                              const UIVideoSettingsController& settings,
                              const VideoEncoderExtra& videoEncoderExtra) {
  int ret{};
  try {
    const auto& preset = util::safe_span_get(videoEncoderExtra.presets,
                                             settings.videoEncoderParameters().preset.value);
    LogWithContext(logLevelInfo, "Setting AMF preset to: {}", preset);
    const std::string presetStr = std::string(preset);
    ret = av_opt_set(codecContext->priv_data, "preset", presetStr.c_str(), /*search_flags=*/0);
    if (ret < 0) {
      LogWithContext(logLevelError, "Failed to set AMF preset: {}", avMakeErrorString(ret));
    }
  } catch (const std::out_of_range& err) {
    LogWithContext(logLevelError, "Read AMF preset failed: {}", err.what());
  }

  std::string rateControl{};
  switch (settings.videoEncoderParameters().qualityMode.value) {
  case QualityMode::CQP:
    rateControl = "cqp";
    break;
  case QualityMode::VBR:
    rateControl = "vbr_peak";
    break;
  default:
    LogWithContext(logLevelError, "Unsupported AMF quality mode: {}",
                   static_cast<int>(settings.videoEncoderParameters().qualityMode.value));
    return;
  }

  ret = av_opt_set(codecContext->priv_data, "rc", rateControl.c_str(), /*search_flags=*/0);
  if (ret < 0) {
    LogWithContext(logLevelError, "Failed to set AMF rate control mode: {}",
                   avMakeErrorString(ret));
  } else if (settings.videoEncoderParameters().qualityMode.value == QualityMode::CQP) {
    const auto& qpRange = videoEncoderExtra.qp;
    const int32_t qp =
        std::clamp(settings.videoEncoderParameters().qp.value, static_cast<int32_t>(qpRange.min),
                   static_cast<int32_t>(qpRange.max));
    // AMF has no single QP option; the quantizer is set per frame type.
    for (const char* qpOption : {"qp_i", "qp_p", "qp_b"}) {
      if (!av_opt_find(codecContext->priv_data, qpOption, /*obj_name=*/nullptr,
                       /*search_flags=*/0, AV_OPT_SEARCH_CHILDREN)) {
        continue;
      }
      ret = av_opt_set_int(codecContext->priv_data, qpOption, qp, /*search_flags=*/0);
      if (ret < 0) {
        LogWithContext(logLevelError, "Failed to set AMF QP option '{}': {}", qpOption,
                       avMakeErrorString(ret));
      }
    }
  } else {
    codecContext->bit_rate = settings.videoEncoderParameters().bitRate.value * kBitsPerKilobit;
  }

  // Force IDR frames so that every I-frame is a random access point. This
  // keeps the stream compatible with all supported containers and seeking.
  ret = av_opt_set_int(codecContext->priv_data, "forced_idr", 1, /*search_flags=*/0);
  if (ret < 0) {
    LogWithContext(logLevelError, "Failed to set AMF forced IDR: {}", avMakeErrorString(ret));
  }
}

StatusCode AmfBackend::sendFrame(UniqueAVCodecContext& codecContext, AVFrame* frame, int64_t pts) {
  frame->pts = pts;
  const int ret = avcodec_send_frame(codecContext.get(), frame);
  if (ret < 0) {
    LogWithContext(logLevelError, "Failed to send frame: {}", avMakeErrorString(ret));
    return StatusCode::errFail;
  }
  return StatusCode::errNone;
}

} // namespace rck
