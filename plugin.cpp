#include "plugin.h"

#include "gtest/gtest.h"
#include <algorithm>
#include <cassert>
#include <cstring>
#include <span>

#include "IOPluginDefs.h"
#include "audio_encoder.h"
#include "audio_encoders_registry.h"
#include "common/constants.h"
#include "dummy_container.h"
#include "logger/logger.h"
#include "video_encoder.h"
#include "video_encoders_registry.h"

static constexpr const std::array<uint8_t, kUuidLength> kPluginUuid = {
    0xf4, 0x31, 0x7f, 0x72, 0x33, 0xe5, 0xd4, 0xeb, 0x24, 0xd2, 0xa9, 0xe5, 0x58, 0x60, 0x62, 0xb5};

static constexpr const std::array kEncoders = {&kAacInfo, &kFdkAacInfo,
#if defined(__APPLE__) && defined(__MACH__) && !defined(__iOS__)
                                               &kAacAtInfo,
#endif
                                               &kLibX264Info, &kH264VaapiInfo};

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
  auto it = std::ranges::find_if(kEncoders, [uuid](const EncoderInfo* info) {
    return std::ranges::equal(info->uuid, std::span<const uint8_t>(uuid, kUuidLength));
  });

  if (it != kEncoders.end()) {
    const auto& encoder = **it;
    if (encoder.isAudio()) {
      *pluginObj = new AudioEncoder(encoder);
    }
    if (encoder.isVideo()) {
      *pluginObj = new VideoEncoder(encoder);
    }
    return StatusCode::errNone;
  }

  return StatusCode::errUnsupported;
}

StatusCode g_HandlePluginStart() {
  // perform libs initialization if needed
  return StatusCode::errNone;
}

StatusCode g_HandlePluginTerminate() {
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
  if (version < 1) {
    LogWithContext(logLevelError, "Unsupported host API version: {}", version);
    return errUnsupported;
  }

  for (const EncoderInfo* info : kEncoders) {
    StatusCode ret = StatusCode::errNone;
    if (info->isAudio()) {
      ret = AudioEncoder::registerCodecs(codecList, *info);
      if (ret != StatusCode::errNone) {
        return ret;
      }
    }
    if (info->isVideo()) {
      ret = VideoEncoder::registerCodecs(codecList, *info);
      if (ret != StatusCode::errNone) {
        return ret;
      }
    }
  }
  return StatusCode::errNone;
}

StatusCode g_ListContainers(HostListRef* p_pList) {
  return StatusCode::errNone;

  // Register dummy container if you want to try it, which only prints to the
  // log without exporting any real file return
  // DummyContainer::registerContainer(containerList);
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
  auto it = std::ranges::find_if(kEncoders, [uuid](const EncoderInfo* info) {
    return memcmp(info->uuid.data(), uuid, kUuidLength) == 0;
  });

  if (it != kEncoders.end()) {
    const auto& encoder = **it;
    if (encoder.isAudio()) {
      return AudioEncoder::getEncoderSettings(currentValues, settingsList, encoder);
    }
    if (encoder.isVideo()) {
      return VideoEncoder::getEncoderSettings(currentValues, settingsList, encoder);
    }
  }
  return StatusCode::errNoCodec;
}
