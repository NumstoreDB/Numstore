#pragma once

#include "Error.hpp"
#include "ns_gr_lock.h"
#include "os/Os.hpp"

namespace numstore {

class GrLock {
 public:
  GrLock (GrLock &&o) : error (o.error), os (o.os), lock_ (o.lock_)
  {
    o.lock_.mutex.self = nullptr;
  }

  GrLock (const GrLock &)            = delete;
  GrLock &operator= (const GrLock &) = delete;

  ~GrLock ()
  {
    if (lock_.mutex.self != nullptr) {
      gr_lock_destroy (&lock_);
    }
  }

  static Result<GrLock, err_t>
  open (ErrorHandler &error, Os &os)
  {
    GrLock ret (error, os);
    err_t  code = gr_lock_init (&ret.lock_, os.get (), error.get ());
    if (code < 0) {
      ret.lock_.mutex.self = nullptr;
      return Result<GrLock, err_t>::err (code);
    }
    return Result<GrLock, err_t>::ok (std::move (ret));
  }

  Result<void, err_t>
  lock (enum lock_mode mode, u64 msec)
  {
    return error->success (gr_lock (&lock_, mode, msec, error->get ()));
  }

  Result<void, err_t>
  lock (enum lock_mode mode)
  {
    return error->success (gr_lock_notimeout (&lock_, mode, error->get ()));
  }

  Result<void, err_t>
  upgrade (enum lock_mode from, enum lock_mode to, u64 msec)
  {
    return error->success (gr_upgrade (&lock_, from, to, msec, error->get ()));
  }

  void
  unlock (enum lock_mode mode)
  {
    gr_unlock (&lock_, mode);
  }

  struct gr_lock *
  get ()
  {
    return &lock_;
  }

 private:
  GrLock (ErrorHandler &error, Os &os) : error (&error), os (&os)
  {
    lock_.mutex.self = nullptr;
  }

  ErrorHandler  *error;
  Os            *os;
  struct gr_lock lock_;
};

} // namespace numstore
