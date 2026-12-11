#include "Latch.hpp"

#include "ns_testing.h"

#include <mutex>
#include <thread>
#include <vector>

// The C tests (ns_latch.c) cover the latch logic. These cover the wrapper:
// that the std lock types drive the C functions.

namespace numstore {

#ifndef NDEBUG

TEST (cpp_latch_lock_guard)
{
  Latch                    l;
  int                      value = 0;

  std::vector<std::thread> threads;
  for (int t = 0; t < 4; ++t) {
    threads.emplace_back ([&] {
      for (int i = 0; i < 1000; ++i) {
        std::lock_guard<Latch> g (l);
        value++;
      }
    });
  }
  for (std::thread &t : threads) {
    t.join ();
  }

  test_assert_int_equal (value, 4 * 1000);
}

TEST (cpp_latch_try_lock)
{
  Latch                   l;

  std::unique_lock<Latch> held (l);
  test_fail_if (l.try_lock ());

  held.unlock ();
  test_assert (l.try_lock ());
  l.unlock ();
}

TEST (cpp_spx_latch_shared_and_exclusive)
{
  SpxLatch l;

  TEST_CASE ("readers share, a writer waits")
  {
    l.lock_shared ();
    l.lock_shared ();
    test_fail_if (l.try_lock ());
    l.unlock_shared ();
    l.unlock_shared ();
  }

  TEST_CASE ("a writer excludes readers")
  {
    std::unique_lock<SpxLatch> w (l);
    test_fail_if (l.try_lock_shared ());
  }

  TEST_CASE ("free again after both scopes")
  {
    test_assert (l.try_lock ());
    l.unlock ();
  }
}

#endif // NDEBUG

} // namespace numstore
