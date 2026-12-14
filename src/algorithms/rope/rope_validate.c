#include "numstore/algorithms/rope/rope_algorithms.h"
#include "numstore/core/csx_assert.h"
#include "numstore/core/error.h"
#include "numstore/core/stdtypes.h"
#include "numstore/nscore/pager/page_fixture.h"
#include "numstore/nscore/pager/pager.h"

#include <stdbool.h>

err_t
ns_rope_validate (struct pager *p, pgno root, error *e)
{
  DBG_ASSERT (pager, p);

  if (root == PGNO_NULL) {
    return SUCCESS;
  }

  // Get all the layer page numbers
  pgno  layers[20];
  spgno nlayers = ns_rope_get_layers (p, layers, root, e);
  if (nlayers < 0) {
    return error_trace (e);
  }
  ASSERT (nlayers > 0);

  // For each inner node layer - validate it:
  for (u32 i = 0; i < nlayers - 1; ++i) {
    if (ns_rope_in_validate_pgno (p, layers[i], e) < 0) {
      return error_trace (e);
    }
  }

  // For the final data list layer - validate it
  sb_size blen = ns_rope_dl_scan_blen_pgno (p, layers[nlayers - 1], e);
  if (blen < 0) {
    return error_trace (e);
  }

  // Get root page stats
  struct rope_page_stats stats;
  if (ns_rope_page_stats (p, &stats, layers[0], e) < 0) {
    return error_trace (e);
  }

  if ((b_size)blen != stats.tracked) {
    return error_causef (
        e,
        ERR_CORRUPT,
        "Bottom layer has: %" PRb_size " bytes while root has: %" PRb_size " bytes",
        blen,
        stats.tracked
    );
  }

  return SUCCESS;
}
