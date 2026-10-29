// Based on / portions copied from: https://github.com/EdvinNilsson/ffmpeg_encoder_plugin
// Licensed under GPLv3

#include "video/video_encoder.h"

#include "IOPluginDefs.h"
#include "avutil/av_util.h"
#include "common/scope_exit.h"
#include "common/util.h"
#include "encoder/encoder_info.h"
#include "logger/logger.h"
#include "plugin/plugin_utils.h"
#include "plugin/scoped_buffer_lock.h"
#include "ui/video_settings_controller.h"
#include "video/video_encoder_backend_factory.h"
#include "wrapper/host_api.h"

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavutil/error.h>
#include <libavutil/mem.h>
#include <libavutil/opt.h>
}

#include <cstdlib>
#include <cstring>

namespace rck {

constexpr const int16_t kColorMatrixDefault{1};
constexpr const int16_t kColorPrimariesDefault{1};
constexpr const int16_t kTransferFunctionDefault{1};
constexpr const uint32_t kTemporalReorderingOff{0};
constexpr const int kThreadCountAuto{0};
constexpr const uint8_t kVideoRange{0};
constexpr const uint8_t kFullRange{1};
constexpr const uint8_t kSinglePass{0};
constexpr const std::array<uint8_t, 2> kDataRange{kVideoRange, kFullRange};

static constexpr AVPixelFormat toAvPixelFormat(PixelFormat pixelFormat) {
  switch (pixelFormat) {
  case PixelFormat::Yuv420P:
    return AV_PIX_FMT_YUV420P;
  case PixelFormat::Nv12:
    return AV_PIX_FMT_NV12;
  case PixelFormat::P010:
    return AV_PIX_FMT_P010;
  case PixelFormat::Rgb24:
    return AV_PIX_FMT_RGB24;
  case PixelFormat::Rgba32:
    return AV_PIX_FMT_RGBA;
  default:
    return AV_PIX_FMT_NONE;
  }
}

static constexpr IOPlugin::ComponentOrder toColorModel(PixelFormat pixelFormat) {
  switch (pixelFormat) {
  case PixelFormat::Yuv420P:
    return IOPlugin::ComponentOrder::clrYUVp;
  case PixelFormat::Nv12:
  case PixelFormat::P010:
    return IOPlugin::ComponentOrder::clrNV12;
  case PixelFormat::Rgb24:
    return IOPlugin::ComponentOrder::clrRGB;
  case PixelFormat::Rgba32:
    return IOPlugin::ComponentOrder::clrRGBA;
  default:
    LogWithContext(logLevelError, "Unsupported pixel format: {}", static_cast<int>(pixelFormat));
    std::abort();
  }
}

VideoEncoder::VideoEncoder(const EncoderInfo& encoderInfo) :
  encoderInfo_{encoderInfo},
  video_encoder_backend_{
      VideoEncoderBackendFactory::create(encoderInfo_.videoInfo().hwAcceleration)} {}

StatusCode VideoEncoder::DoInit(HostPropertyCollectionRef* /*properties*/) {
  setAvLogLevel();
  LogWithContext(logLevelInfo, "FFmpeg version: {}", av_version_info());
  return StatusCode::errNone;
}

StatusCode VideoEncoder::registerCodecs(HostListRef* codecList, const EncoderInfo& encoderInfo) {
  HostPropertyCollectionRef codecInfo{};
  if (!codecInfo.IsValid()) {
    return StatusCode::errAlloc;
  }

  LogWithContext(logLevelInfo, "Register codec: '{}'", encoderInfo.encoderName);
  codecInfo.SetProperty(pIOPropUUID, propTypeUInt8, encoderInfo.uuid.data(),
                        static_cast<int>(encoderInfo.uuid.size()));

  codecInfo.SetProperty(pIOPropGroup, propTypeString, encoderInfo.codecGroup.data(),
                        static_cast<int>(encoderInfo.codecGroup.size()));

  codecInfo.SetProperty(pIOPropName, propTypeString, encoderInfo.codecName.data(),
                        static_cast<int>(encoderInfo.codecName.size()));

  codecInfo.SetProperty(pIOPropFourCC, propTypeUInt32, &encoderInfo.fourCC, /*p_NumValues=*/1);

  constexpr const uint32_t mediaVideo = MediaType::mediaVideo;
  codecInfo.SetProperty(pIOPropMediaType, propTypeUInt32, &mediaVideo, /*p_NumValues=*/1);

  constexpr const uint32_t direction = CodecDirection::dirEncode;
  codecInfo.SetProperty(pIOPropCodecDirection, propTypeUInt32, &direction, /*p_NumValues=*/1);

  const uint32_t colorModel = toColorModel(encoderInfo.videoInfo().pixelFormat);
  codecInfo.SetProperty(pIOPropColorModel, propTypeUInt32, &colorModel, /*p_NumValues=*/1);
  codecInfo.SetProperty(pIOPropHSubsampling, propTypeUInt8, &encoderInfo.videoInfo().hSubsampling,
                        1);
  codecInfo.SetProperty(pIOPropVSubsampling, propTypeUInt8, &encoderInfo.videoInfo().vSubsampling,
                        1);

  codecInfo.SetProperty(pIOPropDataRange, propTypeUInt8, kDataRange.data(),
                        static_cast<int>(kDataRange.size()));

  const uint32_t bitDepth = encoderInfo.videoInfo().bitDepth;
  codecInfo.SetProperty(pIOPropBitDepth, propTypeUInt32, &bitDepth, /*p_NumValues=*/1);
  codecInfo.SetProperty(pIOPropBitsPerSample, propTypeUInt32, &bitDepth, /*p_NumValues=*/1);

  constexpr const uint32_t temporalReordering = kTemporalReorderingOff;
  codecInfo.SetProperty(pIOPropTemporalReordering, propTypeUInt32, &temporalReordering,
                        /*p_NumValues=*/1);

  constexpr const uint8_t fieldSupport =
      FieldOrder::fieldProgressive | FieldOrder::fieldTop | FieldOrder::fieldBottom;
  codecInfo.SetProperty(pIOPropFieldOrder, propTypeUInt8, &fieldSupport, /*p_NumValues=*/1);

  constexpr const uint8_t isThreadSafe = 1;
  codecInfo.SetProperty(pIOPropThreadSafe, propTypeUInt8, &isThreadSafe, /*p_NumValues=*/1);

  codecInfo.SetProperty(pIOPropHWAcc, propTypeUInt8, &encoderInfo.videoInfo().hwAcceleration,
                        /*p_NumValues=*/1);

  const auto supportedContainers = makeSupportedContainersString(encoderInfo.supportedContainers);
  codecInfo.SetProperty(pIOPropContainerList, propTypeString, supportedContainers.c_str(),
                        static_cast<int>(supportedContainers.size()));

  if (!codecList->Append(&codecInfo)) {
    return StatusCode::errFail;
  }

  return StatusCode::errNone;
}

StatusCode VideoEncoder::getEncoderSettings(HostPropertyCollectionRef* properties,
                                            HostListRef* settingsList,
                                            const EncoderInfo& encoderInfo) {
  HostCodecConfigCommon commonProps{};
  commonProps.Load(properties);

  UIVideoSettingsController settings{/*commonProps=*/{}, encoderInfo};
  settings.load(properties);

  return settings.render(settingsList);
}

StatusCode VideoEncoder::DoOpen(HostBufferRef* hostBuffer) {
  commonProps_.Load(hostBuffer);

  uiSettingsController_ = std::make_unique<UIVideoSettingsController>(commonProps_, encoderInfo_);
  uiSettingsController_->load(hostBuffer);

  constexpr const int16_t colorMatrix = kColorMatrixDefault;
  hostBuffer->SetProperty(pIOColorMatrix, propTypeInt16, &colorMatrix, /*p_NumValues=*/1);

  constexpr const int16_t colorPrimaries = kColorPrimariesDefault;
  hostBuffer->SetProperty(pIOPropColorPrimaries, propTypeInt16, &colorPrimaries, /*p_NumValues=*/1);

  constexpr const int16_t transferFunction = kTransferFunctionDefault;
  hostBuffer->SetProperty(pIOTransferCharacteristics, propTypeInt16, &transferFunction,
                          /*p_NumValues=*/1);

  constexpr const uint8_t isMultiPass = kSinglePass;
  hostBuffer->SetProperty(pIOPropMultiPass, propTypeUInt8, &isMultiPass, /*p_NumValues=*/1);

  width_ = commonProps_.GetWidth();
  height_ = commonProps_.GetHeight();
  frameRateNum_ = commonProps_.GetFrameRateNum();
  frameRateDen_ = commonProps_.GetFrameRateDen();
  pixelFormat_ = toAvPixelFormat(encoderInfo_.videoInfo().pixelFormat);

  const std::string encoderName = std::string(encoderInfo_.encoderName);
  const AVCodec* codec = avcodec_find_encoder_by_name(encoderName.c_str());
  if (codec == nullptr) {
    LogWithContext(logLevelError, "Encoder '{}' not found", encoderName);
    return StatusCode::errNoCodec;
  }

  codecContext_.reset(avcodec_alloc_context3(codec));
  if (codecContext_ == nullptr) {
    LogWithContext(logLevelError, "Could not allocate AVCodecContext");
    return StatusCode::errFail;
  }

  codecContext_->width = static_cast<int>(width_);
  codecContext_->height = static_cast<int>(height_);
  codecContext_->time_base = {.num = static_cast<int>(frameRateDen_),
                              .den = static_cast<int>(frameRateNum_)};
  codecContext_->framerate = {.num = static_cast<int>(frameRateNum_),
                              .den = static_cast<int>(frameRateDen_)};
  codecContext_->thread_count = kThreadCountAuto;
  codecContext_->flags |= AV_CODEC_FLAG_GLOBAL_HEADER;

  video_encoder_backend_->init(codecContext_, {.width = width_, .height = height_}, pixelFormat_);
  video_encoder_backend_->applyOptions(codecContext_, *uiSettingsController_,
                                       encoderInfo_.videoInfo());

  const int ret = avcodec_open2(codecContext_.get(), codec, /*options=*/nullptr);
  if (ret < 0) {
    LogWithContext(logLevelError, "Failed to open encoder context. {}", avMakeErrorString(ret));
    return StatusCode::errNoCodec;
  }

  packet_.reset(av_packet_alloc());
  if (packet_ == nullptr) {
    LogWithContext(logLevelError, "Failed to allocate packet");
    return StatusCode::errAlloc;
  }
  LogWithContext(logLevelInfo,
                 "Encoder {}, Width: {}, Height: {}, FrameRateDen: {}, FrameRateNum: ", encoderName,
                 width_, height_, frameRateDen_, frameRateNum_);

  frame_.reset(av_frame_alloc());
  if (frame_ == nullptr) {
    LogWithContext(logLevelError, "Failed to allocate frame");
    return StatusCode::errAlloc;
  };
  frame_->format = pixelFormat_;
  frame_->width = static_cast<int>(width_);
  frame_->height = static_cast<int>(height_);

  av_image_fill_linesizes(frame_->linesize, pixelFormat_, static_cast<int>(width_));

  if (codecContext_->extradata != nullptr && codecContext_->extradata_size != 0) {
    hostBuffer->SetProperty(pIOPropMagicCookie, propTypeUInt8, codecContext_->extradata,
                            codecContext_->extradata_size);
  }
  const uint32_t fourCC = encoderInfo_.fourCC == kAvc1FourCc ? kAvcCFourCc : 0;
  hostBuffer->SetProperty(pIOPropMagicCookieType, propTypeUInt32, &fourCC, /*p_NumValues=*/1);

  const uint32_t temporal = codecContext_->has_b_frames;
  hostBuffer->SetProperty(pIOPropTemporalReordering, propTypeUInt32, &temporal, /*p_NumValues=*/1);

  return StatusCode::errNone;
}

StatusCode VideoEncoder::sendOutputPacket() {
  auto packetGuard = util::makeScopeExit([this] { av_packet_unref(packet_.get()); });

  HostBufferRef outBuf{/*p_IsPinned=*/false};
  if (!outBuf.IsValid() || !outBuf.Resize(packet_->size)) {
    LogWithContext(logLevelError, "Failed to resize output buffer");
    return StatusCode::errAlloc;
  }

  char* outBufPtr{nullptr};
  size_t outBufSize{0};
  {
    ScopedBufferLock outBufLocked{&outBuf, &outBufPtr, &outBufSize};
    if (!outBufLocked.isLocked()) {
      LogWithContext(logLevelError, "Failed to lock the output buffer");
      return StatusCode::errAlloc;
    }

    if (std::cmp_less(outBufSize, packet_->size)) [[unlikely]] {
      LogWithContext(logLevelError, "Failed to copy output buffer");
      return StatusCode::errAlloc;
    }
    std::memcpy(outBufPtr, packet_->data, packet_->size);
  }

  outBuf.SetProperty(pIOPropPTS, propTypeInt64, &packet_->pts, /*p_NumValues=*/1);
  outBuf.SetProperty(pIOPropDTS, propTypeInt64, &packet_->dts, /*p_NumValues=*/1);
  const uint8_t isKeyFrame = packet_->flags & AV_PKT_FLAG_KEY ? 1 : 0;
  outBuf.SetProperty(pIOPropIsKeyFrame, propTypeUInt8, &isKeyFrame, /*p_NumValues=*/1);

  m_pCallback->SendOutput(&outBuf);
  return StatusCode::errNone;
}

StatusCode VideoEncoder::drainPackets() {
  while (true) {
    const int ret = avcodec_receive_packet(codecContext_.get(), packet_.get());
    if (ret == AVERROR(EAGAIN)) {
      return StatusCode::errMoreData;
    }

    if (ret == AVERROR_EOF) {
      av_packet_unref(packet_.get());
      return StatusCode::errNone;
    }
    if (ret < 0) {
      LogWithContext(logLevelError, "Failed to read encoded data. {}", avMakeErrorString(ret));
      av_packet_unref(packet_.get());
      return StatusCode::errFail;
    }

    const auto status = sendOutputPacket();
    if (status != StatusCode::errNone) {
      return status;
    }
  }
}

StatusCode VideoEncoder::sendFrame(HostBufferRef* hostBuffer) {
  if (hostBuffer == nullptr || !hostBuffer->IsValid()) {
    const int ret = avcodec_send_frame(codecContext_.get(), nullptr);

    if (ret == AVERROR(EAGAIN)) {
      return drainPackets();
    }

    if (ret < 0 && ret != AVERROR_EOF) {
      LogWithContext(logLevelError, "Failed to send flush frame. {}", avMakeErrorString(ret));
      return StatusCode::errFail;
    }
    return StatusCode::errNone;
  }

  char* buffer{nullptr};
  size_t bufSize{0};
  ScopedBufferLock bufferLocked{hostBuffer, &buffer, &bufSize};
  if (!bufferLocked.isLocked()) {
    LogWithContext(logLevelError, "Failed to lock the buffer");
    return StatusCode::errFail;
  }

  if (hostBuffer == nullptr || bufSize == 0) {
    LogWithContext(logLevelError, "No data to encode");
    return StatusCode::errUnsupported;
  }

  util::FrameSize frameSize{};
  if (!hostBuffer->GetUINT32(pIOPropWidth, frameSize.width) ||
      !hostBuffer->GetUINT32(pIOPropHeight, frameSize.height)) {
    LogWithContext(logLevelError, "Width/height not set when encoding the frame");
    return StatusCode::errNoParam;
  }

  const int requiredBufSize =
      av_image_get_buffer_size(pixelFormat_, static_cast<int>(frameSize.width),
                               static_cast<int>(frameSize.height), /*align=*/1);
  if (std::cmp_less(bufSize, requiredBufSize)) {
    LogWithContext(logLevelError, "Failed for required buffer size");
    return StatusCode::errFail;
  }

  const int ret =
      av_image_fill_pointers(frame_->data, pixelFormat_, static_cast<int>(frameSize.height),
                             reinterpret_cast<uint8_t*>(buffer), frame_->linesize);
  if (ret < 0) {
    LogWithContext(logLevelError, "Failed to populate the frame");
    return StatusCode::errFail;
  }

  int64_t pts{};
  if (!hostBuffer->GetINT64(pIOPropPTS, pts)) {
    LogWithContext(logLevelError, "PTS not set when encoding the frame");
    return StatusCode::errNoParam;
  }

  return video_encoder_backend_->sendFrame(codecContext_, frame_.get(), pts);
}

StatusCode VideoEncoder::DoProcess(HostBufferRef* hostBuffer) {
  const StatusCode status = sendFrame(hostBuffer);
  if (status != StatusCode::errNone) {
    return status;
  }
  return drainPackets();
}

void VideoEncoder::DoFlush() {
  const StatusCode status = DoProcess(/*hostBuffer=*/nullptr);
  if (status != StatusCode::errNone) {
    LogWithContext(logLevelError, "Flush failed with status {}", static_cast<int>(status));
  }
}

} // namespace rck
