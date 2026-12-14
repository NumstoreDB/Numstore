#include "numstore/core/GrLock.hpp"

#include "numstore/core/testing.h"

#include <utility>

namespace numstore {

GrLock::GrLock (ErrorHandler &error, Os &os) : error (&error), os (&os)
{
  lock_.mutex.self = nullptr;
}

GrLock::GrLock (GrLock &&o) : error (o.error), os (o.os), lock_ (o.lock_)
{
  o.lock_.mutex.self = nullptr;
}

GrLock::~GrLock ()
{
  if (lock_.mutex.self != nullptr) {
    gr_lock_destroy (&lock_);
  }
}

Result<GrLock, err_t>
GrLock::open (ErrorHandler &error, Os &os)
{
  GrLock ret (error, os);
  err_t  code = gr_lock_init (&ret.lock_, os.get_c (), error.get_c ());
  if (code < 0) {
    ret.lock_.mutex.self = nullptr;
    return Result<GrLock, err_t>::err (code);
  }
  return Result<GrLock, err_t>::ok (std::move (ret));
}

Result<void, err_t>
GrLock::lock (enum lock_mode mode, u64 msec)
{
  return error->success (gr_lock (&lock_, mode, msec, error->get_c ()));
}

Result<void, err_t>
GrLock::lock (enum lock_mode mode)
{
  return error->success (gr_lock_notimeout (&lock_, mode, error->get_c ()));
}

Result<void, err_t>
GrLock::upgrade (enum lock_mode from, enum lock_mode to, u64 msec)
{
  return error->success (gr_upgrade (&lock_, from, to, msec, error->get_c ()));
}

void
GrLock::unlock (enum lock_mode mode)
{
  gr_unlock (&lock_, mode);
}

struct gr_lock *
GrLock::get_c ()
{
  return &lock_;
}

#ifndef NDEBUG

TEST (cpp_gr_lock_smoke)
{
  ErrorHandler          err;
  DefaultMemory         mem (err);
  SystemOs              os = std::move (SystemOs::open (err, mem).value ());

  Result<GrLock, err_t> r  = GrLock::open (err, os);
  test_assert (r.is_ok ());
  GrLock &l = r.value ();

  test_assert (l.lock (LM_S).is_ok ());
  test_assert (l.upgrade (LM_S, LM_X, 1000).is_ok ());
  test_assert_int_equal (l.get_c ()->holder_counts[LM_X], 1);
  l.unlock (LM_X);

  test_assert (l.lock (LM_IS, 1000).is_ok ());
  l.unlock (LM_IS);
}

#endif // NDEBUG

} // namespace numstore
