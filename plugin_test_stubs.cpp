#include "wrapper/plugin_api.h"
using namespace IOPlugin;

StatusCode g_HandlePluginStart() {
  return errNone;
}
StatusCode g_HandlePluginTerminate() {
  return errNone;
}
StatusCode g_HandleGetInfo(HostPropertyCollectionRef*) {
  return errNone;
}
StatusCode g_ListCodecs(HostListRef*) {
  return errNone;
}
StatusCode g_ListContainers(HostListRef*) {
  return errNone;
}
StatusCode g_HandleCreateObj(uint8_t*, void**) {
  return errNone;
}
StatusCode g_GetEncoderSettings(uint8_t*, HostPropertyCollectionRef*, HostListRef*) {
  return errNone;
}
