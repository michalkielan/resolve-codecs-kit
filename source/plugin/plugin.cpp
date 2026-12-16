#include "plugin/plugin.h"

#include <algorithm>
#include <cassert>
#include <span>

#include "audio/audio_encoder.h"
#include "common/constants.h"
#include "common/platform.h"
#include "common/util.h"
#include "container/container_registry.h"
#include "container/dummy_container.h"
#include "encoder/encoder_info.h"
#include "encoder/encoder_registry.h"
#include "logger/logger.h"
#include "ui/plugin_version.h"
#include "video/video_encoder.h"
#include "wrapper/host_api.h"

extern "C" {
#include <libavutil/cpu.h>
}

/// @brief Plugin UUID.
static constexpr const std::array<uint8_t, kUuidLength> kPluginUuid = {
    0xf4, 0x31, 0x7f, 0x72, 0x33, 0xe5, 0xd4, 0xeb, 0x24, 0xd2, 0xa9, 0xe5, 0x58, 0x60, 0x62, 0xb5};

/// @brief Finds an encoder matching the given UUID.
///
/// Searches the encoers list and returns a pointer to the
/// matching `EncoderInfo`.
///
/// @param uuid 16-byte encoder identifier (UUID).
/// @return Pointer to EncoderInfo matching the UUID, or nullptr if not found.
const rck::EncoderInfo* findEncoder(const uint8_t* uuid) {
  const auto encoderIt =
      std::ranges::find_if(rck::kEncoders, [uuid](const rck::EncoderInfo* encoderInfo) {
        return std::equal(encoderInfo->uuid.begin(), encoderInfo->uuid.end(), uuid);
      });

  return encoderIt != rck::kEncoders.end() ? *encoderIt : nullptr;
}

/// @brief Finds a container matching the given UUID.
///
/// Searches the containers list and returns a pointer to the
/// matching `ContainerInfo`.
///
/// @param uuid 16-byte container identifier (UUID).
/// @return Pointer to ContainerInfo matching the UUID, or nullptr if not found.
const rck::ContainerInfo* findContainer(const uint8_t* uuid) {
  const auto containerIt =
      std::ranges::find_if(rck::kContainers, [uuid](const rck::ContainerInfo* containerInfo) {
        return std::equal(containerInfo->uuid.begin(), containerInfo->uuid.end(), uuid);
      });

  return containerIt != rck::kContainers.end() ? *containerIt : nullptr;
}

/// @brief Provides plugin metadata to the host.
///
/// Called by Resolve to retrieve identifying information about this plugin,
/// including its UUID and display name.
///
/// @param properties  Output property collection to populate with plugin metadata.
///
/// @return errNone on success, or an error code if setting any property fails.
StatusCode g_HandleGetInfo(HostPropertyCollectionRef* properties) {
  StatusCode ret =
      properties->SetProperty(pIOPropUUID, propTypeUInt8, kPluginUuid.data(), kPluginUuid.size());
  if (ret == StatusCode::errNone) {
    ret = properties->SetProperty(pIOPropName, propTypeString, kPluginName.data(),
                                  kPluginName.size());
  }

  return ret;
}

/// @brief Creates a codec or container instance matching the given UUID.
///
/// Factory function called by Resolve to instantiate a codec or container.
/// The caller takes ownership of the created instance.
///
/// @param uuid         16-byte UUID identifying plugin object to instantiate.
/// @param pluginObj    Output parameter — receives the newly created codec or container instance.
///
/// @return errNone on success, errUnsupported if no codec or container matches the UUID.
StatusCode g_HandleCreateObj(unsigned char* uuid, ObjectRef* pluginObj) {
  const rck::ContainerInfo* containerInfo = findContainer(uuid);
  if (containerInfo != nullptr) {
    *pluginObj = new rck::DummyContainer(*containerInfo);
    LogWithContext(logLevelInfo, "Container '{}' created", containerInfo->name);
    return StatusCode::errNone;
  }

  const rck::EncoderInfo* encoderInfo = findEncoder(uuid);

  if (encoderInfo == nullptr) {
    LogWithContext(logLevelError, "Encoder not found, UUID: {}",
                   rck::util::uuidToHex(std::span{uuid, kUuidLength}));
    return StatusCode::errUnsupported;
  }

  if (encoderInfo->isAudio()) {
    *pluginObj = new rck::AudioEncoder(*encoderInfo);
  } else if (encoderInfo->isVideo()) {
    *pluginObj = new rck::VideoEncoder(*encoderInfo);
  } else [[unlikely]] {
    LogWithContext(logLevelError, "Unsupported encoder '{}'", encoderInfo->encoderName);
    return StatusCode::errUnsupported;
  }

  return StatusCode::errNone;
}

template<int Flag>
constexpr std::string_view HasCpuFeature(const int cpuFlags) noexcept {
  return (cpuFlags & Flag) ? "true" : "false";
}

StatusCode g_HandlePluginStart() {
  // perform libs initialization if needed
  LogWithContext(logLevelInfo, "Plugin version: {}", kVersion);
  LogWithContext(logLevelInfo, "Platform: {} {}", rck::utils::platformInfo(),
                 rck::utils::architectureInfo());
  LogWithContext(logLevelInfo, "FFmpeg version: {}", av_version_info());
  LogWithContext(logLevelInfo, "FFmpeg build configuration: {}", avutil_configuration());
  LogWithContext(logLevelInfo, "FFmpeg licence: {}", avutil_license());

  const int cpuFlags = av_get_cpu_flags();
  LogWithContext(
      logLevelInfo,
      "FFmpeg CPU capabilities ("
#if defined(__x86_64__) || defined(_M_X64)
      "x86_64): SSE2: {}, SSSE3: {}, SSE4: {}, AVX: {}, AVX2: {}, "
      "AVX512: {}",
      HasCpuFeature<AV_CPU_FLAG_SSE2>(cpuFlags), HasCpuFeature<AV_CPU_FLAG_SSSE3>(cpuFlags),
      HasCpuFeature<AV_CPU_FLAG_SSE4>(cpuFlags), HasCpuFeature<AV_CPU_FLAG_AVX>(cpuFlags),
      HasCpuFeature<AV_CPU_FLAG_AVX2>(cpuFlags), HasCpuFeature<AV_CPU_FLAG_AVX512>(cpuFlags)
#elif defined(__aarch64__) || defined(_M_ARM64)
      "ARM64): ARMV8: {}, NEON: {}, SVE: {}, SVE2: {}",
      HasCpuFeature<AV_CPU_FLAG_ARMV8>(cpuFlags), HasCpuFeature<AV_CPU_FLAG_NEON>(cpuFlags),
      HasCpuFeature<AV_CPU_FLAG_SVE>(cpuFlags), HasCpuFeature<AV_CPU_FLAG_SVE2>(cpuFlags)
#endif
  );

  return StatusCode::errNone;
}

StatusCode g_HandlePluginTerminate() {
  // no-op
  return StatusCode::errNone;
}

/// @brief Registers all available codecs with the host.
///
/// @param codecList Output list to append codec registrations to.
///
/// @return errNone on success, errUnsupported if host API version is too old,
///         or an error code if any codec registration fails.
StatusCode g_ListCodecs(HostListRef* codecList) {
  const auto apiVersion = GetHostAPI()->version;
  if (apiVersion < kMinApiVersion) {
    LogWithContext(logLevelError, "Unsupported host API version: {}", apiVersion);
    return errUnsupported;
  }

  for (const rck::EncoderInfo* encoderInfo : rck::kEncoders) {
    if (encoderInfo->isAudio() &&
        rck::AudioEncoder::registerCodecs(codecList, *encoderInfo) != StatusCode::errNone) {
      LogWithContext(logLevelError, "Audio encoder '{}' register failed", encoderInfo->encoderName);
      return StatusCode::errUnsupported;
    }

    if (encoderInfo->isVideo() &&
        rck::VideoEncoder::registerCodecs(codecList, *encoderInfo) != StatusCode::errNone) {
      LogWithContext(logLevelError, "Video encoder '{}' register failed", encoderInfo->encoderName);
      return StatusCode::errUnsupported;
    }
  }
  return StatusCode::errNone;
}

/// @brief Registers all available custom containers with the host.
///
/// @param containerList Output list to append container registrations to.
///
/// @return errNone on success, errUnsupported if host API version is too old,
///         or an error code if any container registration fails.
StatusCode g_ListContainers(HostListRef* containerList) {
  const auto apiVersion = GetHostAPI()->version;
  if (apiVersion < kMinApiVersion) {
    LogWithContext(logLevelError, "Unsupported host API version: {}", apiVersion);
    return errUnsupported;
  }

  for (const rck::ContainerInfo* containerInfo : rck::kContainers) {
    if (rck::DummyContainer::registerContainer(containerList, *containerInfo) !=
        StatusCode::errNone) {
      LogWithContext(logLevelError, "Container '{}' register failed", containerInfo->name);
      return StatusCode::errFail;
    }
  }

  return StatusCode::errNone;
}

/// @brief Returns UI settings entries for the encoder matching the given UUID.
///
/// @param uuid          16-byte encoder UUID used to identify the codec.
/// @param currentValues Current encoder settings values (e.g. previously saved bitrate).
///                      Used to populate UI controls with existing state.
/// @param settingsList  Output list of UI entries to render in Resolve's render settings panel.
///
/// @return errNone on success, errNoCodec if no encoder matches the UUID.
StatusCode g_GetEncoderSettings(unsigned char* uuid,
                                HostPropertyCollectionRef* currentValues,
                                HostListRef* settingsList) {
  const rck::EncoderInfo* encoderInfo = findEncoder(uuid);

  if (encoderInfo == nullptr) {
    return StatusCode::errNoCodec;
  }

  if (const StatusCode err = rck::printPluginVersionEntry(settingsList);
      err != StatusCode::errNone) {
    return err;
  }

  if (encoderInfo->isAudio()) {
    return rck::AudioEncoder::getEncoderSettings(currentValues, settingsList, *encoderInfo);
  }
  if (encoderInfo->isVideo()) {
    return rck::VideoEncoder::getEncoderSettings(currentValues, settingsList, *encoderInfo);
  }
  LogWithContext(logLevelError, "Unsupported encoder '{}'", encoderInfo->encoderName);
  return StatusCode::errNoCodec;
}
