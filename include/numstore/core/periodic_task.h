#pragma once

#include "numstore/core/atomic.h"
#include "numstore/core/error.h"
#include "numstore/core/os/os.h"
#include "numstore/core/stdtypes.h"

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************
 * SECTION: Periodic Task
 * ----------------------------------------------------------------------------
 * @brief A utility for a periodic task that occurs a fixed timer
 *
 * TODO: add a usage example (create, start, request_wake, stop) so callers
 * don't have to read the tests.
 ******************************************************************************/

typedef void (*periodic_task_fn) (void *ctx);

struct periodic_task
{
  // The OS that created the thread, mutex and conds below
  struct i_os      os;
  i_thread         thread;
  i_mutex          mutex;
  i_cond           wake_cond;
  i_cond           done_cond;
  bool             wake_requested;
  bool             done;
  _Atomic (bool)   stop;
  bool             running;
  u64              msec;
  periodic_task_fn fn;
  void            *ctx;
};

err_t periodic_task_init (struct periodic_task *t, struct i_os os, error *e);

err_t periodic_task_start (
    struct periodic_task *t,
    u64                   msec,
    periodic_task_fn      fn,
    void                 *ctx,
    error                *e
);

err_t periodic_task_stop (struct periodic_task *t, error *e);

#ifdef __cplusplus
}
#endif
