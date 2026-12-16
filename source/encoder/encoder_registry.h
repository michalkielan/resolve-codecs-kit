#pragma once

#include "codecs_info/audio/aac.h"
#include "codecs_info/audio/fdk_aac.h"
#include "codecs_info/audio/opus.h"
#include "codecs_info/video/x264.h"
#include "codecs_info/video/x265.h"

#if defined(__x86_64__) || defined(_M_X64)
#include "codecs_info/video/x86_64/h264_nvenc.h"
#include "codecs_info/video/x86_64/h265_nvenc10_bit.h"
#include "codecs_info/video/x86_64/h265_nvenc8_bit.h"
#endif // defined(__x86_64__) || defined(_M_X64)

#if defined(__APPLE__) && defined(__MACH__) && !defined(__iOS__)
#include "codecs_info/audio/macos/aac_at.h"
#include "codecs_info/video/macos/h264_video_toolbox.h"
#include "codecs_info/video/macos/hevc_video_toolbox.h"
#elif defined(__linux__)
#include "codecs_info/video/linux/h264_amf.h"
#include "codecs_info/video/linux/h264_vaapi.h"
#include "codecs_info/video/linux/hevc_amf.h"
#include "codecs_info/video/linux/hevc_vaapi.h"
#endif // defined(__APPLE__) && defined(__MACH__) && !defined(__iOS__)

#include <array>

namespace {

/// @brief Concatenate arrays at compile time
template<typename T, std::size_t N1, std::size_t N2>
constexpr std::array<T, N1 + N2> concatArrays(const std::array<T, N1>& lhs,
                                              const std::array<T, N2>& rhs) {
  std::array<T, N1 + N2> result{};
  for (std::size_t i = 0; i < N1; ++i) {
    result[i] = lhs[i];
  }
  for (std::size_t i = 0; i < N2; ++i) {
    result[N1 + i] = rhs[i];
  }
  return result;
}

/// @brief Software encoders available on all platforms.
constexpr std::array kSoftwareEncoders = {
    &rck::encoders::kOpusInfo,    &rck::encoders::kAacInfo,
#if !defined(ENABLE_GPL)
    &rck::encoders::kFdkAacInfo,
#endif // !defined(ENABLE_GPL)
    &rck::encoders::kLibX264Info, &rck::encoders::kLibX265Info,
};

#if defined(__APPLE__) && defined(__MACH__) && !defined(__iOS__)
static constexpr std::array kPlatformEncoders = {
    &rck::encoders::kAacAtInfo,
    &rck::encoders::kH264VideoToolboxInfo,
    &rck::encoders::kHevcVideoToolboxInfo,
};
#elif defined(__linux__) && (defined(__x86_64__) || defined(_M_X64))
constexpr std::array kPlatformEncoders = {
    &rck::encoders::kH264AmfInfo,       &rck::encoders::kH264NvencInfo,
    &rck::encoders::kH264VaapiInfo,     &rck::encoders::kH265NvencInfo10Bit,
    &rck::encoders::kH265NvencInfo8Bit, &rck::encoders::kHevcAmfInfo,
    &rck::encoders::kHevcVaapiInfo,
};
#elif defined(_WIN32)
#if defined(__x86_64__) || defined(_M_X64)
static constexpr std::array kPlatformEncoders = {
    &rck::encoders::kH264NvencInfo,
    &rck::encoders::kH265NvencInfo10Bit,
    &rck::encoders::kH265NvencInfo8Bit,
};
#else
static constexpr std::array<const rck::EncoderInfo*, 0> kPlatformEncoders = {};
#endif // defined(__x86_64__) || defined(_M_X64)
#else
static constexpr std::array<const rck::EncoderInfo*, 0> kPlatformEncoders = {};
#endif // defined(__APPLE__) && defined(__MACH__) && !defined(__iOS__)

} // namespace

namespace rck {

/// @brief List of all available plugin encoders.
///
/// Contains both hardware and software encoders.
constexpr auto kEncoders = concatArrays(kPlatformEncoders, kSoftwareEncoders);

} // namespace rck
