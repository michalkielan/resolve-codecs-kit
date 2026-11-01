#include "video/backends/vaapi_encoder_backend.h"
#include "common/constants.h"
#include "common/util.h"
#include "logger/logger.h"
#include "ui/video_settings_controller.h"

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavutil/opt.h>
}

#include <algorithm>
#include <cstdlib>
#include <fstream>

namespace rck {

constexpr const int kDriFirstRenderNode{128};
constexpr const int kDriLastRenderNode{136};
constexpr const std::string_view kIntelVendorId = "0x8086";
constexpr const int kInitialHwPoolSize{20};

static bool isIntelDevice(int nodeIndex) {
  const std::string vendorPath =
      "/sys/class/drm/renderD" + std::to_string(nodeIndex) + "/device/vendor";
  std::ifstream vendorFile(vendorPath);
  std::string vendor;
  vendorFile >> vendor;
  return vendor == kIntelVendorId;
}

[[nodiscard]] static AVBufferRef* findVaapiDevice() {
  int lastError{0};
  for (int i = kDriFirstRenderNode; i < kDriLastRenderNode; ++i) {
    if (!isIntelDevice(i)) {
      continue;
    }

    const std::string driRenderPath = "/dev/dri/renderD" + std::to_string(i);
    AVBufferRef* ctx{nullptr};
    lastError =
        av_hwdevice_ctx_create(&ctx, AV_HWDEVICE_TYPE_VAAPI, driRenderPath.c_str(), nullptr, 0);
    if (lastError >= 0) {
      LogWithContext(logLevelInfo, "VAAPI device created from {}", driRenderPath);
      return ctx;
    }
  }
  LogWithContext(logLevelError, "Failed to create a VAAPI device. {}",
                 avMakeErrorString(lastError));
  return nullptr;
}

StatusCode VaapiBackend::init(UniqueAVCodecContext& codecContext,
                              util::FrameSize frameSize,
                              AVPixelFormat pixelFormat) {
  codecContext->pix_fmt = AV_PIX_FMT_VAAPI;
  AVBufferRef* tmpHwDeviceContext = findVaapiDevice();
  if (tmpHwDeviceContext == nullptr) {
    return StatusCode::errUnsupported;
  }

  hwFramesContext_.reset(av_hwframe_ctx_alloc(tmpHwDeviceContext));
  if (hwFramesContext_ == nullptr) {
    return StatusCode::errUnsupported;
  }

  auto* framesCtx = reinterpret_cast<AVHWFramesContext*>(hwFramesContext_->data);
  framesCtx->format = AV_PIX_FMT_VAAPI;
  framesCtx->sw_format = pixelFormat;
  framesCtx->width = static_cast<int>(frameSize.width);
  framesCtx->height = static_cast<int>(frameSize.height);
  framesCtx->initial_pool_size = kInitialHwPoolSize;

  const int ret = av_hwframe_ctx_init(hwFramesContext_.get());
  if (ret < 0) {
    LogWithContext(logLevelError, "Failed to initialize VAAPI frame context. {}",
                   avMakeErrorString(ret));
    return StatusCode::errUnsupported;
  }

  codecContext->hw_frames_ctx = av_buffer_ref(hwFramesContext_.get());
  if (codecContext->hw_frames_ctx == nullptr) {
    return StatusCode::errUnsupported;
  }

  return StatusCode::errNone;
}

void VaapiBackend::applyOptions(UniqueAVCodecContext& codecContext,
                                const UIVideoSettingsController& settings,
                                const VideoEncoderExtra& /*videoEncoderExtra*/) {
  switch (settings.videoEncoderParameters().qualityMode.value) {
  case QualityMode::CQP:
    av_opt_set(codecContext->priv_data, "rc_mode", "CQP", /*search_flags=*/0);
    codecContext->global_quality = std::max<int32_t>(0, settings.videoEncoderParameters().qp.value);
    break;
  case QualityMode::CRF:
    av_opt_set_int(codecContext->priv_data, "crf",
                   std::max<int32_t>(0, settings.videoEncoderParameters().qp.value),
                   /*search_flags=*/0);
    break;
  case QualityMode::VBR:
    codecContext->bit_rate = settings.videoEncoderParameters().bitRate.value * kBitsPerKilobit;
    break;
  default:
    LogWithContext(logLevelError, "Unsupported VAAPI quality mode: {}",
                   static_cast<int>(settings.videoEncoderParameters().qualityMode.value));
    std::abort();
  }
  av_opt_set_int(codecContext->priv_data, "quality", settings.videoEncoderParameters().preset.value,
                 /*search_flags=*/0);
}

StatusCode VaapiBackend::sendFrame(UniqueAVCodecContext& codecContext,
                                   AVFrame* frame,
                                   int64_t pts) {
  UniqueAVFrame hwFrame(av_frame_alloc());
  if (hwFrame == nullptr) {
    return StatusCode::errAlloc;
  }

  int ret = av_hwframe_get_buffer(codecContext->hw_frames_ctx, hwFrame.get(), 0);
  if (ret < 0) {
    return StatusCode::errAlloc;
  }

  ret = av_hwframe_transfer_data(hwFrame.get(), frame, 0);
  if (ret < 0) {
    return StatusCode::errUnsupported;
  }

  hwFrame->pts = pts;
  ret = avcodec_send_frame(codecContext.get(), hwFrame.get());
  if (ret < 0) {
    return StatusCode::errFail;
  }

  return StatusCode::errNone;
}

} // namespace rck
