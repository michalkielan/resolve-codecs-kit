#include "tests_util/mock_host_api.h"

#include <cstdarg>

#include "common/constants.h"

IOPlugin::APIContext MockHostAPI::createApi() {
  IOPlugin::APIContext api{};
  api.version = kMinApiVersion;
  api.pHandleMessage = MockHostAPI::HandleMessage;
  return api;
}

IOPlugin::StatusCode MockHostAPI::HandleMessage(IOPlugin::MessageID p_MsgID, ...) {
  auto& properties = MockHostAPI::instance().properties_;
  va_list args;
  va_start(args, p_MsgID);

  if (p_MsgID == msgRetain || p_MsgID == msgRelease) {
    va_end(args);
    return StatusCode::errNone;
  }

  if (p_MsgID == msgCreate) {
    va_arg(args, void*); // uuid
    void** ppOpaque = va_arg(args, void**);
    static int dummyObj = 0;
    *ppOpaque = &dummyObj;
    va_end(args);
    return StatusCode::errNone;
  }

  if (p_MsgID == msgPropSet) {
    va_arg(args, void*); // m_pOpaque
    PropertyID propID = va_arg(args, PropertyID);
    PropertyType propType = static_cast<PropertyType>(va_arg(args, int)); // enum → int
    const void* pValue = va_arg(args, const void*);
    int numValues = va_arg(args, int);

    size_t byteSize = 0;
    switch (propType) {
    case propTypeUInt32:
      byteSize = numValues * sizeof(uint32_t);
      break;
    case propTypeInt32:
      byteSize = numValues * sizeof(int32_t);
      break;
    case propTypeUInt8:
      byteSize = numValues * sizeof(uint8_t);
      break;
    case propTypeInt64:
      byteSize = numValues * sizeof(int64_t);
      break;
    case propTypeDouble:
      byteSize = numValues * sizeof(double);
      break;
    case propTypeString:
      byteSize = numValues;
      break;
    default:
      byteSize = numValues * sizeof(uint32_t);
      break;
    }

    auto* bytes = reinterpret_cast<const uint8_t*>(pValue);
    properties[propID].data = std::vector<uint8_t>(bytes, bytes + byteSize);
    properties[propID].type = propType;
    va_end(args);
    return StatusCode::errNone;
  }

  if (p_MsgID == msgPropGet) {
    va_arg(args, void*); // m_pOpaque
    PropertyID propID = va_arg(args, PropertyID);
    PropertyType* pType = va_arg(args, PropertyType*);
    const void** ppValue = va_arg(args, const void**);
    int* pNumValues = va_arg(args, int*);

    auto it = properties.find(propID);
    if (it != properties.end()) {
      *ppValue = it->second.data.data();
      *pType = it->second.type;
      *pNumValues = 1;
      va_end(args);
      return StatusCode::errNone;
    }
    va_end(args);
    return errUnsupported;
  }

  va_end(args);
  return errUnsupported;
}

#include "wrapper/plugin_api.h"

#if defined(_MSC_VER)
#define WEAK_STUB
#else
#define WEAK_STUB __attribute__((weak))
#endif

WEAK_STUB StatusCode g_HandleCreateObj(unsigned char*, ObjectRef*) {
  return errUnsupported;
}
WEAK_STUB StatusCode g_HandlePluginStart() {
  return errNone;
}
WEAK_STUB StatusCode g_HandlePluginTerminate() {
  return errNone;
}
WEAK_STUB StatusCode g_HandleGetInfo(HostPropertyCollectionRef*) {
  return errNone;
}
WEAK_STUB StatusCode g_ListCodecs(HostListRef*) {
  return errNone;
}
WEAK_STUB StatusCode g_ListContainers(HostListRef*) {
  return errNone;
}
WEAK_STUB StatusCode g_GetEncoderSettings(unsigned char*,
                                          HostPropertyCollectionRef*,
                                          HostListRef*) {
  return errUnsupported;
}
