#include "numstore/core/testing.h"
#include "numstore/nscore/pager/page_fixture.h"
#include "numstore/nscore/pager/pager.h"

void
i_log_page_table (const int log_level, bool only_present, struct pager *p)
{
  DBG_ASSERT (pager, p);

  for (u32 i = 0; i < MEMORY_PAGE_LEN; ++i) {
    const struct page_frame *mp = &p->pages[i];
    if (mp->flags & PW_PRESENT) {
      i_log_printf (
          log_level,
          "%" PRIu32 " |(PAGE)    pg: %" PRpgno " pin: %" PRIu32
          " access: %d dirty: %d present: %d "
          "sibling: %" PRId32 " type: %d data: %u ctrl: %d|\n",
          i,
          mp->page.pg,
          mp->pin,
          (mp->flags & PW_ACCESS) != 0,
          dpgt_exists (p->dpt, mp->page.pg),
          (mp->flags & PW_PRESENT) != 0,
          mp->wsibling,
          page_get_type (&mp->page),
          mp->data,
          mp->ctrl
      );
    } else if (!only_present) {
      i_log_printf (log_level, "%" PRIu32 " | |\n", i);
    }
  }
}

#ifndef NDEBUG
TEST (i_log_page_table)
{
  struct pgr_fixture f;
  pgr_fixture_create (&f, &ctx->e);

  page_h a = page_h_create ();
  pgr_new (&a, f.p, &f.tx, PG_DATA_LIST, &ctx->e);
  dl_make_valid (page_h_w (&a));
  pgr_release (f.p, &a, PG_DATA_LIST, &ctx->e);

  i_log_page_table (LOG_INFO, false, f.p);

  pgr_fixture_teardown (&f, &ctx->e);
}
#endif
