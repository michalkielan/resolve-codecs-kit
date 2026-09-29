#include "video_encoder_backend_factory.h"

#include "logger/logger.h"
#include "nvenc_encoder_backend.h"
#include "sw_encoder_backend.h"

#if defined(__APPLE__) && defined(__MACH__) && !defined(__iOS__)
#include "vt_encoder_backend.h"
#define VT_SUPPORTED
#elif defined(__linux__)
#include "vaapi_encoder_backend.h"
#define VAAPI_SUPPORTED
#endif // defined(__APPLE__) && defined(__MACH__) && !defined(__iOS__)

#include <memory>
#include <stdexcept>
#include <string>

namespace rck {

/// @brief Function pointer type used to create VideoEncoderBackend instances.
using VideoEncoderBackendCreator = std::unique_ptr<VideoEncoderBackend> (*)();

/// @brief Mapping between HardwareAcceleration type and backend creator.
struct VideoEncoderBackendMapping {
  /// Hardware acceleration type.
  HardwareAcceleration hwAcceleration;

  /// Function that creates a backend instance.
  VideoEncoderBackendCreator creator;
};

/// @brief Mapping of supported video encoder backends.
///
/// Contains all available video encoder backeds
/// depending on platform support.
static constexpr VideoEncoderBackendMapping kVideoEncoderBackends[] = {
#ifdef VAAPI_SUPPORTED
    {HardwareAcceleration::Vaapi,
     +[]() -> std::unique_ptr<VideoEncoderBackend> { return std::make_unique<VaapiBackend>(); }},
#endif // VAAPI_SUPPORTED
#ifdef VT_SUPPORTED
    {HardwareAcceleration::VideoToolbox,
     +[]() -> std::unique_ptr<VideoEncoderBackend> { return std::make_unique<VtBackend>(); }},
#endif // VT_SUPPORTED
    {HardwareAcceleration::Nvenc,
     +[]() -> std::unique_ptr<VideoEncoderBackend> { return std::make_unique<NvencBackend>(); }},

    {HardwareAcceleration::None,
     +[]() -> std::unique_ptr<VideoEncoderBackend> { return std::make_unique<SwBackend>(); }},
};

std::unique_ptr<VideoEncoderBackend> VideoEncoderBackendFactory::create(
    HardwareAcceleration hwAcceleration) {
  for (const auto& backend : kVideoEncoderBackends) {
    if (backend.hwAcceleration == hwAcceleration) {
      return backend.creator();
    }
  }

  std::string errorMessage{"Unsupported HardwareAcceleration value"};
  LogWithContext(logLevelError, "{}'", errorMessage);
  throw std::runtime_error(std::move(errorMessage));
}

} // namespace rck
