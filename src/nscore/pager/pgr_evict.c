#include "numstore/core/error.h"
#include "numstore/nscore/pager/page_fixture.h"
#include "numstore/nscore/pager/pager.h"
#include "numstore/page/page.h"

err_t
pgr_evict_unsafe (struct pager *p, struct page_frame *mp, error *e)
{
  DBG_ASSERT (pager, p);
  ASSERT (mp->flags & PW_PRESENT);
  ASSERT (!(mp->flags & PW_X));
  ASSERT (mp->pin == 0);

  // Caller holds mp->ctrl, so use the unsafe (no-latch) flush variant
  if (pgr_flush_unsafe (p, mp, e) < 0) {
    goto failed;
  }

  ht_delete_expect_idx (&p->pgno_to_value, NULL, mp->page.pg);
  mp->flags = 0;

  return SUCCESS;

failed:
  return error_trace (e);
}
