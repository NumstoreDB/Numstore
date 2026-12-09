/// Copyright 2026 Theo Lincke
///
/// Licensed under the Apache License, Version 2.0 (the "License");
/// you may not use this file except in compliance with the License.
/// You may obtain a copy of the License at
///
///     http://www.apache.org/licenses/LICENSE-2.0
///
/// Unless required by applicable law or agreed to in writing, software
/// distributed under the License is distributed on an "AS IS" BASIS,
/// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
/// See the License for the specific language governing permissions and
/// limitations under the License.

#pragma once

#include "ns_latch.h"

namespace numstore {

////////////////////////////////////
/// Latch
///
/// The C latch as a Lockable, for std::lock_guard / std::unique_lock:
///
///   std::lock_guard g (l);

class Latch {
 public:
  Latch () noexcept { latch_init (&l_); }

  Latch (const Latch &)            = delete;
  Latch &operator= (const Latch &) = delete;

  void lock () noexcept { latch_lock (&l_); }
  [[nodiscard]] bool try_lock () noexcept { return latch_trylock (&l_); }
  void unlock () noexcept { latch_unlock (&l_); }

  // For C functions that take a latch *
  [[nodiscard]] latch *get () noexcept { return &l_; }

 private:
  latch l_;
};

////////////////////////////////////
/// SpxLatch
///
/// The C sx_latch as a SharedLockable. Also std::shared_lock:
///
///   std::shared_lock r (l); // spx_lock_s
///   std::lock_guard  w (l); // spx_lock_x

class SpxLatch {
 public:
  SpxLatch () noexcept { spx_latch_init (&l_); }

  SpxLatch (const SpxLatch &)            = delete;
  SpxLatch &operator= (const SpxLatch &) = delete;

  void lock () noexcept { spx_lock_x (&l_); }
  [[nodiscard]] bool try_lock () noexcept { return spx_trylock_x (&l_); }
  void unlock () noexcept { spx_unlock_x (&l_); }

  void lock_shared () noexcept { spx_lock_s (&l_); }
  [[nodiscard]] bool try_lock_shared () noexcept { return spx_trylock_s (&l_); }
  void unlock_shared () noexcept { spx_unlock_s (&l_); }

  // For C functions that take a sx_latch *
  [[nodiscard]] sx_latch *get () noexcept { return &l_; }

 private:
  sx_latch l_;
};

} // namespace numstore
