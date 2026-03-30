#include "plugin.h"

#include <algorithm>
#include <cassert>

#include "IOPluginDefs.h"
#include "audio_encoder.h"
#include "audio_encoders_registry.h"
#include "common/constants.h"
#include "encoder_info.h"
#include "logger/logger.h"
#include "video_encoder.h"
#include "video_encoders_registry.h"

/// @brief Minimum supported API version.
static constexpr const unsigned int kMinApiVersion = 1;

/// @brief Plugin UUID.
static constexpr const std::array<uint8_t, kUuidLength> kPluginUuid = {
    0xf4, 0x31, 0x7f, 0x72, 0x33, 0xe5, 0xd4, 0xeb, 0x24, 0xd2, 0xa9, 0xe5, 0x58, 0x60, 0x62, 0xb5};

/// @brief List of all available plugin encoders.
///
/// Contains both hardware and software encoders
static constexpr const std::array kEncoders = {
#if defined(__APPLE__) && defined(__MACH__) && !defined(__iOS__)
    &kAacAtInfo,
#elif defined(__linux__)
    &kH264VaapiInfo,
#elif defined(_WIN32)
#endif
    &kAacInfo, &kFdkAacInfo, &kLibX264Info};

/// @brief Finds an encoder matching the given UUID.
///
/// Searches the encoers list and returns a pointer to the
/// matching `EncoderInfo`.
///
/// @param uuid 16-byte encoder identifier (UUID).
/// @return Pointer to EncoderInfo matching the UUID, or nullptr if not found.
const EncoderInfo* findEncoder(const uint8_t* uuid) {
  auto it = std::ranges::find_if(kEncoders, [uuid](const EncoderInfo* encoderInfo) {
    return std::equal(encoderInfo->uuid.begin(), encoderInfo->uuid.end(), uuid);
  });

  return it != kEncoders.end() ? *it : nullptr;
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
  const EncoderInfo* encoderInfo = findEncoder(uuid);

  if (encoderInfo == nullptr) {
    LogWithContext(logLevelError, "Encoder '{}' not found", encoderInfo->encoderName);
    return StatusCode::errUnsupported;
  }

  if (encoderInfo->isAudio()) {
    *pluginObj = new AudioEncoder(*encoderInfo);
  } else if (encoderInfo->isVideo()) {
    *pluginObj = new VideoEncoder(*encoderInfo);
  } else [[unlikely]] {
    LogWithContext(logLevelError, "Unsupported encoder '{}'", encoderInfo->encoderName);
    return StatusCode::errUnsupported;
  }

  return StatusCode::errNone;
}

StatusCode g_HandlePluginStart() {
  // perform libs initialization if needed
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
  const auto version = GetHostAPI()->version;
  if (version < kMinApiVersion) {
    LogWithContext(logLevelError, "Unsupported host API version: {}", version);
    return errUnsupported;
  }

  for (const EncoderInfo* encoderInfo : kEncoders) {
    if (encoderInfo->isAudio() &&
        AudioEncoder::registerCodecs(codecList, *encoderInfo) != StatusCode::errNone) {
      LogWithContext(logLevelError, "Audio encoder '{}' register failed", encoderInfo->encoderName);
      return StatusCode::errUnsupported;
    }

    if (encoderInfo->isVideo() &&
        VideoEncoder::registerCodecs(codecList, *encoderInfo) != StatusCode::errNone) {
      LogWithContext(logLevelError, "Video encoder '{}' register failed", encoderInfo->encoderName);
      return StatusCode::errUnsupported;
    }
  }
  return StatusCode::errNone;
}

StatusCode g_ListContainers(HostListRef* p_pList) {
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
  const EncoderInfo* encoderInfo = findEncoder(uuid);

  if (!encoderInfo) {
    return StatusCode::errNoCodec;
  }

  if (encoderInfo->isAudio()) {
    return AudioEncoder::getEncoderSettings(currentValues, settingsList, *encoderInfo);
  } else if (encoderInfo->isVideo()) {
    return VideoEncoder::getEncoderSettings(currentValues, settingsList, *encoderInfo);
  } else [[unlikely]] {
    LogWithContext(logLevelError, "Unsupported encoder '{}'", encoderInfo->encoderName);
    return StatusCode::errNoCodec;
  }
}
