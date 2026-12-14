#include "numstore/core/error.h"
#include "numstore/nscore/dpg_table/dirty_page_table.h"
#include "numstore/nscore/lock_table/lock_table.h"
#include "numstore/nscore/pager/page_fixture.h"
#include "numstore/nscore/pager/pager.h"
#include "numstore/nscore/txn_table/txn_table.h"
#include "numstore/nscore/wal/wal.h"
#include "numstore/nscore/wal/wal_record.h"
#include "numstore/page/page.h"

err_t
pgr_release_with_log (
    struct pager            *p,
    page_h                  *h,
    int                      flags,
    struct wal_update_write *record,
    error                   *e
)
{
  (void)flags; // Only read by the assert below, which compiles away in release
  DBG_ASSERT (pager, p);
  ASSERT (h->mode == PHM_X || h->mode == PHM_S);
  ASSERT (h->pgr->flags & PW_PRESENT);

  if (h->mode == PHM_X) {
    lsn page_lsn = 0;

    // Can only save valid pages
    ASSERT (page_validate_for_db (&h->pgw->page, flags | PG_SKIP_CHECKSUM, e) == SUCCESS);

    // A NULL tx means no WAL logging. ARIES redo and undo release this way.
    if (h->tx != NULL) {
      // If no record was supplied, append a physical record
      if (record == NULL) {
        page_lsn = wal_append_update_log (
            p->ww,
            (struct wal_update_write){
                .tid  = h->tx->tid,
                .type = WUP_PHYSICAL,
                .prev = h->tx->data.last_lsn,
                .phys = {
                    .pg   = page_h_pgno (h),
                    .undo = h->pgr->page.raw,
                    .redo = h->pgw->page.raw,
                },
            }
        );
      } else {
        page_lsn = wal_append_update_log (p->ww, *record);
      }

      page_set_page_lsn (page_h_w (h), page_lsn);

      h->tx->data.last_lsn      = page_lsn;
      h->tx->data.undo_next_lsn = page_lsn;
    }

    if (dpgt_add_if_ne (p->dpt, page_h_pgno (h), page_lsn, e) < 0) {
      return error_trace (e);
    }

    memcpy (&h->pgr->page.raw, h->pgw->page.raw, NS_PAGE_SIZE);

    // Hand the write frame back to the pool
    latch_lock (&h->pgw->ctrl);
    h->pgw->flags = 0;
    h->pgw->pin   = 0;
    latch_unlock (&h->pgw->ctrl);

    h->pgw = NULL;

    latch_lock (&h->pgr->ctrl);
    h->pgr->pin--;
    h->pgr->wsibling = -1;
    latch_unlock (&h->pgr->ctrl);

    h->mode = PHM_S;

    spx_unlock_x (&h->pgr->data);
  } else {
    latch_lock (&h->pgr->ctrl);
    h->pgr->pin--;
    latch_unlock (&h->pgr->ctrl);

    spx_unlock_s (&h->pgr->data);
  }

  h->pgr  = NULL;
  h->mode = PHM_NONE;

  return SUCCESS;
}
