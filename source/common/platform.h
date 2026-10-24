#pragma once

#include <string_view>

namespace rck::utils {

[[nodiscard]] constexpr std::string_view platformInfo() noexcept {
#if defined(__APPLE__)
  return "macOS";
#elif defined(__linux__)
  return "Linux";
#elif defined(_WIN32)
  return "Windows";
#else
  return "Unknown";
#endif
}

[[nodiscard]] constexpr std::string_view architectureInfo() noexcept {
#if defined(__aarch64__) || defined(_M_ARM64)
  return "arm64";
#elif defined(__x86_64__) || defined(_M_X64)
  return "x86_64";
#elif defined(__i386__) || defined(_M_IX86)
  return "x86";
#elif defined(__arm__) || defined(_M_ARM)
  return "arm";
#else
  return "unknown";
#endif
}

} // namespace rck::utils
