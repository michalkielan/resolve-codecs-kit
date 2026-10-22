#include "plugin/plugin_utils.h"

#include <string>

using namespace IOPlugin;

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

std::string statusCodeMakeString(StatusCode statusCode) noexcept {
  switch (statusCode) {
  case StatusCode::errNone:
    return "errNone";
  case StatusCode::errMoreData:
    return "errMoreData";
  case StatusCode::errFail:
    return "errFail";
  case StatusCode::errVersion:
    return "errVersion";
  case StatusCode::errInvalidParam:
    return "errInvalidParam";
  case StatusCode::errAlloc:
    return "errAlloc";
  case StatusCode::errNoCodec:
    return "errNoCodec";
  case StatusCode::errNoParam:
    return "errNoParam";
  case StatusCode::errUnsupported:
    return "errUnsupported";
  case StatusCode::errInvalidOperation:
    return "errInvalidOperation";
  default:
    return "Unknown";
  }
}
