#include "numstore/algorithms/numstore/numstore_algorithms.h"
#include "numstore/algorithms/var/var_algorithms.h"

err_t
numstore_create (
    struct pager       *p,
    struct txn         *tx,
    struct string       name,
    struct type         type,
    struct arena_alloc *valloc,
    struct variable    *var,
    error              *e
)
{
  DBG_ASSERT (pager, p);
  DBG_ASSERT (ns_txn, tx);
  DBG_ASSERT (string, &name);
  DBG_ASSERT (valid_type, &type);
  DBG_ASSERT (arena_alloc, valloc);
  DBG_ASSERT (clean_error, e);

  // Get or create
  struct ns_var_get_or_create_params gparams = {
      .p     = p,
      .tx    = tx,
      .vname = name,
      .type  = &type,
      .alloc = valloc,
  };
  if (ns_var_get_or_create (&gparams, e) < 0) {
    goto theend;
  }

  if (var != NULL) {
    *var = gparams.dest;
  }

theend:
  return error_trace (e);
}
