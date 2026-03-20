#include "plugin.h"

#include <algorithm>
#include <cassert>
#include <cstring>
#include <span>

#include "audio_encoder.h"
#include "audio_encoders_registry.h"
#include "common/constants.h"
#include "dummy_container.h"
#include "x264_encoder.h"

static constexpr const std::array<uint8_t, kUuidLength> kPluginUuid = {
    0x6d, 0x23, 0xce, 0x20, 0x49, 0x32, 0x5f, 0x79, 0x89, 0xde, 0xf2, 0x34, 0x92, 0x1e, 0x4b, 0xbc};

static constexpr const std::array kAudioEncoders = {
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
/// @param props  Output property collection to populate with plugin metadata.
///
/// @return errNone on success, or an error code if setting any property fails.
StatusCode g_HandleGetInfo(HostPropertyCollectionRef* props) {
  StatusCode err =
      props->SetProperty(pIOPropUUID, propTypeUInt8, kPluginUuid.data(), kPluginUuid.size());
  if (err == errNone) {
    err = props->SetProperty(pIOPropName, propTypeString, kPluginName.data(), kPluginName.size());
  }

  return err;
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
  if (memcmp(uuid, X264Encoder::kUUID, kUuidLength) == 0) {
    *pluginObj = new X264Encoder();
    return errNone;
  } else if (memcmp(uuid, DummyContainer::kUUID, kUuidLength) == 0) {
    *pluginObj = new DummyContainer();
    return errNone;
  }

  auto it = std::ranges::find_if(kAudioEncoders, [uuid](const AudioEncoderInfo* info) {
    return std::ranges::equal(info->uuid, std::span<const uint8_t>(uuid, kUuidLength));
  });

  if (it != kAudioEncoders.end()) {
    *pluginObj = new AudioEncoder(**it);
    return errNone;
  }

  return errUnsupported;
}

StatusCode g_HandlePluginStart() {
  // perform libs initialization if needed
  return errNone;
}

StatusCode g_HandlePluginTerminate() {
  return errNone;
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

  StatusCode err = X264Encoder::registerCodecs(codecList);
  if (err != errNone) {
    return err;
  }

  for (const AudioEncoderInfo* info : kAudioEncoders) {
    if (StatusCode err = AudioEncoder::registerCodecs(codecList, *info); err != errNone) {
      return err;
    }
  }

  return errNone;
}

StatusCode g_ListContainers(HostListRef* p_pList) {
  return errNone;

  // Register dummy container if you want to try it, which only prints to the
  // log without exporting any real file return
  // DummyContainer::registerContainer(p_pList);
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
  if (memcmp(uuid, X264Encoder::kUUID, kUuidLength) == 0) {
    return X264Encoder::getEncoderSettings(currentValues, settingsList);
  }

  auto it = std::ranges::find_if(kAudioEncoders, [uuid](const AudioEncoderInfo* info) {
    return memcmp(info->uuid.data(), uuid, kUuidLength) == 0;
  });

  if (it != kAudioEncoders.end()) {
    return AudioEncoder::getEncoderSettings(currentValues, settingsList, **it);
  }
  return errNoCodec;
}
