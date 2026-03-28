#pragma once

#include "common/constants.h"
#include "wrapper/host_api.h"

#include <format>
#include <source_location>
#include <string>

inline void LogWithContextImpl(int level,
                               std::string_view message,
                               const std::source_location& location) {
  std::string_view fileName = location.file_name();
  const size_t pos = fileName.find_last_of("/\\");
  if (pos != std::string_view::npos) {
    fileName = fileName.substr(pos + 1);
  }

  const std::string finalMessage =
      std::format("{} [{}:{}] {}", kPluginName, fileName, location.line(), std::move(message));

  g_Log(level, "%s", finalMessage.c_str());
}

template<typename... Args>
struct LogWithContext {
  LogWithContext(int level,
                 std::format_string<Args...> fmt,
                 Args&&... args,
                 const std::source_location& location = std::source_location::current()) {
    auto msg = std::format(fmt, std::forward<Args>(args)...);
    LogWithContextImpl(level, std::move(msg), location);
  }
};

template<typename... Args>
LogWithContext(int, std::format_string<Args...>, Args&&...) -> LogWithContext<Args...>;
