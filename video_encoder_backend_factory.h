#pragma once

#include "video_encoder_backend.h"

#include "encoder_info.h"

struct VideoEncoderBackendFactory {
  static std::unique_ptr<VideoEncoderBackend> create(HardwareAcceleration hwAcceleration);
};
