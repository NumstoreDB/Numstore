#include "numstore/core/PeriodicTask.hpp"

#include "numstore/core/testing.h"

#include <atomic>
#include <cstring>
#include <utility>

namespace numstore {

PeriodicTask::PeriodicTask (ErrorHandler &error, Os &os) : error (&error), os (&os)
{
  std::memset (&task, 0, sizeof (task));
}

PeriodicTask::PeriodicTask (PeriodicTask &&o) : error (o.error), os (o.os)
{
  ASSERT (!o.task.running);
  std::memcpy (&task, &o.task, sizeof (task));
}

PeriodicTask::~PeriodicTask ()
{
  (void)stop ();
}

Result<PeriodicTask, err_t>
PeriodicTask::open (ErrorHandler &error, Os &os)
{
  PeriodicTask ret (error, os);
  err_t        code = periodic_task_init (&ret.task, os.get_c (), error.get_c ());
  if (code < 0) {
    return Result<PeriodicTask, err_t>::err (code);
  }
  return Result<PeriodicTask, err_t>::ok (std::move (ret));
}

Result<void, err_t>
PeriodicTask::start (u64 msec, periodic_task_fn fn, void *ctx)
{
  return error->success (periodic_task_start (&task, msec, fn, ctx, error->get_c ()));
}

Result<void, err_t>
PeriodicTask::stop ()
{
  return error->success (periodic_task_stop (&task, error->get_c ()));
}

bool
PeriodicTask::running () const
{
  return task.running;
}

struct periodic_task *
PeriodicTask::get_c ()
{
  return &task;
}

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
  test_assert (t.get_c ()->running);

  for (u32 i = 0; i < 2000 && calls.load () == 0; ++i) {
    i_sleep_ms (1);
  }
  test_assert (calls.load () > 0);

  test_assert (t.stop ().is_ok ());
  test_fail_if (t.running ());
}

#endif // NDEBUG

} // namespace numstore
