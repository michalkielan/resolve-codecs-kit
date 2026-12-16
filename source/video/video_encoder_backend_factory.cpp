#include "video/video_encoder_backend_factory.h"

#include "logger/logger.h"
#include "video/backends/sw_encoder_backend.h"

#if defined(__APPLE__) && defined(__MACH__) && !defined(__iOS__)
#include "video/backends/vt_encoder_backend.h"
#define VIDEO_TOOLBOX_SUPPORTED
#endif // defined(__APPLE__) && defined(__MACH__) && !defined(__iOS__)

#if defined(__linux__)
#include "video/backends/amf_encoder_backend.h"
#include "video/backends/vaapi_encoder_backend.h"
#define AMF_SUPPORTED
#define VAAPI_SUPPORTED
#endif // defined(__linux__)

#if defined(_WIN32) || defined(__linux__)
#if defined(__x86_64__) || defined(_M_X64) || defined(__i386) || defined(_M_IX86)
#include "video/backends/nvenc_encoder_backend.h"
#define NVENC_SUPPORTED
#endif // defined(__x86_64__) || defined(_M_X64) || defined(__i386) || defined(_M_IX86)
#endif // defined(_WIN32) || defined(__linux__)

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
static constexpr auto kVideoEncoderBackends = std::to_array<VideoEncoderBackendMapping>({
#ifdef AMF_SUPPORTED
    {
        .hwAcceleration = HardwareAcceleration::Amf,
        .creator = +[]() -> std::unique_ptr<VideoEncoderBackend> {
          return std::make_unique<AmfBackend>();
        },
    },
#endif // AMF_SUPPORTED
#ifdef VAAPI_SUPPORTED
    {
        .hwAcceleration = HardwareAcceleration::Vaapi,
        .creator = +[]() -> std::unique_ptr<VideoEncoderBackend> {
          return std::make_unique<VaapiBackend>();
        },
    },
#endif // VAAPI_SUPPORTED
#ifdef VIDEO_TOOLBOX_SUPPORTED
    {
        .hwAcceleration = HardwareAcceleration::VideoToolbox,
        .creator =
            +[]() -> std::unique_ptr<VideoEncoderBackend> { return std::make_unique<VtBackend>(); },
    },
#endif // VIDEO_TOOLBOX_SUPPORTED
#ifdef NVENC_SUPPORTED
    {
        .hwAcceleration = HardwareAcceleration::Nvenc,
        .creator = +[]() -> std::unique_ptr<VideoEncoderBackend> {
          return std::make_unique<NvencBackend>();
        },
    },
#endif // NVENC_SUPPORTED
    {
        .hwAcceleration = HardwareAcceleration::None,
        .creator =
            +[]() -> std::unique_ptr<VideoEncoderBackend> { return std::make_unique<SwBackend>(); },
    },
});

std::unique_ptr<VideoEncoderBackend> VideoEncoderBackendFactory::create(
    HardwareAcceleration hwAcceleration) {
  for (const auto& backend : kVideoEncoderBackends) {
    if (backend.hwAcceleration == hwAcceleration) {
      return backend.creator();
    }
  }

  std::string errorMessage{"Unsupported HardwareAcceleration value"};
  LogWithContext(logLevelError, "{}'", errorMessage);
  throw std::runtime_error(errorMessage);
}

} // namespace rck
