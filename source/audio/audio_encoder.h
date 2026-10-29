// Based on / portions copied from: https://github.com/Toxblh/davinci-linux-aac-codec
// Licensed under GPLv3

#pragma once

#include "audio/pcm_frame_buffer.h"
#include "avutil/av_util.h"
#include "encoder/encoder_info.h"
#include "wrapper/plugin_api.h"

#include <memory>

namespace {
/// Default output bit depth.
constexpr const uint32_t kDefaultutputBitDepth{16};
} // namespace

namespace rck {

class UIAudioSettingsController;

/// @brief Audio encoder wrapper for FFmpeg codecs.
class AudioEncoder : public IPluginCodecRef {
 public:
  /// @brief Constructs an AudioEncoder with the given encoder.
  ///
  /// @param encoderInfo Encoder configuration and metadata.
  AudioEncoder(const EncoderInfo& encoderInfo);

  /// @brief Default destructor.
  ~AudioEncoder() override = default;

  /// @brief Register available codecs into the host.
  ///
  /// @param codecList Host codec list to append codecs to.
  /// @param encoderInfo Metadata about the encoder.
  /// @return StatusCode Result of the operation.
  static StatusCode registerCodecs(HostListRef* codecList, const EncoderInfo& encoderInfo);

  /// @brief Get encoder settings for a given encoder.
  ///
  /// @param properties Host properties to read settings from.
  /// @param settingsList List to populate with encoder settings.
  /// @param encoderInfo Encoder metadata.
  /// @return StatusCode Result of the operation.
  static StatusCode getEncoderSettings(HostPropertyCollectionRef* properties,
                                       HostListRef* settingsList,
                                       const EncoderInfo& encoderInfo);

 protected:
  /// @brief Flush the encoder. Overrides IPluginCodecRef.
  void DoFlush() override;

  /// @brief Initialize the encoder with host properties. Overrides IPluginCodecRef.
  ///
  /// @param properties Host properties for initialization.
  /// @return StatusCode Result of the operation.
  StatusCode DoInit(HostPropertyCollectionRef* properties) override;

  /// @brief Open the encoder for a host buffer. Overrides IPluginCodecRef.
  ///
  /// @param hostBuffer Host buffer to configure encoder input/output.
  /// @return StatusCode Result of the operation.
  StatusCode DoOpen(HostBufferRef* hostBuffer) override;

  /// @brief Process data through the encoder. Overrides IPluginCodecRef.
  ///
  /// @param hostBuffer Host buffer containing input.
  /// @return StatusCode Result of the operation.
  StatusCode DoProcess(HostBufferRef* hostBuffer) override;

 private:
  /// @brief Send a frame to the encoder and drain packets.
  ///
  /// @return StatusCode Result of sending and draining.
  StatusCode sendFrameAndDrain();

  /// @brief Receive encoded packets from the encoder.
  ///
  /// @return int FFmpeg return code from avcodec_receive_packet.
  int drainEncoder();

  /// @brief Fill an AVFrame with PCM data.
  ///
  /// @param frame Frame to fill with audio samples.
  void fillFrame(UniqueAVFrame& frame) const noexcept;

  /// @brief Allocate and prepare a new AVFrame.
  ///
  /// @return UniqueAVFrame Newly allocated and filled frame.
  UniqueAVFrame makeFrame() const;

  /// @brief Sets encoded packet metadata properties on the output buffer.
  ///
  /// @param outBuf Output buffer to set properties on.
  void setPacketPropertes(HostBufferRef& outBuf) const noexcept;

  /// UI controller for user-configurable audio settings.
  std::unique_ptr<UIAudioSettingsController> uiSettingsController_{nullptr};
  /// Codec context for FFmpeg encoder.
  UniqueAVCodecContext codecContext_{nullptr};
  /// Packet buffer for encoded data.
  UniqueAVPacket packet_{nullptr};
  /// Current timestamp for frames.
  int64_t pts_{0};
  /// Output bit depth (16 or 24).
  uint32_t outputBitDepth_{kDefaultutputBitDepth};
  /// Reference to encoder metadata.
  const EncoderInfo& encoderInfo_;
  /// PCM frame buffer for temporary storage before encoding.
  PcmFrameBuffer pcmFrameBuffer_;
};

} // namespace rck
