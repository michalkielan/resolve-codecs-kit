#pragma once

#include <string>

namespace rck {

/// Associates a UI property identifier with a typed encoder setting.
template<typename T>
struct UIEncoderParameter {
  /// Host property identifier for the setting.
  std::string id;
  /// Current setting value.
  T value{};
};

} // namespace rck
