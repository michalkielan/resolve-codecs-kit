#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <variant>

#include "common/constants.h"

namespace rck {

/// Type of audio sample format.
enum class AudioSampleFormat : uint8_t {
  /// Planar format.
  FloatPlanar,
  /// Interleaved format.
  Int16Interleaved,
};

/// Type of pixel format.
enum class PixelFormat : uint8_t {
  /// Planar YUV 4:2:0.
  Yuv420P,
  /// Semi-planar YUV 4:2:0 (Y + interleaved UV).
  Nv12,
  /// 10 bit Planar YUV 4:2:0.
  P010,
  /// Packed RGB 8:8:8.
  Rgb24,
  /// Packed RGBA 8:8:8:8.
  Rgba32,
};

/// Type of video encoder codec.
enum class VidoeEncoderCodecType : uint8_t {
  /// LibX264 H.264 encoder.
  X264,
  /// Unknown or unsupported codec.
  Unknown,
};

/// FourCC code for AVC (H.264) video stream ('avc1').
constexpr const uint32_t kAvc1FourCc{'avc1'};

/// FourCC code for AVC configuration box ('avcC').
constexpr const uint32_t kAvcCFourCc{'avcC'};

/// FourCC code for AV1 video stream ('av01').
constexpr const uint32_t kAv01FourCc{'av01'};

/// @brief Encoding quality control modes (bit flags).
///
/// - CQP: Constant quantizer (fixed quality, variable bitrate)
/// - CRF: Perceptual quality target
/// - VBR: Variable bitrate target
enum class QualityMode : uint8_t {
  /// Unknown
  Unknown = 0,
  /// Constant quantizer
  CQP = 1 << 0,
  /// Constant rate factor
  CRF = 1 << 1,
  /// Variable bitrate
  VBR = 1 << 2,
};

/// Hardware acceleration backend used for encoding.
enum class HardwareAcceleration : uint8_t {
  /// Software encoding, no hardware acceleration
  None,
  /// NVENC hardware acceleration (Nvidia)
  Nvenc,
  /// VA-API hardware acceleration (Intel/AMD on Linux)
  Vaapi,
  /// VideoToolbox hardware acceleration (Macos)
  VideoToolbox,
  /// AMF hardware acceleration (AMD on Linux)
  Amf,
};

/// Defines a value range with an optional default value.
template<typename T>
struct ValueRange {
  /// Minimum allowed value.
  T min{};
  /// Maximum allowed value.
  T max{};
  /// Optional default value.
  std::optional<T> defaultValue{};
};

/// Extra parameters specific to a video encoder.
struct VideoEncoderExtra {
  /// Hardware acceleration backend to use for this encoder.
  HardwareAcceleration hwAcceleration{};
  /// Pixel format used by the encoder.
  PixelFormat pixelFormat{};
  /// Horizontal chroma subsampling factor.
  uint8_t hSubsampling{};
  /// Vertical chroma subsampling factor.
  uint8_t vSubsampling{};
  /// Bitmask of supported quality modes (e.g. CQP | VBR).
  int32_t qualityModes{};
  /// QP range.
  ValueRange<uint8_t> qp;
  /// Preset values passed to the encoder.
  std::span<const std::string_view> presets{};
  /// Optional display labels aligned with presets.
  std::span<const std::string_view> presetLabels{};
  /// Index of the default preset within the presets span.
  int defaultPreset{};
  /// Bit depth.
  uint32_t bitDepth{};
  /// Whether spatial adaptive quantization can be configured.
  bool supportsSpatialAq{};
  /// Whether temporal adaptive quantization can be configured.
  bool supportsTemporalAq{};
  /// FFmpeg multipass modes supported by this encoder.
  std::span<const std::string_view> multipassModes{};
  /// Optional display labels aligned with the multipass modes.
  std::span<const std::string_view> multipassLabels{};
  /// Index of the default multipass mode.
  int defaultMultipass{};
  /// AQ modes supported by this encoder.
  std::span<const std::string_view> aqModes{};
  /// Optional display labels aligned with the AQ modes.
  std::span<const std::string_view> aqModeLabels{};
  /// Index of the default AQ mode.
  int defaultAqMode{};
  /// Tune modes supported by this encoder.
  std::span<const std::string_view> tuneModes{};
  /// Index of the default tune mode.
  int defaultTuneMode{};
  /// Lookahead frame range.
  ValueRange<uint8_t> lookaheadRange{};
  /// Keyframe interval range in frames.
  ValueRange<uint16_t> keyframeIntervalRange{};
};

struct AudioEncoderExtra {
  /// Default audio bitrate in bits per second.
  int defaultBitRateBps;
  /// Sample format.
  AudioSampleFormat sampleFormat;
  /// Codec supports afterburner
  bool supportedAfterBurner;
  /// Codec supports dithering
  bool supportedDithering;
};

/// @brief Description of a custom codec format.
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

/// Returns uint8_t from QualityMode enum.
constexpr uint8_t asInt(const QualityMode mode) noexcept {
  return static_cast<uint8_t>(mode);
}

/// Returns string_view from QualityMode enum.
constexpr std::string_view asString(QualityMode mode) noexcept {
  switch (mode) {
  case QualityMode::CQP:
    return "CQP";
  case QualityMode::CRF:
    return "CRF";
  case QualityMode::VBR:
    return "VBR";
  default:
    return "Unknown";
  }
}

} // namespace rck
