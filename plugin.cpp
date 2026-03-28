#include "plugin.h"

#include <algorithm>
#include <cassert>
#include <cstring>
#include <span>

#include "IOPluginDefs.h"
#include "audio_encoder.h"
#include "audio_encoders_registry.h"
#include "common/constants.h"
#include "dummy_container.h"
#include "video_encoder.h"

static constexpr const std::array<uint8_t, kUuidLength> kPluginUuid = {
    0xf4, 0x31, 0x7f, 0x72, 0x33, 0xe5, 0xd4, 0xeb, 0x24, 0xd2, 0xa9, 0xe5, 0x58, 0x60, 0x62, 0xb5};

static constexpr const std::array kEncoders = {
    &kAacInfo,
    &kFdkAacInfo,
#if defined(__APPLE__) && defined(__MACH__) && !defined(__iOS__)
    &kAacAtInfo,
#endif
};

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
  // TODO Remove memcmp and use object list
  if (std::memcmp(uuid, X264Encoder::kUUID, kUuidLength) == 0) {
    *pluginObj = new X264Encoder();
    return StatusCode::errNone;
  } else if (std::memcmp(uuid, DummyContainer::kUUID, kUuidLength) == 0) {
    *pluginObj = new DummyContainer();
    return StatusCode::errNone;
  }

  auto it = std::ranges::find_if(kEncoders, [uuid](const EncoderInfo* encoderInfo) {
    return std::ranges::equal(encoderInfo->uuid, std::span<const uint8_t>(uuid, kUuidLength));
  });

  if (it != kEncoders.end()) {
    *pluginObj = new AudioEncoder(**it);
    return StatusCode::errNone;
  }

  return errUnsupported;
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
    g_Log(logLevelError, "%s: Unsupported host API version: %d", kPluginName.data(), version);
    return errUnsupported;
  }

  StatusCode ret = X264Encoder::registerCodecs(codecList);
  if (ret != StatusCode::errNone) {
    return ret;
  }

  for (const EncoderInfo* encoderInfo : kEncoders) {
    ret = AudioEncoder::registerCodecs(codecList, *encoderInfo);
    if (ret != StatusCode::errNone) {
      return ret;
    }
  }

  return StatusCode::errNone;
}

StatusCode g_ListContainers(HostListRef* containerList) {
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
  if (std::memcmp(uuid, X264Encoder::kUUID, kUuidLength) == 0) {
    return X264Encoder::getEncoderSettings(currentValues, settingsList);
  }

  auto it = std::ranges::find_if(kEncoders, [uuid](const EncoderInfo* encoderInfo) {
    return std::memcmp(encoderInfo->uuid.data(), uuid, kUuidLength) == 0;
  });

  if (it != kEncoders.end()) {
    return AudioEncoder::getEncoderSettings(currentValues, settingsList, **it);
  }
  return errNoCodec;
}
