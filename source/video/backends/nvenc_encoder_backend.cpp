#include "video/backends/nvenc_encoder_backend.h"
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

StatusCode NvencBackend::init(UniqueAVCodecContext& codecContext,
                              util::FrameSize /*frameSize*/,
                              AVPixelFormat pixelFormat) {
  codecContext->pix_fmt = pixelFormat;
  return StatusCode::errNone;
}

void NvencBackend::applyOptions(UniqueAVCodecContext& codecContext,
                                const UIVideoSettingsController& settings,
                                const VideoEncoderExtra& videoEncoderExtra) {
  int ret{};
  try {
    const auto& preset = util::safe_span_get(videoEncoderExtra.presets,
                                             settings.videoEncoderParameters().preset.value);
    LogWithContext(logLevelInfo, "Setting NVENC preset to: {}", preset);
    const std::string presetStr = std::string(preset);
    ret = av_opt_set(codecContext->priv_data, "preset", presetStr.c_str(), 0);
    if (ret < 0) {
      LogWithContext(logLevelError, "Failed to set NVENC preset: {}", avMakeErrorString(ret));
    }
  } catch (const std::out_of_range& err) {
    LogWithContext(logLevelError, "Read NVENC preset failed: {}", err.what());
  }

  std::string rateControl{};
  switch (settings.videoEncoderParameters().qualityMode.value) {
  case QualityMode::CQP:
    rateControl = "constqp";
    break;
  case QualityMode::VBR:
    rateControl = "vbr";
    break;
  default:
    LogWithContext(logLevelError, "Unsupported NVENC quality mode: {}",
                   static_cast<int>(settings.videoEncoderParameters().qualityMode.value));
    return;
  }

  ret = av_opt_set(codecContext->priv_data, "rc", rateControl.c_str(), /*search_flags=*/0);
  if (ret < 0) {
    LogWithContext(logLevelError, "Failed to set NVENC rate control mode: {}",
                   avMakeErrorString(ret));
  } else if (settings.videoEncoderParameters().qualityMode.value == QualityMode::CQP) {
    ret = av_opt_set_int(codecContext->priv_data, "qp",
                         std::max<int32_t>(0, settings.videoEncoderParameters().qp.value),
                         /*search_flags=*/0);
    if (ret < 0) {
      LogWithContext(logLevelError, "Failed to set NVENC QP: {}", avMakeErrorString(ret));
    }
  } else {
    codecContext->bit_rate = settings.videoEncoderParameters().bitRate.value * kBitsPerKilobit;
  }

  if (videoEncoderExtra.supportsSpatialAq) {
    ret =
        av_opt_set_int(codecContext->priv_data, "spatial-aq",
                       static_cast<int64_t>(settings.videoEncoderParameters().spatialAq.value), 0);
    if (ret < 0) {
      LogWithContext(logLevelError, "Failed to set NVENC spatial AQ: {}", avMakeErrorString(ret));
    }
  }

  if (videoEncoderExtra.supportsTemporalAq) {
    ret =
        av_opt_set_int(codecContext->priv_data, "temporal-aq",
                       static_cast<int64_t>(settings.videoEncoderParameters().temporalAq.value), 0);
    if (ret < 0) {
      LogWithContext(logLevelError, "Failed to set NVENC temporal AQ: {}", avMakeErrorString(ret));
    }
  }
  const auto& lookaheadRange = videoEncoderExtra.lookaheadRange;
  const auto lookahead = std::clamp(settings.videoEncoderParameters().lookahead.value,
                                    static_cast<int32_t>(lookaheadRange.min),
                                    static_cast<int32_t>(lookaheadRange.max));
  ret = av_opt_set_int(codecContext->priv_data, "rc-lookahead", lookahead, 0);
  if (ret < 0) {
    LogWithContext(logLevelError, "Failed to set NVENC lookahead: {}", avMakeErrorString(ret));
  }
  const auto& keyframeIntervalRange = videoEncoderExtra.keyframeIntervalRange;
  const int32_t keyframeInterval =
      settings.videoEncoderParameters().keyframeMode.value == 0 || keyframeIntervalRange.max == 0
          ? 0
          : std::clamp(settings.videoEncoderParameters().keyframeInterval.value,
                       static_cast<int32_t>(keyframeIntervalRange.min),
                       static_cast<int32_t>(keyframeIntervalRange.max));
  if (keyframeInterval > 0) {
    codecContext->gop_size = keyframeInterval;
  }

  try {
    const auto& multipass = util::safe_span_get(videoEncoderExtra.multipassModes,
                                                settings.videoEncoderParameters().multipass.value);
    const std::string multipassStr = std::string(multipass);
    ret = av_opt_set(codecContext->priv_data, "multipass", multipassStr.c_str(), 0);
    if (ret < 0) {
      LogWithContext(logLevelError, "Failed to set NVENC multipass mode: {}",
                     avMakeErrorString(ret));
    }
  } catch (const std::out_of_range& err) {
    LogWithContext(logLevelError, "Read NVENC multipass mode failed: {}", err.what());
  }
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
