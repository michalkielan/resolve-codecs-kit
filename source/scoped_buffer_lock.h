#pragma once

#include <cstddef>

namespace IOPlugin {
class HostBufferRef;
};

namespace rck {

class ScopedBufferLock {
 public:
  ScopedBufferLock(IOPlugin::HostBufferRef* hostBuffer, char** ptr, size_t* size);
  ~ScopedBufferLock();

  ScopedBufferLock(const ScopedBufferLock&) = delete;
  ScopedBufferLock& operator=(const ScopedBufferLock&) = delete;

  bool isLocked() const noexcept;
  void unlock();

 private:
  IOPlugin::HostBufferRef* buffer_;
  bool locked_;
};

} // namespace rck
