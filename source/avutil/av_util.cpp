#include "av_util.h"

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavutil/buffer.h>
#include <libavutil/log.h>
}

#include <array>
#include <cstdlib>
#include <cstring>
#include <unordered_map>

#include "logger/logger.h"

namespace {
constexpr const std::size_t kLogMessageBufferSize{2048};
}

namespace rck {

static void ffmpegLogCallback(void* context, int level, const char* format, va_list args) {
  std::array<char, kLogMessageBufferSize> message{};
  int printPrefix = 1;
  av_log_format_line2(context, level, format, args, message.data(), message.size(), &printPrefix);

  if (auto* const end = std::strpbrk(message.data(), "\r\n"); end != nullptr) {
    *end = '\0';
  }
  if (message[0] == '\0') {
    return;
  }

  const int avLevel = level & 0xFF; // Strips higher bits before comparing the severity
  int hostLevel = IOPlugin::logLevelInfo;
  switch (avLevel) {
  case AV_LOG_PANIC:
  case AV_LOG_FATAL:
  case AV_LOG_ERROR:
    hostLevel = IOPlugin::logLevelError;
    break;
  case AV_LOG_WARNING:
    hostLevel = IOPlugin::logLevelWarn;
    break;
  case AV_LOG_QUIET:
    return;
  case AV_LOG_INFO:
  case AV_LOG_VERBOSE:
  case AV_LOG_DEBUG:
  case AV_LOG_TRACE:
  default:
    hostLevel = IOPlugin::logLevelInfo;
    break;
  }
  LogWithContext(hostLevel, "{}", message.data());
}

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
  return std::string{buf.data()};
}

void setAvLogLevel() {
  av_log_set_callback(ffmpegLogCallback);

  const char* level = std::getenv("RCK_LOG");
  if (level == nullptr) {
    return;
  }

  static const std::unordered_map<std::string_view, int> levels = {
      {"0", AV_LOG_QUIET}, {"1", AV_LOG_ERROR},   {"2", AV_LOG_WARNING},
      {"3", AV_LOG_INFO},  {"4", AV_LOG_VERBOSE}, {"5", AV_LOG_DEBUG},
  };

  const auto levelIt = levels.find(level);
  if (levelIt != levels.end()) {
    av_log_set_level(levelIt->second);
  }
}

} // namespace rck
