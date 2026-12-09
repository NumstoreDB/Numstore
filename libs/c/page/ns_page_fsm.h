/// Copyright 2026 Theo Lincke
///
/// Licensed under the Apache License, Version 2.0 (the "License");
/// you may not use this file except in compliance with the License.
/// You may obtain a copy of the License at
///
///     http://www.apache.org/licenses/LICENSE-2.0
///
/// Unless required by applicable law or agreed to in writing, software
/// distributed under the License is distributed on an "AS IS" BASIS,
/// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
/// See the License for the specific language governing permissions and
/// limitations under the License.

#ifndef NS_PAGE_FSM_H
#define NS_PAGE_FSM_H

#include "ns_csx_assert.h"
#include "ns_error.h"
#include "ns_page.h"
#include "ns_platform.h"
#include "ns_stdtypes.h"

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

#endif
