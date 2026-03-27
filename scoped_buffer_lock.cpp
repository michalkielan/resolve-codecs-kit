#include "scoped_buffer_lock.h"

ScopedBufferLock::ScopedBufferLock(HostBufferRef* buf, char** ptr, size_t* size) :
  buffer_(buf), locked_{buf->LockBuffer(ptr, size)} {}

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
