#pragma once

#include "containers_info/dummy_container.h"

#include <array>

namespace rck {

/// List of all available plugin containers.
constexpr std::array<const ContainerInfo*, 1> kContainers = {
    &containers::kDummyContainerInfo,
};

} // namespace rck
