#pragma once

#include <span>
#include <stdexcept>

namespace rck::util {

template<typename T>
const T& safe_span_get(std::span<T> data, int idx) {
  if (idx < 0 || idx >= static_cast<int>(data.size())) [[unlikely]] {
    throw std::out_of_range("span index out of range");
  }
  return data[idx];
}

} // namespace rck::util
