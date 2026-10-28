#include "pcm_frame_buffer.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <random>

namespace rck {

static constexpr const float kInt16Scale{32767.0F};
static constexpr const float kInt16MaxLevels{65536.0F};

static float dither() {
  static thread_local std::mt19937 rng(std::random_device{}());
  static thread_local std::uniform_real_distribution<float> dist{-1.0F, 1.0F};

  return (dist(rng) + dist(rng)) * (1.0F / kInt16MaxLevels);
}

void PcmFrameBuffer::init(PcmFrameBufferConfig bufferConfig) {
  frameSize_ = bufferConfig.frameSize;
  numChannels_ = bufferConfig.numChannels;
  data_.clear();
  data_.resize(numChannels_);
  for (size_t ch = 0; ch < numChannels_; ++ch) {
    data_[ch].resize(frameSize_, 0.0F);
  }
  fill_ = 0;
}

bool PcmFrameBuffer::isFull() const noexcept {
  return fill_ >= frameSize_;
}

void PcmFrameBuffer::add(std::span<const float*> planarPCM, size_t samples) {
  if (fill_ >= frameSize_) {
    return;
  }

  const size_t samplesToCopy = std::min(samples, frameSize_ - fill_);

  for (size_t ch = 0; ch < numChannels_; ++ch) {
    std::memcpy(data_[ch].data() + fill_, planarPCM[ch], samplesToCopy * sizeof(float));
  }

  fill_ += samplesToCopy;
}

int PcmFrameBuffer::getFrameSize() const noexcept {
  return frameSize_;
}

size_t PcmFrameBuffer::getFill() const noexcept {
  return fill_;
}

uint32_t PcmFrameBuffer::getNumChannels() const noexcept {
  return numChannels_;
}

void PcmFrameBuffer::fillFrame(float* const* dst) const noexcept {
  for (size_t ch = 0; ch < numChannels_; ++ch) {
    std::memcpy(dst[ch], data_[ch].data(), frameSize_ * sizeof(float));
  }
}

void PcmFrameBuffer::fillFrame(int16_t* dst, bool enableDithering) const noexcept {
  const auto applyDither = enableDithering ? [](float sample) { return sample + dither(); }
                                           : [](float sample) { return sample; };

  for (int i = 0; i < frameSize_; ++i) {
    for (int ch = 0; ch < numChannels_; ++ch) {
      const float sample{std::clamp(applyDither(data_[ch][i]), -1.0F, 1.0F)};
      dst[(i * numChannels_) + ch] = static_cast<int16_t>(std::lrint(sample * kInt16Scale));
    }
  }
}

void PcmFrameBuffer::padAndFlush() noexcept {
  if (fill_ == 0) {
    return;
  }
  for (size_t ch = 0; ch < numChannels_; ++ch) {
    for (size_t i = fill_; i < frameSize_; ++i) {
      data_[ch][i] = 0.0F;
    }
  }
}

void PcmFrameBuffer::reset() noexcept {
  fill_ = 0;
}

} // namespace rck
