#include "numstore/algorithms/rope/rope_algorithms.h"
#include "numstore/core/error.h"
#include "numstore/core/stdtypes.h"
#include "numstore/nscore/pager/pager.h"
#include "numstore/page/page.h"
#include "numstore/page/page_h.h"
#include "numstore/page/page_inner_node.h"

#include <stdbool.h>

i32
ns_get_number_of_layers (struct pager *p, pgno root, error *e)
{
  if (root == PGNO_NULL) {
    return 0;
  }

  page_h cur  = page_h_create ();
  i32    ret  = 0;
  pgno   next = root;

  while (true) {
    if (pgr_get (&cur, PG_INNER_NODE | PG_DATA_LIST, next, p, e) < 0) {
      goto failed;
    }

    ret++;

    if (page_h_type (&cur) == PG_DATA_LIST) {
      if (pgr_release (p, &cur, PG_DATA_LIST, e) < 0) {
        goto failed;
      }
      return ret;
    }
    if (page_h_type (&cur) == PG_INNER_NODE) {
      next = in_get_leaf (page_h_ro (&cur), 0);
      if (pgr_release (p, &cur, PG_DATA_LIST, e) < 0) {
        goto failed;
      }
    }
  }

  return ret;

failed:
  pgr_cancel_if_exists (&cur);
  return error_trace (e);
}

/******************************************************************************
 * SECTION: Utils
 ******************************************************************************/

/**
i32
ns_get_length_to_the_right_of (struct pager *p, pgno pg, error *e)
{
  if (pg == PGNO_NULL)
  {
    return 0;
  }

  page_h cur = page_h_create ();
  i32    ret = 1;

  if (pgr_get (&cur, PG_INNER_NODE | PG_DATA_LIST, pg, p, e) < 0)
  {
    goto failed;
  }

  // Scan Right
  while (true)
  {
    pgno next = dlgt_get_next (page_h_ro (&cur));
    if (pgr_release (p, &cur, PG_INNER_NODE | PG_DATA_LIST, e) < 0)
    {
      goto failed;
    }

    if (next == PGNO_NULL)
    {
      break;
    }
    else
    {
      ret++;

      if (pgr_get (&cur, PG_INNER_NODE | PG_DATA_LIST, next, p, e) < 0)
      {
        goto failed;
      }
    }
  }
  return ret;

failed:
  pgr_cancel_if_exists ( &cur);
  return error_trace (e);
}

i32
ns_get_length_to_the_left_of (struct pager *p, pgno pg, error *e)
{
  if (pg == PGNO_NULL)
  {
    return 0;
  }

  page_h cur = page_h_create ();
  i32    ret = 1;

  if (pgr_get (&cur, PG_INNER_NODE | PG_DATA_LIST, pg, p, e) < 0)
  {
    goto failed;
  }

  // Scan left
  while (true)
  {
    pgno next = dlgt_get_prev (page_h_ro (&cur));
    if (pgr_release (p, &cur, PG_INNER_NODE | PG_DATA_LIST, e) < 0)
    {
      goto failed;
    }

    if (next == PGNO_NULL)
    {
      break;
    }
    else
    {
      ret++;

      if (pgr_get (&cur, PG_INNER_NODE | PG_DATA_LIST, next, p, e) < 0)
      {
        goto failed;
      }
    }
  }
  return ret;

failed:
  pgr_cancel_if_exists ( &cur);
  return error_trace (e);
}

i32
ns_get_length_of_layer_that_contains_node (struct pager *p, pgno pg, error *e)
{
  if (pg == PGNO_NULL)
  {
    return 0;
  }

  i32 left = ns_get_length_to_the_left_of (p, pg, e);
  if (left < 0)
  {
    return left;
  }

  i32 right = ns_get_length_to_the_left_of (p, pg, e);
  if (right < 0)
  {
    return right;
  }

  return left + right + 1;
}
*/
