#include "plugin_utils.h"

#include <string>

std::string makeSupportedContainersString(std::span<const std::string_view> containers) {
  std::string supportedContainers{};
  for (size_t i = 0; i < containers.size(); ++i) {
    supportedContainers.append(containers[i]);
    if (i < containers.size() - 1) {
      supportedContainers.append(1, '\0');
    }
  }
  return supportedContainers;
}
