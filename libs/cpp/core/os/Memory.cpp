#include "os/Memory.hpp"

#include "ns_testing.h"

namespace numstore {

#ifndef NDEBUG

TEST (cpp_default_memory_smoke)
{
  ErrorHandler  err;
  DefaultMemory mem (err);
  test_assert (mem.get ().table != nullptr);

  Result<void *, err_t> m = mem.malloc (4, sizeof (u32));
  test_assert (m.is_ok ());

  Result<void *, err_t> r = mem.realloc (m.value (), 8, sizeof (u32));
  test_assert (r.is_ok ());
  mem.free (r.value ());

  Result<void *, err_t> c = mem.calloc (4, sizeof (u32));
  test_assert (c.is_ok ());
  test_assert_int_equal (static_cast<u32 *> (c.value ())[3], 0);
  mem.free (c.value ());
}

TEST (cpp_faulty_memory_smoke)
{
  ErrorHandler                err;
  DefaultMemory               base (err);

  Result<FaultyMemory, err_t> r = FaultyMemory::open (err, base);
  test_assert (r.is_ok ());
  FaultyMemory mem = std::move (r.value ());

  void        *ok  = mem.malloc (1, 8).value ();
  mem.free (ok);
  test_assert_int_equal (mem.num_mallocs (), 1);

  TEST_CASE ("fail after")
  {
    err.silence ();
    mem.fail_after (0);
    Result<void *, err_t> m = mem.malloc (1, 8);
    test_fail_if (m.is_ok ());
    test_assert_int_equal (m.error (), ERR_NOMEM);
    err.reset ();
    err.unsilence ();
  }

  TEST_CASE ("set fail then reset")
  {
    mem.set_fail (0.0F);
    mem.reset ();
    void *again = mem.malloc (1, 8).value ();
    mem.free (again);
  }
}

#endif // NDEBUG

} // namespace numstore
