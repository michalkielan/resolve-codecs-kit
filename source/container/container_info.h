#pragma once

#include <array>
#include <cstdint>
#include <string_view>

#include "common/constants.h"

namespace rck {

/// @brief Description of a custom container format.
struct ContainerInfo {
  /// A unique 16-byte identifier for the container definition.
  std::array<uint8_t, kUuidLength> uuid;
  /// Container name displayed in Resolve.
  std::string_view name;
  /// File extension used when writing this container.
  std::string_view extension;
};

} // namespace rck
