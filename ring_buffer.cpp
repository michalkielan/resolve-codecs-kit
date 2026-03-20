#include "ring_buffer.h"

#include <algorithm>
#include <cmath>
#include <cstring>

static constexpr float kInt16Scale = 32767.0f;

void RingBufferPlanarPCM::init(RingBufferConfig bufferConfig) {
  frameSize_ = bufferConfig.frameSize;
  numChannels_ = bufferConfig.numChannels;
  data_.clear();
  data_.resize(numChannels_);
  for (size_t ch = 0; ch < numChannels_; ++ch) {
    data_[ch].resize(frameSize_, 0.0f);
  }
  fill_ = 0;
}

bool RingBufferPlanarPCM::isFull() const {
  return fill_ >= frameSize_;
}

void RingBufferPlanarPCM::add(std::span<const float*> planarPCM, size_t samples) {
  for (size_t i = 0; i < samples; ++i) {
    for (size_t ch = 0; ch < numChannels_; ++ch) {
      if (fill_ < frameSize_)
        data_[ch][fill_] = planarPCM[ch][i];
    }
    fill_++;
  }
}

int RingBufferPlanarPCM::getFrameSize() const {
  return frameSize_;
}

size_t RingBufferPlanarPCM::getFill() const {
  return fill_;
}

uint32_t RingBufferPlanarPCM::getNumChannels() const {
  return numChannels_;
}

void RingBufferPlanarPCM::fillFrame(float** dst) const {
  for (size_t ch = 0; ch < numChannels_; ++ch) {
    memcpy(dst[ch], data_[ch].data(), frameSize_ * sizeof(float));
  }
}

void RingBufferPlanarPCM::fillFrame(int16_t* dst) const {
  for (int i = 0; i < frameSize_; ++i) {
    for (int ch = 0; ch < numChannels_; ++ch) {
      float sample = data_[ch][i];
      sample = std::clamp(sample, -1.0f, 1.0f);
      dst[i * numChannels_ + ch] = static_cast<int16_t>(std::lrint(sample * kInt16Scale));
    }
  }
}

void RingBufferPlanarPCM::padAndFlush() {
  if (fill_ == 0) {
    return;
  }
  for (size_t ch = 0; ch < numChannels_; ++ch) {
    for (size_t i = fill_; i < frameSize_; ++i) {
      data_[ch][i] = 0.0f;
    }
  }
}

void RingBufferPlanarPCM::reset() {
  fill_ = 0;
}
