#pragma once

#include "host_api.h"

class ScopedBufferLock {
 public:
  ScopedBufferLock(HostBufferRef* buf, char** ptr, size_t* size);
  ~ScopedBufferLock();

  ScopedBufferLock(const ScopedBufferLock&) = delete;
  ScopedBufferLock& operator=(const ScopedBufferLock&) = delete;

  bool isLocked() const noexcept;
  void unlock();

 private:
  HostBufferRef* buffer_;
  bool locked_;
};
