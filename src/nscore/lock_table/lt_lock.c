#include "numstore/nscore/lock_table/lt_lock.h"

#include "numstore/core/csx_assert.h"
#include "numstore/core/htable.h"

#include <string.h>

u32
lt_lock_key (const struct lt_lock lock)
{
  char     hcode[sizeof (union lt_lock_data) + sizeof (u8)];
  u32      hcodelen = 0;
  const u8 _type    = lock.type;

  hcodelen += memcpy_inc (&hcode[hcodelen], &_type, sizeof (_type));

  switch (lock.type) {
    case LOCK_DB: {
      break;
    }
    case LOCK_PAGE: {
      pgno pg = lock.data.pg;
      hcodelen += memcpy_inc (&hcode[hcodelen], &pg, sizeof (pg));
      break;
    }
  }

  const struct string lock_type_hcode = {
      .data = hcode,
      .len  = hcodelen,
  };

  return fnv1a_hash (lock_type_hcode);
}

/**
 * Get the parent lock (heirarchial locking)
 */
bool
get_parent (struct lt_lock *parent, const struct lt_lock lock)
{
  switch (lock.type) {
    case LOCK_DB: {
      return false;
    }
    case LOCK_PAGE: {
      *parent = lock_db ();
      return true;
    }
  }

  UNREACHABLE ();
}

bool
lt_lock_equal (const struct lt_lock left, const struct lt_lock right)
{
  if (left.type != right.type) {
    return false;
  }

  switch (left.type) {
    case LOCK_DB: {
      return true;
    }
    case LOCK_PAGE: {
      return left.data.pg == right.data.pg;
    }
  }
  UNREACHABLE ();
}
