// Based on / portions copied from: https://github.com/Toxblh/davinci-linux-aac-codec
// Licensed under GPLv3

#include "audio/audio_encoder.h"

#include "avutil/av_util.h"
#include "encoder/encoder_info.h"
#include "logger/logger.h"
#include "plugin/plugin_utils.h"
#include "plugin/scoped_buffer_lock.h"
#include "ui/audio_settings_controller.h"

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavutil/channel_layout.h>
#include <libavutil/error.h>
#include <libavutil/mem.h>
#include <libavutil/opt.h>
}

#include <bit>
#include <cstring>
#include <utility>

namespace {
constexpr const float k24BitMax{static_cast<float>(1 << 23)};
constexpr const float kInt16Max{32768.0F};
constexpr const uint32_t kSampleRate44100Hz{44100};
constexpr const uint32_t kSampleRate48000Hz{48000};
constexpr const uint32_t kBitDepth16{16};
constexpr const uint32_t kBitDepth24{24};

constexpr const unsigned int kPcm24BitShift8{8};
constexpr const unsigned int kPcm24BitShift16{16};
constexpr const unsigned int kPcm24BitShift24{24};

constexpr const size_t kBytesPerSample24Bit{3};
} // namespace

namespace rck {

StatusCode AudioEncoder::registerCodecs(HostListRef* codecList, const EncoderInfo& encoderInfo) {
  HostPropertyCollectionRef codecInfo{};
  if (!codecInfo.IsValid()) {
    return StatusCode::errAlloc;
  }

  LogWithContext(logLevelInfo, "Register codec: '{}'", encoderInfo.encoderName);

  codecInfo.SetProperty(pIOPropUUID, propTypeUInt8, encoderInfo.uuid.data(),
                        static_cast<int>(encoderInfo.uuid.size()));

  codecInfo.SetProperty(pIOPropName, propTypeString, encoderInfo.codecName.data(),
                        static_cast<int>(encoderInfo.codecName.size()));

  const uint32_t fourCC = encoderInfo.fourCC;
  codecInfo.SetProperty(pIOPropFourCC, propTypeUInt32, &fourCC, 1);

  constexpr const uint32_t mediaAudioVal = MediaType::mediaAudio;
  codecInfo.SetProperty(pIOPropMediaType, propTypeUInt32, &mediaAudioVal, 1);

  constexpr const uint32_t dirEncodeVal = CodecDirection::dirEncode;
  codecInfo.SetProperty(pIOPropCodecDirection, propTypeUInt32, &dirEncodeVal, 1);

  // Resolve can send PCM data in different formats:
  // - int16 (bitdepth=16, isFloat=0)
  // - int24 (bitdepth=24, isFloat=0)
  // - float32 (bitdepth=32, isFloat=1) - native Resolve internal format,
  //   avoids unnecessary int conversion round-trip
  //
  // To enable float32 input: set pIOPropIsFloat=1 and include 32 in bitDepths.
  // Note: float32 is the only supported float option (no float64).
  const std::vector<uint32_t> bitDepths({kBitDepth16, kBitDepth24});
  codecInfo.SetProperty(pIOPropBitDepth, propTypeUInt32, bitDepths.data(),
                        static_cast<int>(bitDepths.size()));
  codecInfo.SetProperty(pIOPropBitsPerSample, propTypeUInt32, bitDepths.data(),
                        static_cast<int>(bitDepths.size()));

  std::vector<uint32_t> samplingRates({kSampleRate44100Hz, kSampleRate48000Hz});
  codecInfo.SetProperty(pIOPropSamplingRate, propTypeUInt32, samplingRates.data(),
                        static_cast<int>(samplingRates.size()));

  const std::string supportedContainers =
      makeSupportedContainersString(encoderInfo.supportedContainers);
  codecInfo.SetProperty(pIOPropContainerList, propTypeString, supportedContainers.c_str(),
                        static_cast<int>(supportedContainers.size()));

  if (!codecList->Append(&codecInfo)) {
    return StatusCode::errFail;
  }

  return StatusCode::errNone;
}

StatusCode AudioEncoder::getEncoderSettings(HostPropertyCollectionRef* properties,
                                            HostListRef* settingsList,
                                            const EncoderInfo& encoderInfo) {
  UIAudioSettingsController settings{encoderInfo};
  settings.load(properties);
  return settings.render(settingsList);
}

AudioEncoder::AudioEncoder(const EncoderInfo& encoderInfo) : encoderInfo_{encoderInfo} {}

StatusCode AudioEncoder::DoInit(HostPropertyCollectionRef* properties) {
  static_assert(std::endian::native == std::endian::little,
                "Only little-endian platforms are supported");
  setAvLogLevel();
  LogWithContext(logLevelInfo, "FFmpeg version: {}", av_version_info());
  uint32_t outputBitDepth = 0;
  properties->GetUINT32(pIOPropBitDepth, outputBitDepth);
  if (outputBitDepth != kBitDepth16 && outputBitDepth != kBitDepth24) {
    LogWithContext(logLevelError, "Only 16-bit or 24-bit PCM is supported, got {}", outputBitDepth);
    return StatusCode::errFail;
  }

  uint8_t isFloat = 0;
  properties->GetUINT8(pIOPropIsFloat, isFloat);
  uint32_t samplingRate = 0;
  properties->GetUINT32(pIOPropSamplingRate, samplingRate);
  uint32_t numChannels = 0;
  properties->GetUINT32(pIOPropNumChannels, numChannels);
  uint32_t trackIdx = std::numeric_limits<uint32_t>::max();
  properties->GetUINT32(pIOPropTrackIdx, trackIdx);
  const auto& audioInfo = encoderInfo_.audioInfo();
  int bitRateBps = audioInfo.defaultBitRateBps;
  bool enableAfterburner = false;
  bool enableDithering = false;
  if (uiSettingsController_) {
    const auto& audioEncoderParameters = uiSettingsController_->audioEncoderParameters();
    bitRateBps = audioEncoderParameters.bitrateKbps.value * kBitsPerKilobit;
    if (audioInfo.supportedAfterBurner) {
      enableAfterburner = audioEncoderParameters.afterburner.value;
    }
    if (audioInfo.supportedDithering) {
      enableDithering = audioEncoderParameters.dithering.value;
      LogWithContext(logLevelWarn, "Dithering not supported");
    }
  }

  const std::string encoderName = std::string(encoderInfo_.encoderName);
  const AVCodec* codec = avcodec_find_encoder_by_name(encoderName.c_str());
  if (codec == nullptr) {
    LogWithContext(logLevelError, "Encoder '{}' not found", encoderName);
    return StatusCode::errFail;
  }

  codecContext_.reset(avcodec_alloc_context3(codec));
  if (codecContext_ == nullptr) {
    LogWithContext(logLevelError, "Could not allocate AVCodecContext");
    return StatusCode::errFail;
  }

  codecContext_->bit_rate = bitRateBps;
  switch (audioInfo.sampleFormat) {
  case AudioSampleFormat::FloatPlanar:
    codecContext_->sample_fmt = AV_SAMPLE_FMT_FLTP;
    break;
  case AudioSampleFormat::Int16Interleaved:
    codecContext_->sample_fmt = AV_SAMPLE_FMT_S16;
    break;
  default:
    LogWithContext(logLevelError, "Sample format unknown");
    return StatusCode::errFail;
  }

  codecContext_->sample_rate = static_cast<int>(samplingRate);
  av_channel_layout_default(&codecContext_->ch_layout, static_cast<int>(numChannels));
  codecContext_->strict_std_compliance = FF_COMPLIANCE_EXPERIMENTAL;
  if (enableAfterburner) {
    av_opt_set_int(codecContext_.get(), "afterburner", 1, AV_OPT_SEARCH_CHILDREN);
  }
  const int ret = avcodec_open2(codecContext_.get(), codec, nullptr);
  if (ret < 0) {
    LogWithContext(logLevelError, "Could not open '{}' encoder, return code: {}", encoderName,
                   avMakeErrorString(ret));
    return StatusCode::errFail;
  }

  packet_.reset(av_packet_alloc());
  pts_ = 0;
  LogWithContext(logLevelInfo,
                 "Encoder {}, Init Bit Depth: {}, isFloat: {}, Sampling Rate: {}, Num Channels: "
                 "{}, Track Index: {}",
                 encoderName, outputBitDepth, isFloat, samplingRate, numChannels, trackIdx);
  outputBitDepth_ = outputBitDepth;
  pcmFrameBuffer_.init({.numChannels = numChannels, .frameSize = codecContext_->frame_size});
  return StatusCode::errNone;
}

void AudioEncoder::DoFlush() {
  const StatusCode ret = DoProcess(nullptr);
  if (ret != StatusCode::errNone) {
    LogWithContext(logLevelError, "Flush failed with status {}", statusCodeMakeString(ret));
  }
}

StatusCode AudioEncoder::DoOpen(HostBufferRef* hostBuffer) {
  uiSettingsController_ = std::make_unique<UIAudioSettingsController>(encoderInfo_);
  uiSettingsController_->load(hostBuffer);

  const auto bitrateKbpsSetting = uiSettingsController_->audioEncoderParameters().bitrateKbps.value;
  if (bitrateKbpsSetting > 0) {
    const uint64_t bitRateBps = static_cast<uint64_t>(bitrateKbpsSetting) * kBitsPerKilobit;
    const StatusCode ret =
        hostBuffer->SetProperty(pIOPropBitRate, propTypeUInt32, &bitRateBps, /*p_NumValues=*/1);
    if (ret != StatusCode::errNone) {
      return ret;
    }
  }

  uint32_t bitDepth = 0;
  hostBuffer->GetUINT32(pIOPropBitDepth, bitDepth);
  uint8_t isFloat = 0;
  hostBuffer->GetUINT8(pIOPropIsFloat, isFloat);
  uint32_t samplingRate = 0;
  hostBuffer->GetUINT32(pIOPropSamplingRate, samplingRate);
  uint32_t numChannels = 0;
  hostBuffer->GetUINT32(pIOPropNumChannels, numChannels);
  uint32_t trackIdx = std::numeric_limits<uint32_t>::max();
  hostBuffer->GetUINT32(pIOPropTrackIdx, trackIdx);
  LogWithContext(logLevelInfo,
                 "DoOpen params: bitDepth={}, isFloat={}, samplingRate={}, "
                 "numChannels={}, trackIdx={}, bitrate={} Kbps",
                 bitDepth, isFloat, samplingRate, numChannels, trackIdx,
                 uiSettingsController_->audioEncoderParameters().bitrateKbps.value);

  if (codecContext_ != nullptr && codecContext_->extradata != nullptr &&
      codecContext_->extradata_size > 0) {
    const std::vector<uint8_t> cookie(codecContext_->extradata,
                                      codecContext_->extradata + codecContext_->extradata_size);
    hostBuffer->SetProperty(pIOPropMagicCookie, propTypeUInt8, cookie.data(),
                            static_cast<int>(cookie.size()));
    uint32_t fourCC = 0;
    hostBuffer->SetProperty(pIOPropMagicCookieType, propTypeUInt32, &fourCC, 1);
  }

  return StatusCode::errNone;
}

StatusCode AudioEncoder::DoProcess(HostBufferRef* hostBuffer) {
  if (codecContext_ == nullptr) {
    return StatusCode::errFail;
  }

  uint32_t inputBitDepth = 0;
  if (hostBuffer != nullptr && !hostBuffer->GetUINT32(pIOPropBitDepth, inputBitDepth)) {
    inputBitDepth = outputBitDepth_;
  }
  if (inputBitDepth != kBitDepth16 && inputBitDepth != kBitDepth24) {
    inputBitDepth = outputBitDepth_;
  }
  if (hostBuffer != nullptr) {
    char* pBuf = nullptr;
    size_t bufSize = 0;
    ScopedBufferLock hostBufferLock{hostBuffer, &pBuf, &bufSize};
    if (!hostBufferLock.isLocked() || bufSize == 0) {
      return StatusCode::errNone;
    }
    const uint32_t numChannels = pcmFrameBuffer_.getNumChannels();
    const uint32_t bytesPerSample = (inputBitDepth == kBitDepth16) ? 2 : 3;
    const size_t totalSamples = bufSize / (static_cast<size_t>(numChannels) * bytesPerSample);
    std::vector<std::vector<float>> planarPCM(numChannels, std::vector<float>(totalSamples, 0.0F));
    if (inputBitDepth == kBitDepth16) {
      auto* src = reinterpret_cast<int16_t*>(pBuf);
      for (int sample = 0; std::cmp_less(sample, totalSamples); ++sample) {
        for (int channel = 0; std::cmp_less(channel, numChannels); ++channel) {
          planarPCM[channel][sample] =
              static_cast<float>(src[(sample * numChannels) + channel]) / kInt16Max;
        }
      }
    } else if (inputBitDepth == kBitDepth24) {
      const auto* src = reinterpret_cast<const unsigned char*>(pBuf);

      for (size_t sampleIdx = 0; std::cmp_less(sampleIdx, totalSamples); ++sampleIdx) {
        for (size_t channel = 0; std::cmp_less(channel, numChannels); ++channel) {
          const size_t idx = ((sampleIdx * numChannels) + channel) * kBytesPerSample24Bit;

          // PCM 24-bit little-endian, signed.
          int32_t pcmSample = (static_cast<int32_t>(src[idx + 2]) << kPcm24BitShift24) |
                              (static_cast<int32_t>(src[idx + 1]) << kPcm24BitShift16) |
                              (static_cast<int32_t>(src[idx]) << kPcm24BitShift8);

          pcmSample >>= kPcm24BitShift8;
          planarPCM[channel][sampleIdx] = static_cast<float>(pcmSample) / k24BitMax;
        }
      }
    }

    size_t sampleIdx = 0;
    while (sampleIdx < totalSamples) {
      const size_t chunk = std::min(pcmFrameBuffer_.getFrameSize() - pcmFrameBuffer_.getFill(),
                                    totalSamples - sampleIdx);
      std::vector<const float*> chunkPtrs(numChannels);
      for (int channel = 0; std::cmp_less(channel, numChannels); ++channel) {
        chunkPtrs[channel] = &planarPCM[channel][sampleIdx];
      }
      pcmFrameBuffer_.add(chunkPtrs, chunk);
      if (pcmFrameBuffer_.isFull()) {
        const StatusCode ret = sendFrameAndDrain();
        if (ret != StatusCode::errNone) {
          return ret;
        }

        pcmFrameBuffer_.reset();
      }
      sampleIdx += chunk;
    }
  } else {
    if (pcmFrameBuffer_.getFill() > 0) {
      pcmFrameBuffer_.padAndFlush();
      const StatusCode ret = sendFrameAndDrain();
      if (ret != StatusCode::errNone) {
        return ret;
      }

      pcmFrameBuffer_.reset();
    }
    const int ret = avcodec_send_frame(codecContext_.get(), nullptr);
    if (ret < 0 && ret != AVERROR_EOF) {
      return StatusCode::errFail;
    }

    while (drainEncoder() >= 0) {
    }
  }
  return StatusCode::errNone;
}

StatusCode AudioEncoder::sendFrameAndDrain() {
  auto frame = makeFrame();
  frame->pts = pts_;
  pts_ += static_cast<int64_t>(pcmFrameBuffer_.getFrameSize());
  const int ret = avcodec_send_frame(codecContext_.get(), frame.get());
  if (ret < 0) {
    LogWithContext(logLevelError, "Failed to send frame, error: {}", avMakeErrorString(ret));
    return StatusCode::errFail;
  }

  while (drainEncoder() >= 0) {
  }
  return StatusCode::errNone;
}

void AudioEncoder::setPacketPropertes(HostBufferRef& outBuf) const noexcept {
  outBuf.SetProperty(pIOPropBitDepth, propTypeUInt32, &outputBitDepth_, /*p_NumValues=*/1);
  const auto sampleRate = static_cast<uint32_t>(codecContext_->sample_rate);
  outBuf.SetProperty(pIOPropSamplingRate, propTypeUInt32, &sampleRate, /*p_NumValues=*/1);
  const uint32_t numChannels = codecContext_->ch_layout.nb_channels;
  outBuf.SetProperty(pIOPropNumChannels, propTypeUInt32, &numChannels, /*p_NumValues=*/1);
  constexpr const uint8_t isKeyFrame = 0;
  outBuf.SetProperty(pIOPropIsKeyFrame, propTypeUInt8, &isKeyFrame, /*p_NumValues=*/1);
  const int64_t packetPts = packet_->pts;
  outBuf.SetProperty(pIOPropPTS, propTypeInt64, &packetPts, /*p_NumValues=*/1);
  const int64_t packetDuration = packet_->duration;
  outBuf.SetProperty(pIOPropDuration, propTypeInt64, &packetDuration, /*p_NumValues=*/1);
}

int AudioEncoder::drainEncoder() {
  const int ret = avcodec_receive_packet(codecContext_.get(), packet_.get());
  if (ret == AVERROR(EAGAIN) || ret == AVERROR_EOF) {
    return ret;
  }

  if (ret < 0) {
    LogWithContext(logLevelError, "Failed to receive packet, error: {}", avMakeErrorString(ret));
    return ret;
  }

  HostBufferRef outBuf{};
  outBuf.Resize(packet_->size);
  char* outData = nullptr;
  size_t outSize = 0;
  ScopedBufferLock outBufLock{&outBuf, &outData, &outSize};
  if (outBufLock.isLocked() && std::cmp_greater_equal(outSize, packet_->size)) {
    std::memcpy(outData, packet_->data, packet_->size);
    outBufLock.unlock();
    setPacketPropertes(outBuf);
    IPluginCodecRef::DoProcess(&outBuf);
  }
  av_packet_unref(packet_.get());
  return ret;
}

void AudioEncoder::fillFrame(UniqueAVFrame& frame) const noexcept {
  switch (encoderInfo_.audioInfo().sampleFormat) {
  case AudioSampleFormat::FloatPlanar: {
    auto* dst = reinterpret_cast<float**>(frame->extended_data);
    pcmFrameBuffer_.fillFrame(dst);
  } break;
  case AudioSampleFormat::Int16Interleaved: {
    auto* dst = reinterpret_cast<int16_t*>(frame->data[0]);
    pcmFrameBuffer_.fillFrame(dst);
  } break;
  default:
    LogWithContext(logLevelError, "Encoder type: unknown, buffer may be empty");
    break;
  }
}

UniqueAVFrame AudioEncoder::makeFrame() const {
  UniqueAVFrame frame{av_frame_alloc()};
  frame->format = codecContext_->sample_fmt;
  frame->nb_samples = pcmFrameBuffer_.getFrameSize();
  av_channel_layout_copy(&frame->ch_layout, &codecContext_->ch_layout);
  const int ret = av_frame_get_buffer(frame.get(), 0);
  if (ret < 0) {
    LogWithContext(logLevelError, "Failed to allocate frame buffer, {}", avMakeErrorString(ret));
    return {};
  }

  fillFrame(frame);
  return frame;
}

} // namespace rck
