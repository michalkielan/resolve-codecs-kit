// Based on / portions copied from: https://github.com/EdvinNilsson/ffmpeg_encoder_plugin
// Licensed under GPLv3

#pragma once

#include "IOPluginDefs.h"
#include "av_util.h"
#include "encoder_info.h"
#include "host_api.h"
#include "ui_video_settings_controller.h"
#include "wrapper/plugin_api.h"

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavutil/imgutils.h>
}

namespace rck {

class VideoEncoderBackend;

class VideoEncoder : public IPluginCodecRef {
 public:
  VideoEncoder(const EncoderInfo& encoderInfo);
  ~VideoEncoder() = default;

  static StatusCode registerCodecs(HostListRef* codecList, const EncoderInfo& encoderInfo);
  static StatusCode getEncoderSettings(HostPropertyCollectionRef* values,
                                       HostListRef* settingsList,
                                       const EncoderInfo& encoderInfo);

 protected:
  StatusCode DoInit(HostPropertyCollectionRef* properties) override;
  StatusCode DoOpen(HostBufferRef* hostBuffer) override;
  StatusCode DoProcess(HostBufferRef* hostBuffer) override;
  void DoFlush() override;

 private:
  StatusCode sendOutputPacket();
  StatusCode drainPackets();
  StatusCode sendFrame(HostBufferRef* hostBuffer);

  std::unique_ptr<UIVideoSettingsController> uiSettingsController_{nullptr};

  uint32_t height_{};
  uint32_t width_{};
  uint32_t frameRateDen_{};
  uint32_t frameRateNum_{};

  const EncoderInfo& encoderInfo_{};
  HostCodecConfigCommon commonProps_{};

  AVPixelFormat pixelFormat_{};
  UniqueAVCodecContext codecContext_{nullptr};
  UniqueAVPacket packet_{nullptr};
  UniqueAVFrame frame_{nullptr};
  std::unique_ptr<VideoEncoderBackend> video_encoder_backend_;
};

} // namespace rck
