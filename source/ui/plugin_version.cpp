#include "plugin_version.h"

#include "common/constants.h"
#include "logger/logger.h"

namespace rck {

StatusCode printPluginVersionEntry(HostListRef* settingsList) {
  HostUIConfigEntryRef versionEntry{"version"};
  versionEntry.MakeLabel(std::string(kPluginName) + "  " + std::string(kVersion));
  if (!versionEntry.IsSuccess() || !settingsList->Append(&versionEntry)) {
    LogWithContext(logLevelError, "Failed to populate version UI entry");
    return errFail;
  }
  return errNone;
}

} // namespace rck
