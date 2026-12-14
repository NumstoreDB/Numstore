#pragma once

#include "numstore/core/latch.h"

namespace numstore {

////////////////////////////////////
/// Latch
///
/// The C latch as a Lockable, for std::lock_guard / std::unique_lock:
///
///   std::lock_guard g (l);

class Latch {
 public:
  Latch ();

  Latch (const Latch &)            = delete;
  Latch &operator= (const Latch &) = delete;

  void lock ();
  [[nodiscard]] bool try_lock ();
  void unlock ();

  // For C functions that take a latch *
  [[nodiscard]] latch *get_c ();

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
  SpxLatch ();

  SpxLatch (const SpxLatch &)            = delete;
  SpxLatch &operator= (const SpxLatch &) = delete;

  void lock ();
  [[nodiscard]] bool try_lock ();
  void unlock ();
  void lock_shared ();
  [[nodiscard]] bool try_lock_shared ();
  void unlock_shared ();

  // For C functions that take a sx_latch *
  [[nodiscard]] sx_latch *get_c ();

 private:
  sx_latch l_;
};

} // namespace numstore
