#pragma once

#include <array>
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <variant>

#include "common/constants.h"

/// @brief Type of audio sample format.
enum class AudioSampleFormat {
  /// Planar format.
  FloatPlanar,

  /// Interleaved format.
  Int16Interleaved
};

/// @brief Type of audio encoder codec.
enum class AudioEncoderCodecType {
  /// Native AAC encoder
  Aac,

  /// Fraunhofer FDK AAC encoder
  FdkAac,

  /// AudioToolbox AAC encoder
  AacAt,

  /// Unknown or unsupported codec
  Unknown
};

/// @brief Type of video encoder codec.
enum class VidoeEncoderCodecType {
  /// libx264 H.264 encoder
  X264,

  /// Unknown or unsupported codec
  Unknown
};

constexpr const uint32_t kAvc1FourCc{'avc1'};
constexpr const uint32_t kAvcCFourCc{'avcC'};
constexpr const uint32_t kAv01FourCc{'av01'};

/// @brief Hardware acceleration backend used for encoding.
enum class HardwareAcceleration {
  /// Software encoding, no hardware acceleration
  None,

  /// VA-API hardware acceleration (Intel/AMD on Linux)
  Vaapi,

  /// NVENC hardware acceleration (Nvidia)
  Nvenc
};

/// @brief Extra parameters specific to a video encoder.
struct VideoEncoderExtra {
  /// @brief Hardware acceleration backend to use for this encoder.
  HardwareAcceleration hwAcceleration{};

  /// @brief Pixel format used by the encoder (e.g. AV_PIX_FMT_NV12 = 42).
  int pixelFormat{};

  /// @brief Color model used by the encoder (e.g. clrNV12 = 42).
  uint32_t colorModel{};

  /// @brief Horizontal chroma subsampling factor.
  uint8_t hSubsampling{};

  /// @brief Vertical chroma subsampling factor.
  uint8_t vSubsampling{};

  /// @brief Bitmask of supported quality modes (e.g. CQP | VBR).
  int32_t qualityModes{};

  /// @brief QP range: {min, default, max}.
  std::array<uint8_t, 3> qp;

  /// @brief Available encoder presets as index-name pairs.
  std::span<const std::string_view> presets{};

  /// @brief Index of the default preset within the presets span.
  int defaultPreset{};
};

struct AudioEncoderExtra {
  /// Default audio bitrate in bits per second.
  int defaultBitRateBps;

  /// Codec identifier.
  AudioEncoderCodecType audioEncoderCodecType;

  /// Sample format.
  AudioSampleFormat sampleFormat;

  /// Codec supports afterburner
  bool supportedAfterBurner;

  /// Codec supports dithering
  bool supportedDithering;
};

struct EncoderInfo {
  /// A unique 16-byte identifier for encoder definition.
  std::array<uint8_t, kUuidLength> uuid;

  /// The category name shown in the Resolve.
  std::string_view codecGroup;

  /// Codec name displayed in Resolve.
  std::string_view codecName;

  /// A four character codec code.
  uint32_t fourCC;

  /// Exact encooder name passed to ffmpeg.
  std::string_view encoderName;

  /// List of supported containers.
  std::span<const std::string_view> supportedContainers;

  /// Audio or Video parameters.
  std::variant<AudioEncoderExtra, VideoEncoderExtra> extra;

  /// @brief Checks if this encoder handles audio.
  /// @return True if the encoder is an audio encoder.
  bool isAudio() const {
    return std::holds_alternative<AudioEncoderExtra>(extra);
  }

  /// @brief Checks if this encoder handles video.
  /// @return True if the encoder is a video encoder.
  bool isVideo() const {
    return std::holds_alternative<VideoEncoderExtra>(extra);
  }

  /// @brief Returns a reference to the audio-specific encoder data.
  /// @return Reference to AudioEncoderExtra.
  /// @throws std::bad_variant_access if this is not an audio encoder.
  AudioEncoderExtra& audioInfo() {
    return std::get<AudioEncoderExtra>(extra);
  }

  /// @copydoc audio()
  const AudioEncoderExtra& audioInfo() const {
    return std::get<AudioEncoderExtra>(extra);
  }

  /// @brief Returns a reference to the video-specific encoder data.
  /// @return Reference to VideoEncoderExtra.
  /// @throws std::bad_variant_access if this is not a video encoder.
  VideoEncoderExtra& videoInfo() {
    return std::get<VideoEncoderExtra>(extra);
  }

  /// @copydoc video()
  const VideoEncoderExtra& videoInfo() const {
    return std::get<VideoEncoderExtra>(extra);
  }
};
