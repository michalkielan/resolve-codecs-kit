#pragma once

#include <type_traits>
#include <utility>

namespace rck::util {

template<typename F>
class ScopeExit {
 public:
  explicit ScopeExit(F&& func) noexcept(std::is_nothrow_move_constructible_v<F>) :
    func_(std::forward<F>(func)) {}

  ScopeExit(ScopeExit&& other) noexcept(std::is_nothrow_move_constructible_v<F>) :
    func_(std::move(other.func_)), active_(other.active_) {
    other.release();
  }

  ScopeExit(const ScopeExit&) = delete;
  ScopeExit& operator=(const ScopeExit&) = delete;
  ScopeExit& operator=(ScopeExit&&) = delete;

  ~ScopeExit() noexcept {
    if (active_) {
      func_();
    }
  }

  void release() noexcept {
    active_ = false;
  }

 private:
  F func_;
  bool active_{true};
};

template<typename F>
ScopeExit(F) -> ScopeExit<F>;

template<typename F>
[[nodiscard]] auto makeScopeExit(F&& func) {
  return ScopeExit<std::decay_t<F>>(std::forward<F>(func));
}

} // namespace rck::util
