#pragma once

#include <cstdint>
#include <span>
#include <stdexcept>
#include <string>

namespace rck::util {

/// @brief Safely access an element in a std::span by index.
///
/// @tparam T Type of elements in the span.
/// @param data The span to access.
/// @param idx Index of the element to retrieve.
/// @return const T& Reference to the element at the given index.
/// @throws std::out_of_range if idx is out of bounds.
template<typename T>
const T& safe_span_get(std::span<T> data, int idx) {
  if (idx < 0 || idx >= static_cast<int>(data.size())) [[unlikely]] {
    throw std::out_of_range("span index out of range");
  }
  return data[idx];
}

/// @brief Converts UUID bytes to a hexadecimal string.
///
/// @param uuid The UUID bytes to convert.
/// @return std::string A string with two hexadecimal characters per byte.
std::string uuidToHex(std::span<const uint8_t> uuid);

/// Defines the frame dimensions.
struct FrameSize {
  /// Frame width in pixels.
  uint32_t width;

  /// Frame height in pixels.
  uint32_t height;
};

} // namespace rck::util
