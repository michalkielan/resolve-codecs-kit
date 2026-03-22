// Based on / portions copied from: https://github.com/Toxblh/davinci-linux-aac-codec
// Licensed under GPLv3

#include "audio_encoder.h"
#include "ui_audio_settings_controller.h"

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavutil/channel_layout.h>
#include <libavutil/error.h>
#include <libavutil/mem.h>
#include <libavutil/opt.h>
}

#include <bit>

static constexpr float k24BitMax = static_cast<float>(1 << 23);
static constexpr float kInt16Max = 32768.0f;
static constexpr int kDefaultBitRate = 128000;

constexpr UIAudioSettingsControllerConfig makeUIAudioSettingsControllerConfig(
    const EncoderInfo& encoderInfo) {
  const UIAudioSettingsControllerConfig config = {
      .prefix = encoderInfo.encoderName,
      .enableAfterBurner =
          encoderInfo.audioInfo().audioEncoderCodecType == AudioEncoderCodecType::FdkAac ? true
                                                                                         : false,
      .enableDithering =
          encoderInfo.audioInfo().audioEncoderCodecType == AudioEncoderCodecType::FdkAac ? true
                                                                                         : false};
  return config;
}

void AVFrameDeleter::operator()(AVFrame* frame) const noexcept {
  av_frame_free(&frame);
}
void AVPacketDeleter::operator()(AVPacket* packet) const noexcept {
  av_packet_free(&packet);
}
void AVCodecContextDeleter::operator()(AVCodecContext* codecContext) const noexcept {
  avcodec_free_context(&codecContext);
}

StatusCode AudioEncoder::registerCodecs(HostListRef* p_pList, const EncoderInfo& encoderInfo) {
  HostPropertyCollectionRef codecInfo;
  if (!codecInfo.IsValid()) {
    return errAlloc;
  }

  codecInfo.SetProperty(pIOPropUUID, propTypeUInt8, encoderInfo.uuid.data(),
                        encoderInfo.uuid.size());

  codecInfo.SetProperty(pIOPropName, propTypeString, encoderInfo.codecName.data(),
                        encoderInfo.codecName.size());

  uint32_t fourCC = encoderInfo.fourCC;
  codecInfo.SetProperty(pIOPropFourCC, propTypeUInt32, &fourCC, 1);

  uint32_t mediaAudioVal = mediaAudio;
  codecInfo.SetProperty(pIOPropMediaType, propTypeUInt32, &mediaAudioVal, 1);

  uint32_t dirEncodeVal = dirEncode;
  codecInfo.SetProperty(pIOPropCodecDirection, propTypeUInt32, &dirEncodeVal, 1);

  // Resolve can send PCM data in different formats:
  // - int16 (bitdepth=16, isFloat=0)
  // - int24 (bitdepth=24, isFloat=0)
  // - float32 (bitdepth=32, isFloat=1) - native Resolve internal format,
  //   avoids unnecessary int conversion round-trip
  //
  // To enable float32 input: set pIOPropIsFloat=1 and include 32 in bitDepths.
  // Note: float32 is the only supported float option (no float64).
  std::vector<uint32_t> bitDepths({16, 24});
  codecInfo.SetProperty(pIOPropBitDepth, propTypeUInt32, bitDepths.data(), bitDepths.size());
  codecInfo.SetProperty(pIOPropBitsPerSample, propTypeUInt32, bitDepths.data(), bitDepths.size());

  std::vector<uint32_t> samplingRates({44100, 48000});
  codecInfo.SetProperty(pIOPropSamplingRate, propTypeUInt32, samplingRates.data(),
                        samplingRates.size());

  std::string supportedContainers;
  for (size_t i = 0; i < encoderInfo.supportedContainers.size(); ++i) {
    supportedContainers.append(encoderInfo.supportedContainers[i]);
    if (i < (encoderInfo.supportedContainers.size() - 1)) {
      supportedContainers.append(1, '\0');
    }
  }

  codecInfo.SetProperty(pIOPropContainerList, propTypeString, supportedContainers.c_str(),
                        supportedContainers.size());

  if (!p_pList->Append(&codecInfo)) {
    return errFail;
  }

  return errNone;
}

StatusCode AudioEncoder::getEncoderSettings(HostPropertyCollectionRef* p_pValues,
                                            HostListRef* p_pSettingsList,
                                            const EncoderInfo& encoderInfo) {
  UIAudioSettingsController settings{makeUIAudioSettingsControllerConfig(encoderInfo)};
  settings.load(p_pValues);

  return settings.render(p_pSettingsList);
}

AudioEncoder::AudioEncoder(const EncoderInfo& encoderInfo) :
  encoderInfo_{encoderInfo},
  audioEncoderCodecType_{encoderInfo.audioInfo().audioEncoderCodecType} {}

StatusCode AudioEncoder::DoInit(HostPropertyCollectionRef* p_pProps) {
  static_assert(std::endian::native == std::endian::little,
                "Only little-endian platforms are supported");
  uint32_t outputBitDepth = 0;
  p_pProps->GetUINT32(pIOPropBitDepth, outputBitDepth);
  if (outputBitDepth != 16 && outputBitDepth != 24) {
    g_Log(logLevelError, "%s: Only 16-bit or 24-bit PCM is supported, got %d", kPluginName.data(),
          outputBitDepth);
    return errFail;
  }
  uint8_t isFloat = 0;
  p_pProps->GetUINT8(pIOPropIsFloat, isFloat);
  uint32_t samplingRate = 0;
  p_pProps->GetUINT32(pIOPropSamplingRate, samplingRate);
  uint32_t numChannels = 0;
  p_pProps->GetUINT32(pIOPropNumChannels, numChannels);
  uint32_t trackIdx = 0xFFFFFFFF;
  p_pProps->GetUINT32(pIOPropTrackIdx, trackIdx);
  int bitRate = kDefaultBitRate;
  bool enableAfterburner = false;
  bool enableDithering = false;
  if (uiSettingsController_) {
    bitRate = uiSettingsController_->getBitrate() * 1000;
    if (audioEncoderCodecType_ == AudioEncoderCodecType::FdkAac) {
      enableAfterburner = uiSettingsController_->getAfterburner();
      enableDithering = uiSettingsController_->getDithering();
    }
  }

  const AVCodec* codec = avcodec_find_encoder_by_name(encoderInfo_.encoderName.data());
  if (!codec) {
    g_Log(logLevelError, "%s: '%s' encoder not found", kPluginName.data(),
          encoderInfo_.encoderName.data());
    return errFail;
  }
  codecContext_.reset(avcodec_alloc_context3(codec));
  if (codecContext_ == nullptr) {
    g_Log(logLevelError, "%s: Could not allocate AVCodecContext", kPluginName.data());
    return errFail;
  }
  codecContext_->bit_rate = bitRate;
  if (audioEncoderCodecType_ == AudioEncoderCodecType::FdkAac ||
      audioEncoderCodecType_ == AudioEncoderCodecType::AacAt) {
    codecContext_->sample_fmt = AV_SAMPLE_FMT_S16;
  } else if (audioEncoderCodecType_ == AudioEncoderCodecType::Aac) {
    codecContext_->sample_fmt = AV_SAMPLE_FMT_FLTP;
  } else {
    g_Log(logLevelError, "%s: Encoder type: unknown", kPluginName.data());
    return errFail;
  }
  codecContext_->sample_rate = samplingRate;
  av_channel_layout_default(&codecContext_->ch_layout, numChannels);
  codecContext_->strict_std_compliance = FF_COMPLIANCE_EXPERIMENTAL;
  if (enableAfterburner) {
    av_opt_set_int(codecContext_.get(), "afterburner", 1, AV_OPT_SEARCH_CHILDREN);
  }
  if (avcodec_open2(codecContext_.get(), codec, nullptr) < 0) {
    g_Log(logLevelError, "%s: Could not open AAC encoder", kPluginName.data());
    return errFail;
  }
  packet_.reset(av_packet_alloc());
  pts_ = 0;
  g_Log(logLevelInfo,
        "%s: Encoder %s, Init Bit Depth: %d, isFloat: %d, Sampling Rate: %d, Num Channels: %d, "
        "Track Index: %d",
        kPluginName.data(), encoderInfo_.encoderName.data(), outputBitDepth, isFloat, samplingRate,
        numChannels, trackIdx);
  outputBitDepth_ = outputBitDepth;
  pcmFrameBuffer_.init({.numChannels = numChannels, .frameSize = codecContext_->frame_size});
  return errNone;
}

void AudioEncoder::DoFlush() {
  if (codecContext_) {
    avcodec_flush_buffers(codecContext_.get());
  }
}

StatusCode AudioEncoder::DoOpen(HostBufferRef* p_pBuff) {
  uiSettingsController_ = std::make_unique<UIAudioSettingsController>(
      makeUIAudioSettingsControllerConfig(encoderInfo_));
  uiSettingsController_->load(p_pBuff);

  if (uiSettingsController_->getBitrate() > 0) {
    const uint64_t bitRate = static_cast<uint64_t>(uiSettingsController_->getBitrate()) * 1000;
    const StatusCode sts = p_pBuff->SetProperty(pIOPropBitRate, propTypeUInt32, &bitRate, 1);
    if (sts != errNone) {
      return sts;
    }
  }

  uint32_t bitDepth = 0;
  p_pBuff->GetUINT32(pIOPropBitDepth, bitDepth);
  uint8_t isFloat = 0;
  p_pBuff->GetUINT8(pIOPropIsFloat, isFloat);
  uint32_t samplingRate = 0;
  p_pBuff->GetUINT32(pIOPropSamplingRate, samplingRate);
  uint32_t numChannels = 0;
  p_pBuff->GetUINT32(pIOPropNumChannels, numChannels);
  uint32_t trackIdx = 0xFFFFFFFF;
  p_pBuff->GetUINT32(pIOPropTrackIdx, trackIdx);
  g_Log(logLevelInfo,
        "%s: DoOpen params: bitDepth=%u, isFloat=%u, samplingRate=%u, "
        "numChannels=%u, trackIdx=%u, bitrate=%d",
        kPluginName.data(), bitDepth, isFloat, samplingRate, numChannels, trackIdx,
        uiSettingsController_->getBitrate());

  if (codecContext_ != nullptr && codecContext_->extradata != nullptr &&
      codecContext_->extradata_size > 0) {
    const std::vector<uint8_t> cookie(codecContext_->extradata,
                                      codecContext_->extradata + codecContext_->extradata_size);
    p_pBuff->SetProperty(pIOPropMagicCookie, propTypeUInt8, cookie.data(), cookie.size());
    uint32_t fourCC = 0;
    p_pBuff->SetProperty(pIOPropMagicCookieType, propTypeUInt32, &fourCC, 1);
  }

  return errNone;
}

StatusCode AudioEncoder::DoProcess(HostBufferRef* p_pBuff) {
  if (!codecContext_) {
    return errFail;
  }
  uint32_t inputBitDepth = 0;
  if (p_pBuff && !p_pBuff->GetUINT32(pIOPropBitDepth, inputBitDepth)) {
    inputBitDepth = outputBitDepth_;
  }
  if (inputBitDepth != 16 && inputBitDepth != 24) {
    inputBitDepth = outputBitDepth_;
  }
  if (p_pBuff != nullptr) {
    char* pBuf = nullptr;
    size_t bufSize = 0;
    if (!p_pBuff->LockBuffer(&pBuf, &bufSize) || bufSize == 0) {
      return errNone;
    }
    const uint32_t numChannels = pcmFrameBuffer_.getNumChannels();
    const uint32_t bytesPerSample = (inputBitDepth == 16) ? 2 : 3;
    const size_t totalSamples = bufSize / (numChannels * bytesPerSample);
    std::vector<std::vector<float>> planarPCM(numChannels, std::vector<float>(totalSamples, 0.0f));
    if (inputBitDepth == 16) {
      auto src = reinterpret_cast<int16_t*>(pBuf);
      for (int i = 0; i < totalSamples; ++i) {
        for (int ch = 0; ch < numChannels; ++ch) {
          planarPCM[ch][i] = src[i * numChannels + ch] / kInt16Max;
        }
      }
    } else if (inputBitDepth == 24) {
      auto src = reinterpret_cast<unsigned char*>(pBuf);
      for (int i = 0; i < totalSamples; ++i) {
        for (int ch = 0; ch < numChannels; ++ch) {
          int idx = (i * numChannels + ch) * 3;
          int32_t sample = (src[idx + 2] << 24) | (src[idx + 1] << 16) | (src[idx] << 8);
          sample >>= 8;
          planarPCM[ch][i] = sample / k24BitMax;
        }
      }
    }
    size_t sampleIdx = 0;
    while (sampleIdx < totalSamples) {
      const int chunk = std::min(pcmFrameBuffer_.getFrameSize() - pcmFrameBuffer_.getFill(),
                                 totalSamples - sampleIdx);
      std::vector<const float*> chunkPtrs(numChannels);
      for (int ch = 0; ch < numChannels; ++ch) {
        chunkPtrs[ch] = &planarPCM[ch][sampleIdx];
      }
      pcmFrameBuffer_.add(chunkPtrs, chunk);
      if (pcmFrameBuffer_.isFull()) {
        const StatusCode ret = sendFrameAndDrain();
        if (ret != errNone) {
          return ret;
        }
        pcmFrameBuffer_.reset();
      }
      sampleIdx += chunk;
    }
    p_pBuff->UnlockBuffer();
  } else {
    if (pcmFrameBuffer_.getFill() > 0) {
      pcmFrameBuffer_.padAndFlush();
      const StatusCode ret = sendFrameAndDrain();
      if (ret != errNone) {
        return ret;
      }
      pcmFrameBuffer_.reset();
    }
    const int ret = avcodec_send_frame(codecContext_.get(), nullptr);
    if (ret < 0 && ret != AVERROR_EOF) {
      return errFail;
    }
    while (drainEncoder() >= 0)
      ;
  }
  return errNone;
}

StatusCode AudioEncoder::sendFrameAndDrain() {
  auto frame = makeFrame();
  frame->pts = pts_;
  pts_ += static_cast<int64_t>(pcmFrameBuffer_.getFrameSize());
  const int ret = avcodec_send_frame(codecContext_.get(), frame.get());
  if (ret < 0) {
    g_Log(logLevelError, "%s: Failed to send frame, error: %d", kPluginName.data(), ret);
    return errFail;
  }
  while (drainEncoder() >= 0)
    ;
  return errNone;
}

void AudioEncoder::setPacketPropertes(HostBufferRef& outBuf) const noexcept {
  outBuf.SetProperty(pIOPropBitDepth, propTypeUInt32, &outputBitDepth_, /*NumValues=*/1);
  const uint32_t sampleRate = static_cast<uint32_t>(codecContext_->sample_rate);
  outBuf.SetProperty(pIOPropSamplingRate, propTypeUInt32, &sampleRate, /*NumValues=*/1);
  uint32_t numChannels = codecContext_->ch_layout.nb_channels;
  outBuf.SetProperty(pIOPropNumChannels, propTypeUInt32, &numChannels, /*NumValues=*/1);
  uint8_t isKey = 0;
  outBuf.SetProperty(pIOPropIsKeyFrame, propTypeUInt8, &isKey, /*NumValues=*/1);
  int64_t pkt_pts = packet_->pts;
  outBuf.SetProperty(pIOPropPTS, propTypeInt64, &pkt_pts, /*NumValues=*/1);
  int64_t pkt_dur = packet_->duration;
  outBuf.SetProperty(pIOPropDuration, propTypeInt64, &pkt_dur, /*NumValues=*/1);
}

int AudioEncoder::drainEncoder() {
  const int ret = avcodec_receive_packet(codecContext_.get(), packet_.get());
  if (ret == AVERROR(EAGAIN) || ret == AVERROR_EOF) {
    return ret;
  }
  if (ret < 0) {
    g_Log(logLevelError, "%s: Failed to receive packet, error: %d", kPluginName.data(), ret);
    return ret;
  }
  HostBufferRef outBuf;
  outBuf.Resize(packet_->size);
  char* outData = nullptr;
  size_t outSize = 0;
  if (outBuf.LockBuffer(&outData, &outSize) && outSize >= static_cast<size_t>(packet_->size)) {
    memcpy(outData, packet_->data, packet_->size);
    outBuf.UnlockBuffer();
    setPacketPropertes(outBuf);
    IPluginCodecRef::DoProcess(&outBuf);
  }
  av_packet_unref(packet_.get());
  return ret;
}

void AudioEncoder::fillFrame(UniqueAVFrame& frame) const noexcept {
  if (audioEncoderCodecType_ == AudioEncoderCodecType::Aac) {
    auto dst = reinterpret_cast<float**>(frame->extended_data);
    pcmFrameBuffer_.fillFrame(dst);
  } else if (audioEncoderCodecType_ == AudioEncoderCodecType::FdkAac ||
             audioEncoderCodecType_ == AudioEncoderCodecType::AacAt) {
    auto dst = reinterpret_cast<int16_t*>(frame->data[0]);
    pcmFrameBuffer_.fillFrame(dst);
  } else {
    g_Log(logLevelError, "%s: Encoder type: unknown, buffer may be empty", kPluginName.data());
  }
}

UniqueAVFrame AudioEncoder::makeFrame() const {
  UniqueAVFrame frame{av_frame_alloc()};
  frame->format = codecContext_->sample_fmt;
  frame->nb_samples = pcmFrameBuffer_.getFrameSize();
  av_channel_layout_copy(&frame->ch_layout, &codecContext_->ch_layout);
  if (av_frame_get_buffer(frame.get(), 0) < 0) {
    g_Log(logLevelError, "%s: Failed to allocate frame buffer", kPluginName.data());
    return {};
  }

  fillFrame(frame);
  return frame;
}
