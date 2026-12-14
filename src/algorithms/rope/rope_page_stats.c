#include "numstore/algorithms/rope/rope_algorithms.h"
#include "numstore/core/csx_assert.h"
#include "numstore/core/error.h"
#include "numstore/core/stdtypes.h"
#include "numstore/nscore/pager/page_fixture.h"
#include "numstore/nscore/pager/pager.h"
#include "numstore/page/page.h"
#include "numstore/page/page_delegate.h"
#include "numstore/page/page_h.h"

#include <stdbool.h>

err_t
ns_rope_page_stats (struct pager *p, struct rope_page_stats *dest, pgno pg, error *e)
{
  DBG_ASSERT (pager, p);
  ASSERT (dest);
  ASSERT (pg != PGNO_NULL);

  page_h cur = page_h_create ();

  if (pgr_get (&cur, PG_INNER_NODE | PG_DATA_LIST, pg, p, e) < 0) {
    return error_trace (e);
  }

  struct rope_page_stats res = {
      .type    = page_h_type (&cur),
      .pg      = pg,
      .tracked = dlgt_get_size (page_h_ro (&cur)),
      .npg     = dlgt_get_next (page_h_ro (&cur)),
      .ppg     = dlgt_get_prev (page_h_ro (&cur)),
      .is_root = dlgt_is_root (page_h_ro (&cur)),
      .len     = dlgt_get_len (page_h_ro (&cur)),
      .cap     = dlgt_get_max_len (page_h_ro (&cur)),
  };

  if (pgr_release (p, &cur, dest->type, e) < 0) {
    pgr_cancel (&cur);
    return error_trace (e);
  }

  *dest = res;

  return SUCCESS;
}
