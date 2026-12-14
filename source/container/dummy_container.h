#pragma once

#include "container/container_info.h"
#include "wrapper/plugin_api.h"

namespace rck {

/// @brief Dummy container implementation.
///
/// Advertises a container format to Resolve but does not write any data.
class DummyContainer : public IOPlugin::IPluginContainerRef {
 public:
  /// @brief Constructs a DummyContainer from a container definition.
  ///
  /// @param containerInfo Container definition metadata.
  explicit DummyContainer(const ContainerInfo& containerInfo);

  /// @brief Registers the container with the host.
  ///
  /// @param containerList Host container list to append the container to.
  /// @param containerInfo Container definition metadata.
  /// @return StatusCode Result of the operation.
  static IOPlugin::StatusCode registerContainer(IOPlugin::HostListRef* containerList,
                                                const ContainerInfo& containerInfo);

 protected:
  /// @brief Initialize the container.
  IOPlugin::StatusCode DoInit(IOPlugin::HostPropertyCollectionRef* properties) override;

  /// @brief Open the container for writing.
  IOPlugin::StatusCode DoOpen(IOPlugin::HostPropertyCollectionRef* properties) override;

  /// @brief Add a track to the container.
  IOPlugin::StatusCode DoAddTrack(IOPlugin::HostPropertyCollectionRef* properties,
                                  IOPlugin::HostPropertyCollectionRef* codecProperties,
                                  IOPlugin::IPluginTrackBase** track) override;

  /// @brief Close the container.
  IOPlugin::StatusCode DoClose() override;

 private:
  /// Reference to the container definition metadata.
  const ContainerInfo& containerInfo_;
};

} // namespace rck
