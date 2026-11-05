#include "tests_util/mock_host_api.h"

#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <utility>
#include <vector>

#include "common/constants.h"
#include "wrapper/IOPluginDefs.h"
#include "wrapper/IOPluginProps.h"
#include "wrapper/host_api.h"
#include "wrapper/plugin_api.h"

IOPlugin::APIContext MockHostAPI::createApi() {
  IOPlugin::APIContext api{};
  api.version = kMinApiVersion;
  api.pHandleMessage = MockHostAPI::HandleMessage;
  return api;
}

IOPlugin::StatusCode MockHostAPI::HandleMessage(IOPlugin::MessageID p_MsgID, ...) {
  auto& properties = MockHostAPI::instance().properties();
  va_list args;
  va_start(args, p_MsgID);

  if (p_MsgID == msgRetain || p_MsgID == msgRelease) {
    va_end(args);
    return StatusCode::errNone;
  }

  if (p_MsgID == msgCreate) {
    va_arg(args, void*); // uuid
    void** ppOpaque = va_arg(args, void**);
    static int dummyObj{};
    *ppOpaque = &dummyObj;
    va_end(args);
    return StatusCode::errNone;
  }

  if (p_MsgID == msgPropSet) {
    va_arg(args, void*); // m_pOpaque
    PropertyID propID{va_arg(args, PropertyID)};
    const auto propType{static_cast<PropertyType>(va_arg(args, int))};
    const void* pValue{va_arg(args, const void*)};
    const int numValues{va_arg(args, int)};

    std::size_t byteSize{};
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

    std::vector<uint8_t> data(byteSize);
    if (byteSize > 0) {
      std::memcpy(data.data(), pValue, byteSize);
    }
    properties.insert_or_assign(propID, MockProperty{propType, numValues, std::move(data)});
    va_end(args);
    return StatusCode::errNone;
  }

  if (p_MsgID == msgPropGet) {
    va_arg(args, void*); // m_pOpaque
    PropertyID propID{va_arg(args, PropertyID)};
    PropertyType* pType{va_arg(args, PropertyType*)};
    const void** ppValue{va_arg(args, const void**)};
    int* pNumValues{va_arg(args, int*)};

    const auto property = properties.find(propID);
    if (property != properties.end()) {
      *ppValue = property->second.data.data();
      *pType = property->second.type;
      *pNumValues = property->second.numValues;
      va_end(args);
      return StatusCode::errNone;
    }
    va_end(args);
    return errUnsupported;
  }

  va_end(args);
  return errUnsupported;
}

#ifdef _MSC_VER
#define WEAK_STUB
#else
#define WEAK_STUB __attribute__((weak))
#endif

WEAK_STUB StatusCode g_HandleCreateObj(unsigned char* /*p_pUUID*/, ObjectRef* /*p_ppObj*/) {
  return errUnsupported;
}
WEAK_STUB StatusCode g_HandlePluginStart() {
  return errNone;
}
WEAK_STUB StatusCode g_HandlePluginTerminate() {
  return errNone;
}
WEAK_STUB StatusCode g_HandleGetInfo(HostPropertyCollectionRef* /*p_pBag*/) {
  return errNone;
}
WEAK_STUB StatusCode g_ListCodecs(HostListRef* /*p_pList*/) {
  return errNone;
}
WEAK_STUB StatusCode g_ListContainers(HostListRef* /*p_pList*/) {
  return errNone;
}
WEAK_STUB StatusCode g_GetEncoderSettings(unsigned char* /*p_pUUID*/,
                                          HostPropertyCollectionRef* /*p_pValues*/,
                                          HostListRef* /*p_pSettingsList*/) {
  return errUnsupported;
}
