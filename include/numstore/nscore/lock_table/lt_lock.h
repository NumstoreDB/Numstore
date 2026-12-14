#pragma once

#include "numstore/core/platform.h"
#include "numstore/core/stdtypes.h"

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

enum lt_lock_type
{
  LOCK_DB,
  LOCK_PAGE, // -> LOCK_DB
};

union lt_lock_data {
  pgno pg;
};

struct lt_lock
{
  enum lt_lock_type  type;

  union lt_lock_data data;
};

u32 lt_lock_key (struct lt_lock lock);
bool lt_lock_equal (struct lt_lock left, struct lt_lock right);
bool get_parent (struct lt_lock *parent, struct lt_lock lock);

///////////////////// Constructors

HEADER_FUNC struct lt_lock
lock_create (const enum lt_lock_type type, const union lt_lock_data data)
{
  return (struct lt_lock){
      .type = type,
      .data = data,
  };
}

HEADER_FUNC struct lt_lock
lock_db (void)
{
  return lock_create (LOCK_DB, (union lt_lock_data){0});
}

HEADER_FUNC struct lt_lock
lock_page (pgno pg)
{
  return lock_create (LOCK_PAGE, (union lt_lock_data){.pg = pg});
}

#ifdef __cplusplus
}
#endif
