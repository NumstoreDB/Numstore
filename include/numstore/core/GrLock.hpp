#pragma once

#include "numstore/core/Error.hpp"
#include "numstore/core/gr_lock.h"
#include "numstore/core/os/Os.hpp"
#include "numstore/core/stdtypes.h"

namespace numstore {

class GrLock {
 public:
  GrLock (GrLock &&o);

  ~GrLock ();

  static Result<GrLock, err_t> open (ErrorHandler &error, Os &os);

  Result<void, err_t> lock (enum lock_mode mode, u64 msec);
  Result<void, err_t> lock (enum lock_mode mode);
  Result<void, err_t> upgrade (enum lock_mode from, enum lock_mode to, u64 msec);
  void unlock (enum lock_mode mode);

  struct gr_lock *get_c ();

 private:
  GrLock (ErrorHandler &error, Os &os);

  ErrorHandler  *error;
  Os            *os;
  struct gr_lock lock_;
};

} // namespace numstore
