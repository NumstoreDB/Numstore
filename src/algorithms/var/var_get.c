#include "numstore/algorithms/var/var_algorithms.h"
#include "numstore/core/error.h"
#include "numstore/nscore/pager/pager.h"
#include "numstore/page/page.h"
#include "numstore/page/page_h.h"

#include <stdbool.h>
#include <stddef.h>

err_t
ns_var_get (struct ns_var_get_params *params, error *e)
{
  page_h                         cur     = page_h_create ();

  struct ns_find_var_page_params fparams = {
      .p     = params->p,
      .tx    = params->tx,
      .alloc = params->alloc,

      .vname = params->vname,
      .dvar  = &params->dest,
      .mode  = FP_FIND,

      .prev  = NULL,
      .cur   = &cur,
  };

  if (ns_find_var_page (&fparams, e) < 0) {
    goto theend;
  }

  struct ns_read_var_page_params rparams = {
      .p          = params->p,
      .tx         = params->tx,

      .vp         = &cur,
      .alloc      = params->alloc,

      .matches    = true,
      .check      = NULL,

      .dest       = &params->dest,

      .save_vname = false,
      .save_type  = true,
  };
  if (ns_read_var_page (&rparams, e) < 0) {
    goto theend;
  }

  // TODO: validate the variable read from disk (type and size) so a corrupt
  // var page is reported instead of returned

  if (pgr_release (params->p, &cur, PG_VAR_PAGE, e) < 0) {
    goto theend;
  }

theend:
  pgr_cancel_if_exists (&cur);

  return error_trace (e);
}
