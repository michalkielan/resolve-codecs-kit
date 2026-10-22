#pragma once

#include "IOPluginDefs.h"
#include <span>
#include <string>
#include <string_view>

/// @brief Creates a null-separated string from a list of container names.
///
/// @param Span of container name strings.
/// @return Null-separated string of supported container names.
std::string makeSupportedContainersString(std::span<const std::string_view> containers);

/// @brief Convert an StatusCode to a human-readable string.
///
/// @param statusCode The StatusCode code.
/// @return std::string A string describing the error.
std::string statusCodeMakeString(IOPlugin::StatusCode statusCode) noexcept;
