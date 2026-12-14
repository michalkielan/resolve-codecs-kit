#include "container/dummy_container.h"

#include "logger/logger.h"

namespace rck {

using namespace IOPlugin;

DummyContainer::DummyContainer(const ContainerInfo& containerInfo) :
  containerInfo_{containerInfo} {}

IOPlugin::StatusCode DummyContainer::registerContainer(IOPlugin::HostListRef* containerList,
                                                       const ContainerInfo& containerInfo) {
  HostPropertyCollectionRef props{};
  if (!props.IsValid()) {
    LogWithContext(logLevelError, "Could not allocate container registration properties");
    return StatusCode::errAlloc;
  }

  constexpr uint32_t kDummyMediaTypes = MediaType::mediaAudio | MediaType::mediaVideo;

  LogWithContext(logLevelInfo, "Register container: '{}' (extension '{}', media type flags {})",
                 containerInfo.name, containerInfo.extension, kDummyMediaTypes);

  props.SetProperty(pIOPropUUID, propTypeUInt8, containerInfo.uuid.data(),
                    static_cast<int>(containerInfo.uuid.size()));

  props.SetProperty(pIOPropName, propTypeString, containerInfo.name.data(),
                    static_cast<int>(containerInfo.name.size()));

  props.SetProperty(pIOPropMediaType, propTypeUInt32, &kDummyMediaTypes, 1);

  props.SetProperty(pIOPropContainerExt, propTypeString, containerInfo.extension.data(),
                    static_cast<int>(containerInfo.extension.size()));

  if (!containerList->Append(&props)) {
    LogWithContext(logLevelError, "Failed to append container '{}' to the host list",
                   containerInfo.name);
    return StatusCode::errFail;
  }

  return StatusCode::errNone;
}

IOPlugin::StatusCode DummyContainer::DoInit(IOPlugin::HostPropertyCollectionRef* /*properties*/) {
  LogWithContext(logLevelWarn, "'{}' init is not implemented", containerInfo_.name);
  return StatusCode::errUnsupported;
}

IOPlugin::StatusCode DummyContainer::DoOpen(IOPlugin::HostPropertyCollectionRef* /*properties*/) {
  LogWithContext(logLevelWarn, "Dummy container '{}' open is not implemented", containerInfo_.name);
  return StatusCode::errUnsupported;
}

IOPlugin::StatusCode DummyContainer::DoAddTrack(
    IOPlugin::HostPropertyCollectionRef* /*properties*/,
    IOPlugin::HostPropertyCollectionRef* /*codecProperties*/,
    IOPlugin::IPluginTrackBase** /*track*/) {
  LogWithContext(logLevelWarn, "'{}' add track is not implemented", containerInfo_.name);
  return StatusCode::errUnsupported;
}

IOPlugin::StatusCode DummyContainer::DoClose() {
  LogWithContext(logLevelWarn, "'{}' close is not implemented", containerInfo_.name);
  return StatusCode::errUnsupported;
}

} // namespace rck
