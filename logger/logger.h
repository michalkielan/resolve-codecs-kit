#pragma once

#include "common/constants.h"
#include "wrapper/plugin_api.h"

#include <format>
#include <source_location>
#include <string>

inline void LogWithContextImpl(int level,
                               std::string_view message,
                               const std::source_location& loc) {
  std::string_view file = loc.file_name();
  const size_t pos = file.find_last_of("/\\");
  if (pos != std::string_view::npos) {
    file = file.substr(pos + 1);
  }

  std::string finalMessage =
      std::format("{} [{}:{}] {}", kPluginName, file, loc.line(), std::move(message));

  g_Log(level, "%s", finalMessage.c_str());
}

template<typename... Args>
inline void LogWithContext(int level, std::format_string<Args...> fmt, Args&&... args) {
  auto msg = std::format(fmt, std::forward<Args>(args)...);
  LogWithContextImpl(level, std::move(msg), std::source_location::current());
}
