#include "GrLock.hpp"

#include "ns_testing.h"

namespace numstore {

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
  test_assert_int_equal (l.get ()->holder_counts[LM_X], 1);
  l.unlock (LM_X);

  test_assert (l.lock (LM_IS, 1000).is_ok ());
  l.unlock (LM_IS);
}

#endif // NDEBUG

} // namespace numstore
