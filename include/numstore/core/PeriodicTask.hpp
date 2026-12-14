#pragma once

#include "numstore/core/Error.hpp"
#include "numstore/core/os/Os.hpp"
#include "numstore/core/periodic_task.h"
#include "numstore/core/stdtypes.h"

namespace numstore {

class PeriodicTask {
 public:
  PeriodicTask (PeriodicTask &&o);

  ~PeriodicTask ();

  static Result<PeriodicTask, err_t> open (ErrorHandler &error, Os &os);

  Result<void, err_t> start (u64 msec, periodic_task_fn fn, void *ctx);
  Result<void, err_t> stop ();
  bool running () const;

  struct periodic_task *get_c ();

 private:
  PeriodicTask (ErrorHandler &error, Os &os);

  ErrorHandler        *error;
  Os                  *os;
  struct periodic_task task;
};

} // namespace numstore
