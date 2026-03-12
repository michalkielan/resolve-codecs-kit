#include "plugin.h"

#include <assert.h>

#include <cstring>

#include "audio_encoder.h"
#include "dummy_container.h"
#include "x264_encoder.h"

constexpr const char* kPluginName = "resolve-codecs-kit";

// NOTE: When creating a plugin for release, please generate a new Plugin UUID
// in order to prevent conflicts with other third-party plugins.
static const uint8_t pMyUUID[] = {0x5d,
                                  0x43,
                                  0xce,
                                  0x60,
                                  0x45,
                                  0x12,
                                  0x4f,
                                  0x58,
                                  0x87,
                                  0xde,
                                  0xf1,
                                  0x42,
                                  0x83,
                                  0x2e,
                                  0x7b,
                                  0xbc};

using namespace IOPlugin;

StatusCode g_HandleGetInfo(HostPropertyCollectionRef* p_pProps) {
  g_Log(logLevelInfo, "%s g_HandleGetInfo", kPluginName);
  StatusCode err = p_pProps->SetProperty(pIOPropUUID, propTypeUInt8, pMyUUID, 16);
  if (err == errNone) {
    err = p_pProps->SetProperty(pIOPropName, propTypeString, kPluginName, strlen(kPluginName));
  }

  return err;
}

StatusCode g_HandleCreateObj(unsigned char* p_pUUID, ObjectRef* p_ppObj) {
  g_Log(logLevelInfo, "%s g_HandleCreateObj", kPluginName);
  if (memcmp(p_pUUID, X264Encoder::kUUID, 16) == 0) {
    *p_ppObj = new X264Encoder();
    return errNone;
  } else if (memcmp(p_pUUID, DummyContainer::kUUID, 16) == 0) {
    *p_ppObj = new DummyContainer();
    return errNone;
  } else if (memcmp(p_pUUID, AudioEncoder::kUUID, 16) == 0) {
    *p_ppObj = new AudioEncoder();
    return errNone;
  }

  return errUnsupported;
}

StatusCode g_HandlePluginStart() {
  g_Log(logLevelInfo, "%s g_HandlePluginStart", kPluginName);
  // perform libs initialization if needed
  return errNone;
}

StatusCode g_HandlePluginTerminate() {
  g_Log(logLevelInfo, "%s g_HandlePluginTerminate", kPluginName);
  return errNone;
}

StatusCode g_ListCodecs(HostListRef* p_pList) {
  g_Log(logLevelInfo, "%s g_ListCodecs", kPluginName);
  StatusCode err = X264Encoder::registerCodecs(p_pList);
  if (err != errNone) {
    return err;
  }

  // For any optional/new features, please check Host version before using it
  if (GetHostAPI()->version >= 0x00000001) {
    return AudioEncoder::registerCodecs(p_pList);
  }

  return errNone;
}

StatusCode g_ListContainers(HostListRef* p_pList) {
  g_Log(logLevelInfo, "%s g_ListContainers", kPluginName);
  return errNone;

  // Register dummy container if you want to try it, which only prints to the
  // log without exporting any real file return
  // DummyContainer::registerContainer(p_pList);
}

StatusCode g_GetEncoderSettings(unsigned char* p_pUUID,
                                HostPropertyCollectionRef* p_pValues,
                                HostListRef* p_pSettingsList) {
  g_Log(logLevelInfo, "%s g_GetEncoderSettings", kPluginName);
  if (memcmp(p_pUUID, X264Encoder::kUUID, 16) == 0) {
    return X264Encoder::getEncoderSettings(p_pValues, p_pSettingsList);
  } else if (memcmp(p_pUUID, AudioEncoder::kUUID, 16) == 0) {
    return AudioEncoder::getEncoderSettings(p_pValues, p_pSettingsList);
  }

  return errNoCodec;
}
