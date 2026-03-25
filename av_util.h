#pragma once

#include <memory>

struct AVFrame;
struct AVPacket;
struct AVCodecContext;

struct AVFrameDeleter {
  void operator()(AVFrame* frame) const noexcept;
};

struct AVPacketDeleter {
  void operator()(AVPacket* packet) const noexcept;
};

struct AVCodecContextDeleter {
  void operator()(AVCodecContext* codecContext) const noexcept;
};

using UniqueAVFrame = std::unique_ptr<AVFrame, AVFrameDeleter>;
using UniqueAVPacket = std::unique_ptr<AVPacket, AVPacketDeleter>;
using UniqueAVCodecContext = std::unique_ptr<AVCodecContext, AVCodecContextDeleter>;
