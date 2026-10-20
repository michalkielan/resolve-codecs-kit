#pragma once

#include <cstdint>
#include <span>
#include <vector>

namespace rck {

/**
 * @brief Configuration for PCM frame buffer.
 */
struct PcmFrameBufferConfig {
  /// Number of audio channels
  uint32_t numChannels;
  /// Number of samples per channel in one frame
  int frameSize;
};

/**
 * @brief Buffer for accumulating planar PCM audio into fixed-size frames.
 *
 * Collects incoming planar float PCM samples until a full frame is filled.
 *
 * Internal layout:
 *   data_[channel][sample]
 */
class PcmFrameBuffer {
 public:
  /**
   * @brief Initialize buffer with given configuration.
   * @param bufferConfig Number of channels and frame size.
   *
   * Allocates internal storage and resets fill level.
   */
  void init(PcmFrameBufferConfig bufferConfig);

  /**
   * @brief Check if buffer reached full frame.
   * @return true if fill >= frameSize.
   */
  bool isFull() const noexcept;

  /**
   * @brief Add planar PCM samples to the buffer.
   * @param planarPCM Array of pointers, one per channel.
   * @param samples Number of samples per channel.
   *
   * Input layout:
   *   planarPCM[channel][sample]
   *
   * Samples are appended until frame is full. Extra samples are ignored.
   */
  void add(std::span<const float*> planarPCM, size_t samples);

  /// @return Frame size in samples (per channel).
  int getFrameSize() const noexcept;

  /// @return Number of currently filled samples.
  size_t getFill() const noexcept;

  /// @return Number of channels.
  uint32_t getNumChannels() const noexcept;

  /**
   * @brief Copy buffer content to planar float output.
   * @param dst Array of pointers to destination buffers (per channel).
   *
   * Output layout:
   *   dst[channel][sample]
   *
   * Copies exactly frameSize samples per channel.
   * Caller must ensure dst buffers are large enough.
   */
  void fillFrame(float* const* dst) const noexcept;

  /**
   * @brief Copy buffer content to interleaved int16 output.
   * @param dst Pointer to interleaved destination buffer.
   * @param enableDithering enable simple dithering (TPDF)
   *
   * Output layout:
   *   dst[sample * numChannels + channel]
   *
   * Performs float [-1.0, 1.0] → int16 conversion.
   * Caller must ensure dst buffer has frameSize * numChannels elements.
   */
  void fillFrame(int16_t* dst, bool enableDithering = false) const noexcept;

  /**
   * @brief Pad remaining samples with zeros up to full frame.
   *
   * Does nothing if buffer is empty.
   * Does not reset fill level.
   */
  void padAndFlush() noexcept;

  /**
   * @brief Reset buffer fill level to zero.
   *
   * Does not clear memory.
   */
  void reset() noexcept;

 private:
  /// PCM buffer: data_[channel][sample]
  std::vector<std::vector<float>> data_;

  /// Number of samples per channel in one frame
  int frameSize_{0};

  /// Number of audio channels
  uint32_t numChannels_{0};

  /// Current number of valid samples per channel (0 <= fill_ <= frameSize_)
  size_t fill_{0};
};

} // namespace rck
