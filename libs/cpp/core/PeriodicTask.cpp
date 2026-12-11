#include "PeriodicTask.hpp"

#include "ns_testing.h"

#include <atomic>

namespace numstore {

#ifndef NDEBUG

static void
cpp_periodic_task_tick (void *ctx)
{
  static_cast<std::atomic<int> *> (ctx)->fetch_add (1);
}

TEST (cpp_periodic_task_smoke)
{
  ErrorHandler                err;
  DefaultMemory               mem (err);
  SystemOs                    os = std::move (SystemOs::open (err, mem).value ());
  std::atomic<int>            calls (0);

  Result<PeriodicTask, err_t> r = PeriodicTask::open (err, os);
  test_assert (r.is_ok ());
  PeriodicTask &t = r.value ();

  test_assert (t.start (1, cpp_periodic_task_tick, &calls).is_ok ());
  test_assert (t.running ());
  test_assert (t.get ()->running);

  for (u32 i = 0; i < 2000 && calls.load () == 0; ++i) {
    i_sleep_ms (1);
  }
  test_assert (calls.load () > 0);

  test_assert (t.stop ().is_ok ());
  test_fail_if (t.running ());
}

#endif // NDEBUG

} // namespace numstore
