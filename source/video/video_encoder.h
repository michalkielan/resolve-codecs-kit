// Based on / portions copied from: https://github.com/EdvinNilsson/ffmpeg_encoder_plugin
// Licensed under GPLv3

#pragma once

#include "avutil/av_util.h"
#include "encoder/encoder_info.h"
#include "host_api.h"
#include "ui/video_settings_controller.h"
#include "wrapper/plugin_api.h"

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavutil/imgutils.h>
}

namespace rck {

class VideoEncoderBackend;

/// @brief Video encoder wrapper for FFmpeg codecs.
class VideoEncoder : public IPluginCodecRef {
 public:
  /// @brief Constructs an VideoEncoder with the given encoder.
  ///
  /// @param encoderInfo Encoder configuration and metadata.
  VideoEncoder(const EncoderInfo& encoderInfo);

  /// @brief Default destructor.
  ~VideoEncoder() override = default;

  /// @copydoc AudioEncoder::registerCodecs
  static StatusCode registerCodecs(HostListRef* codecList, const EncoderInfo& encoderInfo);

  /// @copydoc AudioEncoder::getEncoderSettings
  static StatusCode getEncoderSettings(HostPropertyCollectionRef* properties,
                                       HostListRef* settingsList,
                                       const EncoderInfo& encoderInfo);

 protected:
  /// @copydoc AudioEncoder::DoInit
  StatusCode DoInit(HostPropertyCollectionRef* properties) override;

  /// @copydoc AudioEncoder::DoOpen
  StatusCode DoOpen(HostBufferRef* hostBuffer) override;

  /// @copydoc AudioEncoder::DoProcess
  StatusCode DoProcess(HostBufferRef* hostBuffer) override;

  /// @copydoc AudioEncoder::DoFlush
  void DoFlush() override;

 private:
  /// @brief Sends the encoded packet to the host output.
  ///
  /// @return Status code of sending.
  StatusCode sendOutputPacket();

  /// @brief Drains all available packets from the encoder.
  ///
  /// @return Status code of the drain operation.
  StatusCode drainPackets();

  /// @brief Sends a frame to the encoder.
  ///
  /// @param hostBuffer Host buffer containing the frame.
  /// @return Status code of sending the frame.
  StatusCode sendFrame(HostBufferRef* hostBuffer);

  /// UI controller for video encoder settings.
  std::unique_ptr<UIVideoSettingsController> uiSettingsController_{nullptr};
  /// Video frame height in pixels.
  uint32_t height_{};
  /// Video frame width in pixels.
  uint32_t width_{};
  /// Frame rate denominator.
  uint32_t frameRateDen_{};
  /// Frame rate numerator.
  uint32_t frameRateNum_{};
  /// Reference to encoder configuration and metadata.
  const EncoderInfo& encoderInfo_;
  /// Common codec configuration properties shared across media types.
  HostCodecConfigCommon commonProps_{};
  /// Pixel format used for encoding (AVPixelFormat from FFmpeg).
  AVPixelFormat pixelFormat_{};
  /// FFmpeg codec context for the encoder.
  UniqueAVCodecContext codecContext_{nullptr};
  /// AVPacket used for storing encoded output data.
  UniqueAVPacket packet_{nullptr};
  /// AVFrame used for storing raw input frames.
  UniqueAVFrame frame_{nullptr};
  /// Backend responsible for platform-specific or hardware-accelerated video encoding.
  std::unique_ptr<VideoEncoderBackend> video_encoder_backend_;
};

} // namespace rck
