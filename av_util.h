#pragma once

#include <memory>
#include <string>

struct AVBufferRef;
struct AVCodecContext;
struct AVFrame;
struct AVPacket;

namespace rck {

struct AVBufferRefDeleter {
  void operator()(AVBufferRef* codecContext) const noexcept;
};

struct AVCodecContextDeleter {
  void operator()(AVCodecContext* codecContext) const noexcept;
};

struct AVFrameDeleter {
  void operator()(AVFrame* frame) const noexcept;
};

struct AVPacketDeleter {
  void operator()(AVPacket* packet) const noexcept;
};

using UniqueAVCodecContext = std::unique_ptr<AVCodecContext, AVCodecContextDeleter>;
using UniqueAVFrame = std::unique_ptr<AVFrame, AVFrameDeleter>;
using UniqueAVPacket = std::unique_ptr<AVPacket, AVPacketDeleter>;
using UniqueAVBufferRef = std::unique_ptr<AVBufferRef, AVBufferRefDeleter>;

std::string avMakeErrorString(int err);

void setAvLogLevel();

} // namespace rck
