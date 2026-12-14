#include "numstore/algorithms/var/var_algorithms.h"
#include "numstore/core/error.h"
#include "numstore/core/stdtypes.h"
#include "numstore/nscore/pager/pager.h"
#include "numstore/nslang/types/variables.h"
#include "numstore/page/page.h"
#include "numstore/page/page_h.h"

#include <stddef.h>

/*
 * Create a new variable record in the variable hash table.
 *
 * Uses ns_find_var_page() in FP_CREATE mode to allocate a fresh PG_VAR_PAGE
 * in the correct hash-chain bucket.  The page is then initialised with the
 * variable's name, type, and zero nbytes/rpt_root (no data yet).
 *
 * Returns ERR_DUPLICATE_VARIABLE if a variable with this name already exists.
 */
spgno
ns_var_create (struct pager *p, struct txn *tx, struct string vname, struct type *type, error *e)
{
  DBG_ASSERT (pager, p);
  DBG_ASSERT (ns_txn, tx);

  page_h                         cur     = page_h_create ();

  struct ns_find_var_page_params fparams = {
      .tx    = tx,
      .p     = p,
      .alloc = NULL,

      .vname = vname,
      .dvar  = NULL,
      .mode  = FP_CREATE,

      .hpos  = 0,
      .prev  = NULL,
      .cur   = &cur,
  };

  if (ns_find_var_page (&fparams, e) < 0) {
    goto failed;
  }

  struct variable var = {
      .vname    = vname,
      .dtype    = type,
      .nbytes   = 0,
      .rpt_root = PGNO_NULL,
  };

  struct ns_write_var_page_params write_params = {
      .p   = p,
      .tx  = tx,

      .vp  = &cur,
      .var = &var,
  };

  if (ns_write_var_page (&write_params, e) < 0) {
    goto failed;
  }

  if (pgr_release (p, &cur, PG_VAR_PAGE, e) < 0) {
    goto failed;
  }

  return SUCCESS;

failed:

  pgr_cancel_if_exists (&cur);

  return error_trace (e);
}
