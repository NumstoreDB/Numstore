#include "numstore/algorithms/var/var_algorithms.h"
#include "numstore/core/arena_alloc.h"
#include "numstore/core/bytes.h"
#include "numstore/core/csx_assert.h"
#include "numstore/core/error.h"
#include "numstore/core/serial.h"
#include "numstore/core/stdtypes.h"
#include "numstore/core/string.h"
#include "numstore/core/utils.h"
#include "numstore/nscore/pager/pager.h"
#include "numstore/nslang/types/types.h"
#include "numstore/nslang/types/variables.h"
#include "numstore/page/page.h"
#include "numstore/page/page_delegate.h"
#include "numstore/page/page_h.h"
#include "numstore/page/page_var_page.h"

#include <string.h>

static err_t
ns_write_var_page_advance (struct ns_write_var_page_params *params, error *e)
{
  page_h next = page_h_create ();

  // Create a tail page
  if (pgr_new (&next, params->p, params->tx, PG_VAR_TAIL, e) < 0) {
    goto failed;
  }

  // Link with the existing page
  dlgtovlink (page_h_w (params->vp), page_h_w (&next));

  if (pgr_release (params->p, params->vp, PG_VAR_PAGE | PG_VAR_TAIL, e) < 0) {
    goto failed;
  }

  // And transfer next to current page
  page_h_xfer_ownership_ptr (params->vp, &next);

failed:
  return error_trace (e);
}

/*
 * Serialise a variable record into a PG_VAR_PAGE (plus any overflow tails).
 *
 * The inverse of _read_var_page.  The fixed-size fields (next, ovnext, vlen,
 * tlen, rpt_root, nbytes) are stamped into the page header first.  Then the
 * variable-length name and serialised type bytes are written sequentially
 * into the page's data area; overflow pages are allocated on demand via
 * write_var_page_advance() whenever the current page is full.
 *
 * On return, params->vp is re-wound to the original head page (the caller
 * still holds the page in write mode from before the call).
 */
err_t
ns_write_var_page (struct ns_write_var_page_params *params, error *e)
{
  ASSERT (params->vp->mode == PHM_X);
  ASSERT (page_h_type (params->vp) == PG_VAR_PAGE);
  ASSERT (params->tx);

  // Serialize dtype
  ALLOC_INIT (temp);

  // The serialized data
  u16 tlen;
  if (type_get_serial_size (&tlen, params->var->dtype, e) < 0) {
    return error_trace (e);
  }
  u8 *dtype_serialized = arena_malloc (&temp, tlen, 1, e);

  if (dtype_serialized == NULL) {
    return error_trace (e);
  }

  struct serializer srlzr = srlizr_create (dtype_serialized, tlen);
  type_serialize (&srlzr, params->var->dtype);

  pgno start = page_h_pgno (params->vp);

  // Set the simple stuff
  vp_set_next (page_h_w (params->vp), PGNO_NULL);
  vp_set_ovnext (page_h_w (params->vp), PGNO_NULL);
  vp_set_vlen (page_h_w (params->vp), params->var->vname.len);
  vp_set_tlen (page_h_w (params->vp), tlen);
  vp_set_root (page_h_w (params->vp), params->var->rpt_root);
  vp_set_nbytes (page_h_w (params->vp), params->var->nbytes);

  // The bytes iterator - available bytes to write to
  struct bytes head     = dlgt_get_bytes (page_h_w (params->vp));

  // Total number of variable and type bytes written so far
  p_size       vwritten = 0;
  p_size       twritten = 0;

  // First, write the variable name
  p_size       lwritten = 0; // Local number of bytes written so far - resets on every
                             // new page
  while (vwritten < params->var->vname.len) {
    // Advance forward one new node and reset local written and head
    if (lwritten == head.len) {
      if (ns_write_var_page_advance (params, e) < 0) {
        goto failed;
      }
      lwritten = 0;
      head     = dlgt_get_bytes (page_h_w (params->vp));
    }

    // MIN(available to write to, available to read from)
    u16 next = MIN (head.len - lwritten, params->var->vname.len - vwritten);
    ASSERT (next > 0);

    // Do the write and increment pointers
    memcpy (&head.head[lwritten], &params->var->vname.data[vwritten], next);
    vwritten += next;
    lwritten += next;
  }

  // Then, write the type (pretty much the same algorithm)
  while (twritten < tlen) {
    // Advance forward one new node and reset local written and head
    if (lwritten == head.len) {
      if (ns_write_var_page_advance (params, e) < 0) {
        goto failed;
      }
      lwritten = 0;
      head     = dlgt_get_bytes (page_h_w (params->vp));
    }

    // MIN(available to write to, available to read from)
    u16 next = MIN (head.len - lwritten, tlen - twritten);
    ASSERT (next > 0);

    // Do the write and increment pointers
    memcpy (&head.head[lwritten], &dtype_serialized[twritten], next);
    twritten += next;
    lwritten += next;
  }

  /**
   * After we're done writing - we need to reset
   * params->vp to the starting (variable) page
   * to be considerate of the caller
   *
   * This might be an extra call that I could end up
   * removing - it's kind of bad practice
   */
  if (page_h_pgno (params->vp) != start) {
    // Release the tail (must be a tail because we're not at the starting page)
    if (pgr_release (params->p, params->vp, PG_VAR_TAIL, e) < 0) {
      goto theend;
    }

    // Get the starting node
    if (pgr_get (params->vp, PG_VAR_PAGE, start, params->p, e) < 0) {
      goto theend;
    }
  } else {
    // Release and get the page in read mode
    if (pgr_release (params->p, params->vp, PG_VAR_PAGE, e) < 0) {
      goto theend;
    }
    if (pgr_get (params->vp, PG_VAR_PAGE, start, params->p, e) < 0) {
      goto theend;
    }
  }

theend:
  ALLOC_CLOSE (temp);
  return error_trace (e);

failed:
  ALLOC_CLOSE (temp);
  return error_trace (e);
}
