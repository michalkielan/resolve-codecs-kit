#include "plugin/scoped_buffer_lock.h"

#include "host_api.h"

namespace rck {

ScopedBufferLock::ScopedBufferLock(HostBufferRef* hostBuffer, char** ptr, size_t* size) :
  buffer_(hostBuffer), locked_{hostBuffer->LockBuffer(ptr, size)} {}

ScopedBufferLock::~ScopedBufferLock() {
  if (locked_) {
    buffer_->UnlockBuffer();
  }
}

bool ScopedBufferLock::isLocked() const noexcept {
  return locked_;
}

void ScopedBufferLock::unlock() {
  if (locked_) {
    buffer_->UnlockBuffer();
    locked_ = false;
  }
}

} // namespace rck
