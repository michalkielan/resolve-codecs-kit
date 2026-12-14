#pragma once

#include "host_api.h"

namespace rck {

/// Print the plugin identity entry to a codec settings panel.
///
/// @param settingsList Output settings list to append the entry to.
/// @return errNone on success, errFail if appending the entry fails.
StatusCode printPluginVersionEntry(HostListRef* settingsList);

} // namespace rck
