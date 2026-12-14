#include "numstore/algorithms/numstore/numstore_algorithms.h"
#include "numstore/algorithms/var/var_algorithms.h"
#include "numstore/core/csx_assert.h"
#include "numstore/core/error.h"
#include "numstore/nslang/types/variables.h"

err_t
numstore_get (
    struct pager       *p,
    struct txn         *tx,
    bool                if_exists,
    struct string       name,   // Name of the variable
    struct arena_alloc *valloc, // Allocator for variable in get
    struct variable    *var,    // If not null - save the variable
    error              *e
)
{
  DBG_ASSERT (pager, p);
  DBG_ASSERT (ns_txn, tx);
  DBG_ASSERT (string, &name);
  DBG_ASSERT (arena_alloc, valloc);
  ASSERT (var != NULL);
  DBG_ASSERT (clean_error, e);

  // Get Variable
  struct ns_var_get_params gparams = {
      .p     = p,
      .tx    = tx,
      .vname = name,
      .alloc = valloc,
  };

  err_t err = ns_var_get (&gparams, e);

  // If the variable doesn't exist, it's ok
  if (if_exists && err == ERR_VARIABLE_NE) {
    error_reset (e);
    var->dtype = NULL;
    *var       = (struct variable){0};
    return SUCCESS;
  }

  if (err < 0) {
    return error_trace (e);
  }

  *var = gparams.dest;

  DBG_ASSERT (variable, var);

  return SUCCESS;
}
