#pragma once

#include "numstore/core/bytes.h"
#include "numstore/core/csx_assert.h"
#include "numstore/core/error.h"
#include "numstore/core/platform.h"
#include "numstore/core/stdtypes.h"
#include "numstore/page/page.h"

#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************
 * SECTION: var_tail
 ******************************************************************************/

////////////////////////////////////////////////////////////
/////// VAR PAGE TAIL

// OFFSETS and _Static_asserts
#define VT_NEXT_OFST PG_COMMN_END
#define VT_DATA_OFST ((p_size)(VT_NEXT_OFST + sizeof (pgno)))
#define VT_DATA_LEN  (NS_PAGE_SIZE - VT_DATA_OFST)

// Setters
HEADER_FUNC void
vt_set_next (page *p, const pgno pg)
{
  DBG_ASSERT (page_base, p);
  PAGE_SIMPLE_SET_IMPL (p, pg, VT_NEXT_OFST);
}

// Getters
HEADER_FUNC pgno
vt_get_next (const page *p)
{
  DBG_ASSERT (page_base, p);
  PAGE_SIMPLE_GET_IMPL (p, pgno, VT_NEXT_OFST);
}

HEADER_FUNC void
vt_init_empty (page *p)
{
  DBG_ASSERT (page_base, p);
  ASSERT (page_get_type (p) == PG_VAR_TAIL);
  vt_set_next (p, PGNO_NULL);
}

HEADER_FUNC struct bytes
vt_get_bytes (page *p)
{
  DBG_ASSERT (page_base, p);
  return (struct bytes){
      .head = (u8 *)&p->raw[VT_DATA_OFST],
      .len  = NS_PAGE_SIZE - VT_DATA_OFST,
  };
}

HEADER_FUNC struct cbytes
vt_get_bytes_imut (const page *p)
{
  DBG_ASSERT (page_base, p);
  return (struct cbytes){
      .head = (const u8 *)&p->raw[VT_DATA_OFST],
      .len  = NS_PAGE_SIZE - VT_DATA_OFST,
  };
}

// Validation
err_t vt_validate_for_db (const page *p, error *e);

// Utils
void i_log_vt (int level, const page *vp);

#ifdef __cplusplus
}
#endif
