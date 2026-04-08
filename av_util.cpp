#include "av_util.h"

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavutil/buffer.h>
}

#include <array>
#include <cstdlib>
#include <unordered_map>

namespace rck {

void AVBufferRefDeleter::operator()(AVBufferRef* bufferRef) const noexcept {
  av_buffer_unref(&bufferRef);
}

void AVCodecContextDeleter::operator()(AVCodecContext* codecContext) const noexcept {
  avcodec_free_context(&codecContext);
}

void AVFrameDeleter::operator()(AVFrame* frame) const noexcept {
  av_frame_free(&frame);
}

void AVPacketDeleter::operator()(AVPacket* packet) const noexcept {
  av_packet_free(&packet);
}

std::string avMakeErrorString(int err) {
  std::array<char, AV_ERROR_MAX_STRING_SIZE> buf{};
  av_make_error_string(buf.data(), buf.size(), err);
  return std::string(buf.data());
}

void setAvLogLevel() {
  const char* level = std::getenv("RCK_LOG");
  if (level == nullptr) {
    return;
  }

  static const std::unordered_map<std::string_view, int> levels = {
      {"0", AV_LOG_QUIET}, {"1", AV_LOG_ERROR},   {"2", AV_LOG_WARNING},
      {"3", AV_LOG_INFO},  {"4", AV_LOG_VERBOSE}, {"5", AV_LOG_DEBUG},
  };

  const auto it = levels.find(level);
  if (it != levels.end()) {
    av_log_set_level(it->second);
  }
}

} // namespace rck
