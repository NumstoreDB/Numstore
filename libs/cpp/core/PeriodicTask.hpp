#pragma once

#include "Error.hpp"
#include "ns_periodic_task.h"
#include "os/Os.hpp"

#include <cstring>

namespace numstore {

class PeriodicTask {
 public:
  PeriodicTask (PeriodicTask &&o) : error (o.error), os (o.os)
  {
    ASSERT (!o.task.running);
    std::memcpy (&task, &o.task, sizeof (task));
  }

  PeriodicTask (const PeriodicTask &)            = delete;
  PeriodicTask &operator= (const PeriodicTask &) = delete;

  ~PeriodicTask ()
  {
    (void)stop ();
  }

  static Result<PeriodicTask, err_t>
  open (ErrorHandler &error, Os &os)
  {
    PeriodicTask ret (error, os);
    err_t        code = periodic_task_init (&ret.task, os.get (), error.get ());
    if (code < 0) {
      return Result<PeriodicTask, err_t>::err (code);
    }
    return Result<PeriodicTask, err_t>::ok (std::move (ret));
  }

  Result<void, err_t>
  start (u64 msec, periodic_task_fn fn, void *ctx)
  {
    return error->success (periodic_task_start (&task, msec, fn, ctx, error->get ()));
  }

  Result<void, err_t>
  stop ()
  {
    return error->success (periodic_task_stop (&task, error->get ()));
  }

  bool
  running () const
  {
    return task.running;
  }

  struct periodic_task *
  get ()
  {
    return &task;
  }

 private:
  PeriodicTask (ErrorHandler &error, Os &os) : error (&error), os (&os)
  {
    std::memset (&task, 0, sizeof (task));
  }

  ErrorHandler        *error;
  Os                  *os;
  struct periodic_task task;
};

} // namespace numstore
