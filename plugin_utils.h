#pragma once

#include <span>
#include <string_view>

/// @brief Creates a null-separated string from a list of container names.
/// @param Span of container name strings.
/// @return Null-separated string of supported container names.
std::string makeSupportedContainersString(std::span<const std::string_view> containers);
