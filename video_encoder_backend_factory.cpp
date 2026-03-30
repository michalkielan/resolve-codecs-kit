
#include "video_encoder_backend_factory.h"

#include "nvenc_encoder_backend.h"
#include "sw_encoder_backend.h"
#include "vaapi_encoder_backend.h"

#include <utility>

std::unique_ptr<VideoEncoderBackend> VideoEncoderBackendFactory::create(
    HardwareAcceleration hwAcceleration) {
  switch (hwAcceleration) {
  case HardwareAcceleration::Vaapi:
    return std::make_unique<VaapiBackend>();
    break;
  case HardwareAcceleration::Nvenc:
    return std::make_unique<NvencBackend>();
    break;
  case HardwareAcceleration::None:
    return std::make_unique<SwBackend>();
    break;
  default:
    std::unreachable();
    break;
  }
}
