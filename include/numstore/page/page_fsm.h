#pragma once

#include "numstore/core/csx_assert.h"
#include "numstore/core/error.h"
#include "numstore/core/platform.h"
#include "numstore/core/stdtypes.h"
#include "numstore/page/page.h"

#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************
 * SECTION: Free Space Map
 ******************************************************************************/

#define FS_BTMP_OFST PG_COMMN_END

#define FS_BTMP_SIZE (NS_PAGE_SIZE - FS_BTMP_OFST)
#define FS_BTMP_NPGS ((p_size)((NS_PAGE_SIZE - FS_BTMP_OFST) * 8))

void fsm_init_empty (page *in);

HEADER_FUNC pgno
pgtofsm (const pgno pg)
{
  const pgno ret = pg / FS_BTMP_NPGS;
  return ret * FS_BTMP_NPGS;
}

HEADER_FUNC p_size
pgtoidx (const pgno pg)
{
  return (p_size)(pg % FS_BTMP_NPGS);
}

////////////////////////////////////////////////////////////
/// GETTERS

HEADER_FUNC const void *
fsm_get_bitmap_imut (const page *p)
{
  DBG_ASSERT (page_base, p);
  return (void *)&p->raw[FS_BTMP_OFST];
}

HEADER_FUNC void *
fsm_get_bitmap_mut (page *p)
{
  DBG_ASSERT (page_base, p);
  return (void *)&p->raw[FS_BTMP_OFST];
}

HEADER_FUNC p_size
fsm_get_bit (const page *p, const p_size idx)
{
  ASSERT (idx < FS_BTMP_NPGS);
  return (((const u8 *)fsm_get_bitmap_imut (p))[idx / 8] >> (idx % 8)) & 1U;
}

HEADER_FUNC sp_size
fsm_next_freebit (const page *p, const p_size frombit)
{
  const void  *data     = fsm_get_bitmap_imut (p);
  const p_size frombyte = frombit / 8;

  // TODO: scan a u64 at a time instead of a byte - this is a linear scan of
  // the whole bitmap on every allocation
  for (p_size byte_i = frombyte; byte_i < FS_BTMP_SIZE; ++byte_i) {
    u8 b = (u8) ~((const u8 *)data)[byte_i];
    if (b == 0) {
      continue;
    }

    if (byte_i == frombyte) {
      b &= (u8) ~((1U << (frombit % 8)) - 1U);
    }

    if (b == 0) {
      continue;
    }

    for (p_size bit = 0; bit < 8; ++bit) {
      if ((b >> bit) & 1U) {
        // Every bit index is below FS_BTMP_NPGS, which fits in sp_size
        return (sp_size)((byte_i * 8) + bit);
      }
    }
  }

  return -1;
}

////////////////////////////////////////////////////////////
/// SETTERS

HEADER_FUNC void
fsm_set_bit (page *p, const p_size idx)
{
  ASSERT (idx < FS_BTMP_NPGS);
  ((u8 *)fsm_get_bitmap_mut (p))[idx / 8] |= (u8)(1U << (idx % 8));
}

HEADER_FUNC void
fsm_clr_bit (page *p, const p_size idx)
{
  ASSERT (idx < FS_BTMP_NPGS);
  ((u8 *)fsm_get_bitmap_mut (p))[idx / 8] &= (u8) ~(1U << (idx % 8));
}

// Validation
err_t fsm_validate_for_db (const page *hl, error *e);

// Utils
void i_log_fsm (int level, const page *t);

#ifdef __cplusplus
}
#endif
