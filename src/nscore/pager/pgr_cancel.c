#include "numstore/nscore/pager/pager.h"

/******************************************************************************
 * SECTION: pgr_cancel
 * ----------------------------------------------------------------------------
 * @brief Cancel a page that we attempted to write to
 ******************************************************************************/

/*
 * Discard an in-flight page handle without writing changes to disk.
 *
 * For a write handle (PHM_X), the write frame is returned to the pool
 * without copying its contents to the read frame: the mutation is thrown
 * away.  The read frame's wsibling link is cleared so the pool no longer
 * knows a write twin existed.
 *
 * For either handle mode, the read frame's pin is decremented and the
 * handle is reset to PHM_NONE.  The read frame remains in the pool
 * (pinned by other holders or eligible for clock eviction).
 *
 * Used on all error paths to release pages without committing partial
 * changes - the WAL-before-page invariant is never violated because
 * no WAL record is written for cancelled mutations.
 */
void
pgr_cancel (page_h *h)
{
  DBG_ASSERT (page_h, h);
  ASSERT (h->mode == PHM_X || h->mode == PHM_S);
  ASSERT (h->pgr->flags & PW_PRESENT);

  // Cancel write page
  if (h->mode == PHM_X) {
    h->pgw->flags    = 0;
    h->pgr->wsibling = -1;
    h->pgw           = NULL;
    h->mode          = PHM_S;
    spx_unlock_x (&h->pgr->data);
  } else {
    spx_unlock_s (&h->pgr->data);
  }

  h->pgr->pin--;
  h->pgr  = NULL;
  h->mode = PHM_NONE;
}
