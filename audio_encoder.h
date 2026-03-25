// Based on / portions copied from: https://github.com/Toxblh/davinci-linux-aac-codec
// Licensed under GPLv3

#pragma once

#include "audio_encoders_registry.h"
#include "av_util.h"
#include "pcm_frame_buffer.h"
#include "wrapper/plugin_api.h"

#include <memory>

class UIAudioSettingsController;

class AudioEncoder : public IPluginCodecRef {
 public:
  AudioEncoder(const EncoderInfo& encoderInfo);
  ~AudioEncoder() = default;

  static StatusCode registerCodecs(HostListRef* p_pList, const EncoderInfo& encoderInfo);
  static StatusCode getEncoderSettings(HostPropertyCollectionRef* p_pValues,
                                       HostListRef* p_pSettingsList,
                                       const EncoderInfo& encoderInfo);

 protected:
  void DoFlush() override;
  StatusCode DoInit(HostPropertyCollectionRef* p_pProps) override;
  StatusCode DoOpen(HostBufferRef* p_pBuff) override;
  StatusCode DoProcess(HostBufferRef* p_pBuff) override;

 private:
  StatusCode sendFrameAndDrain();
  int drainEncoder();
  void fillFrame(UniqueAVFrame& frame) const noexcept;
  UniqueAVFrame makeFrame() const;

  /// @brief Sets encoded packet metadata properties on the output buffer.
  ///
  /// @param outBuf Output buffer to set properties on.
  void setPacketPropertes(HostBufferRef& outBuf) const noexcept;

  std::unique_ptr<UIAudioSettingsController> uiSettingsController_{nullptr};
  UniqueAVCodecContext codecContext_{nullptr};
  UniqueAVPacket packet_{nullptr};
  int64_t pts_{0};
  uint32_t outputBitDepth_{16};
  const EncoderInfo& encoderInfo_;
  const AudioEncoderCodecType audioEncoderCodecType_;
  PcmFrameBuffer pcmFrameBuffer_;
};
