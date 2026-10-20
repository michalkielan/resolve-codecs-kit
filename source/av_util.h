#pragma once

#include <memory>
#include <string>

struct AVBufferRef;
struct AVCodecContext;
struct AVFrame;
struct AVPacket;

namespace rck {

/// @brief Custom deleter for AVBufferRef used with smart pointers.
struct AVBufferRefDeleter {
  void operator()(AVBufferRef* codecContext) const noexcept;
};

/// @brief Custom deleter for AVCodecContext used with smart pointers.
struct AVCodecContextDeleter {
  void operator()(AVCodecContext* codecContext) const noexcept;
};

/// @brief Custom deleter for AVFrame used with smart pointers.
struct AVFrameDeleter {
  void operator()(AVFrame* frame) const noexcept;
};

/// @brief Custom deleter for AVPacket used with smart pointers.
struct AVPacketDeleter {
  void operator()(AVPacket* packet) const noexcept;
};

using UniqueAVCodecContext = std::unique_ptr<AVCodecContext, AVCodecContextDeleter>;
using UniqueAVFrame = std::unique_ptr<AVFrame, AVFrameDeleter>;
using UniqueAVPacket = std::unique_ptr<AVPacket, AVPacketDeleter>;
using UniqueAVBufferRef = std::unique_ptr<AVBufferRef, AVBufferRefDeleter>;

/// @brief Convert an FFmpeg error code to a human-readable string.
///
/// @param err The FFmpeg error code.
/// @return std::string A string describing the error.
std::string avMakeErrorString(int err);

/// @brief Set FFmpeg log level from the RCK_LOG environment variable.
///        Maps "0"-"5" to FFmpeg log levels. Does nothing if RCK_LOG is not set.
void setAvLogLevel();

} // namespace rck
