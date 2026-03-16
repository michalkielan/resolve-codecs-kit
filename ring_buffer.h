#pragma once

#include <cstdint>
#include <span>
#include <vector>

struct RingBufferConfig {
  uint32_t numChannels;
  int frameSize;
};

class RingBufferPlanarPCM {
 public:
  void init(RingBufferConfig bufferConfig);
  bool isFull() const;
  void add(std::span<const float*> planarPCM, size_t samples);
  int getFrameSize() const;
  size_t getFill() const;
  uint32_t getNumChannels() const;
  void fillFrame(float** dst) const; // fill planar
  void fillFrame(int16_t* dst) const; // fill interleaved
  void padAndFlush();
  void reset();

 private:
  // PCM Ringbuffer[channel][sample] (float planar)
  std::vector<std::vector<float>> data_;
  int frameSize_{0};
  uint32_t numChannels_{0};
  size_t fill_{0};
};
