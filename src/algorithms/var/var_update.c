#include "numstore/algorithms/var/var_algorithms.h"
#include "numstore/core/csx_assert.h"
#include "numstore/core/error.h"
#include "numstore/core/stdtypes.h"
#include "numstore/nscore/pager/pager.h"
#include "numstore/page/page.h"
#include "numstore/page/page_h.h"
#include "numstore/page/page_var_page.h"

#include <stddef.h>

/*
 * Update rpt_root and nbytes on a variable page addressed by page number.
 *
 * Used when the caller already holds the variable page's pgno from an
 * earlier _find_var_page() call, avoiding a second hash-chain traversal.
 */
err_t
ns_var_update_by_var_root (
    struct pager *p,
    struct txn   *tx,
    pgno          root,
    pgno          newpg,
    b_size        nbytes,
    error        *e
)
{
  DBG_ASSERT (pager, p);
  DBG_ASSERT (ns_txn, tx);

  page_h cur = page_h_create ();

#ifdef EXPERIMENTAL_HIERARCHIAL_TXNS
  // Lock the variable hash table
  if (lockt_lock (p->lt, lock_page (root), LM_X, tx, e) < 0) {
    goto failed;
  }
#endif

  if (pgr_get_writable (&cur, tx, PG_VAR_PAGE, root, p, e) < 0) {
    goto failed;
  }

  vp_set_root (page_h_w (&cur), newpg);
  vp_set_nbytes (page_h_w (&cur), nbytes);

  if (pgr_release (p, &cur, PG_VAR_PAGE, e) < 0) {
    goto failed;
  }

  goto failed;

failed:
  if (error_trace (e) < 0) {
    return error_trace (e);
  }
  return SUCCESS;
}
