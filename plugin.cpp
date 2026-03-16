#include "plugin.h"

#include <assert.h>

#include <cstring>

#include "audio_encoder.h"
#include "audio_encoders_registry.h"
#include "dummy_container.h"
#include "x264_encoder.h"

constexpr const std::string_view kPluginName = "resolve-codecs-kit";

constexpr const std::array<uint8_t, kUUIDLength> kPluginUuid = {
    0x6d, 0x23, 0xce, 0x20, 0x49, 0x32, 0x5f, 0x79, 0x89, 0xde, 0xf2, 0x34, 0x92, 0x1e, 0x4b, 0xbc};

using namespace IOPlugin;

StatusCode g_HandleGetInfo(HostPropertyCollectionRef* p_pProps) {
  StatusCode err =
      p_pProps->SetProperty(pIOPropUUID, propTypeUInt8, kPluginUuid.data(), kPluginUuid.size());
  if (err == errNone) {
    err =
        p_pProps->SetProperty(pIOPropName, propTypeString, kPluginName.data(), kPluginName.size());
  }

  return err;
}

StatusCode g_HandleCreateObj(unsigned char* p_pUUID, ObjectRef* p_ppObj) {
  if (memcmp(p_pUUID, X264Encoder::kUUID, kUUIDLength) == 0) {
    *p_ppObj = new X264Encoder();
    return errNone;
  } else if (memcmp(p_pUUID, DummyContainer::kUUID, kUUIDLength) == 0) {
    *p_ppObj = new DummyContainer();
    return errNone;
  } else if (memcmp(p_pUUID, kAacInfo.uuid.data(), kAacInfo.uuid.size()) == 0) {
    *p_ppObj = new AudioEncoder(kAacInfo);
    return errNone;
  } else if (memcmp(p_pUUID, kFdkAacInfo.uuid.data(), kFdkAacInfo.uuid.size()) == 0) {
    *p_ppObj = new AudioEncoder(kFdkAacInfo);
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

StatusCode g_ListCodecs(HostListRef* p_pList) {
  StatusCode err = X264Encoder::registerCodecs(p_pList);
  if (err != errNone) {
    return err;
  }

  // For any optional/new features, please check Host version before using it
  if (GetHostAPI()->version >= 0x00000001) {
    StatusCode err = AudioEncoder::registerCodecs(p_pList, kAacInfo);
    if (err != errNone) {
      return err;
    }
    return AudioEncoder::registerCodecs(p_pList, kFdkAacInfo);
  }

  return errNone;
}

StatusCode g_ListContainers(HostListRef* p_pList) {
  return errNone;

  // Register dummy container if you want to try it, which only prints to the
  // log without exporting any real file return
  // DummyContainer::registerContainer(p_pList);
}

StatusCode g_GetEncoderSettings(unsigned char* p_pUUID,
                                HostPropertyCollectionRef* p_pValues,
                                HostListRef* p_pSettingsList) {
  if (memcmp(p_pUUID, X264Encoder::kUUID, kUUIDLength) == 0) {
    return X264Encoder::getEncoderSettings(p_pValues, p_pSettingsList);
  } else if (memcmp(p_pUUID, kAacInfo.uuid.data(), kAacInfo.uuid.size()) == 0) {
    return AudioEncoder::getEncoderSettings(p_pValues, p_pSettingsList, kAacInfo);
  } else if (memcmp(p_pUUID, kFdkAacInfo.uuid.data(), kFdkAacInfo.uuid.size()) == 0) {
    return AudioEncoder::getEncoderSettings(p_pValues, p_pSettingsList, kFdkAacInfo);
  }

  return errNoCodec;
}
