#pragma once

#include "video/video_encoder_backend.h"

#include "encoder/encoder_info.h"

#include <memory>

namespace rck {

/// @brief Creates a VideoEncoderBackend instance for a given hardware acceleration type.
///
/// @param hwAcceleration Requested hardware acceleration type.
/// @return std::unique_ptr<VideoEncoderBackend> Created backend instance.
///
/// @throws std::runtime_error if the requested hardware acceleration type
///         is not supported.
struct VideoEncoderBackendFactory {
  static std::unique_ptr<VideoEncoderBackend> create(HardwareAcceleration hwAcceleration);
};

} // namespace rck
