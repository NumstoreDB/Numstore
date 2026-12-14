#pragma once

#include "numstore/core/Error.hpp"
#include "numstore/core/csx_assert.h"
#include "numstore/core/stdtypes.h"
#include "numstore/core/stride.h"
#include "numstore/numstore/testing/simulation/NumstoreMeta.hpp"

#include <cstring>
#include <random>
#include <string>

namespace numstore {

class RandomOperationGenerator {
 public:
  RandomOperationGenerator (
      ErrorHandler &error,
      NumstoreMeta &meta,
      b_size        max_nelems,
      t_size        max_tsize
  )
      : error (&error), meta (&meta), max_nelems (max_nelems), max_tsize (max_tsize)
  {
    enabled.fill (true);
  }

  void
  disable (OperationActionType type)
  {
    ASSERT (type < OperationActionType::NSS_AT_LEN);
    enabled[type] = false;
  }

  void
  enable (OperationActionType type)
  {
    ASSERT (type < OperationActionType::NSS_AT_LEN);
    enabled[type] = true;
  }

  // Random operations
  Operation rand_operation ();
  Operation rand_begin ();
  Operation rand_commit ();
  Operation rand_rollback ();
  Operation rand_crash_and_reopen ();
  Operation rand_close_and_reopen ();
  Operation rand_create ();
  Operation rand_switch ();
  Operation rand_delete ();
  Operation rand_insert ();
  Operation rand_remove ();
  Operation rand_read ();
  Operation rand_write ();

 private:
  ErrorHandler                                     *error;
  NumstoreMeta                                     *meta;
  std::array<bool, OperationActionType::NSS_AT_LEN> enabled;
  b_size                                            max_nelems;
  t_size                                            max_tsize;
  std::mt19937                                      gen;
};

} // namespace numstore
