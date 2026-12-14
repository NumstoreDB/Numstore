#include "numstore/algorithms/rope/rope_algorithms.h"
#include "numstore/core/csx_assert.h"
#include "numstore/core/error.h"
#include "numstore/core/stdtypes.h"
#include "numstore/core/utils.h"
#include "numstore/nscore/pager/pager.h"
#include "numstore/page/page.h"
#include "numstore/page/page_data_list.h"
#include "numstore/page/page_h.h"
#include "numstore/page/page_inner_node.h"

#include <stdbool.h>

/******************************************************************************
 * SECTION: ns_seek
 * ----------------------------------------------------------------------------
 * @brief Seek to a location on a tree
 ******************************************************************************/

/*
 * Descend the R+Tree to the data-list page containing byte offset [bofst].
 *
 * Starting from the root, the tree is traversed level by level.  At each
 * inner node, in_choose_lidx() identifies the child subtree that contains
 * [bofst] and subtracts the cumulative key total for all preceding subtrees
 * from the remaining offset, so that [bofst] is expressed relative to the
 * chosen subtree.  This is the standard R+Tree prefix-sum descent.
 *
 * If [save_stack] is true, each inner node is pushed onto pstack before
 * following its child; this gives the caller a traversal path for rebalancing
 * without re-reading any pages.  If [save_stack] is false, each inner node
 * is released immediately after the child page is fetched.
 *
 * When the descent lands on a data-list page, lidx is set to
 * MIN(bofst, dl_used()) â€” it saturates at the page's current content length,
 * meaning seeks past EOF land at the end of the last page rather than
 * producing an error.  This is intentional: inserts after EOF are valid.
 */
err_t
ns_seek (struct ns_seek_params *a, error *e)
{
  page_h next = page_h_create ();
  a->pg       = page_h_create ();
  a->sp       = 0;
  a->lidx     = 0;

  if (pgr_get_maybe_writable (
          &a->pg,
          a->tx,
          PG_DATA_LIST | PG_INNER_NODE,
          a->root,
          a->p,
          a->save_stack,
          e
      )
      < 0) {
    goto failed;
  }

  while (true) {
    switch (page_h_type (&a->pg)) {
      case PG_INNER_NODE: {
        // Stack overflow
        if (a->sp == 20) {
          error_causef (e, ERR_RPTREE_PAGE_STACK_OVERFLOW, "page stack overflow (depth 20)");
          goto failed;
        }

        // Make decision
        b_size nleft;
        in_choose_lidx (&a->lidx, &nleft, page_h_ro (&a->pg), a->bofst);
        ASSERT (nleft <= a->bofst);
        a->bofst -= nleft;

        // Fetch that next page
        const pgno npg = in_get_leaf (page_h_ro (&a->pg), a->lidx);
        if (pgr_get_maybe_writable (
                &next,
                a->tx,
                PG_DATA_LIST | PG_INNER_NODE,
                npg,
                a->p,
                a->save_stack,
                e
            )
            < 0) {
          goto failed;
        }

        // Append a->pg to the stack
        if (a->save_stack) {
          a->pstack[a->sp++] = (struct seek_v){
              .pg   = page_h_xfer_ownership (&a->pg),
              .lidx = a->lidx,
          };
        } else {
          if (pgr_release (a->p, &a->pg, PG_INNER_NODE, e) < 0) {
            goto failed;
          }
        }

        // Trade a->pg
        a->pg = page_h_xfer_ownership (&next);
        break;
      }

      case PG_DATA_LIST: {
        const p_size used = dl_used (page_h_ro (&a->pg));
        a->lidx           = (p_size)MIN (a->bofst, used);
        return SUCCESS;
      }

      default: {
        UNREACHABLE (); // LCOV_EXCL_LINE
      }
    }
  }

failed:
  // Release used pages
  pgr_cancel_if_exists (&a->pg);
  pgr_cancel_if_exists (&next);
  for (u32 i = 0; i < a->sp; ++i) {
    pgr_cancel_if_exists (&a->pstack[i].pg);
  }
  a->sp = 0;
  return error_trace (e);
}
