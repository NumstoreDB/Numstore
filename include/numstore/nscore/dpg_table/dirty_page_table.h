#pragma once

#include "numstore/core/error.h"
#include "numstore/core/htable.h"
#include "numstore/core/os/malloc.h"
#include "numstore/core/slab_alloc.h"
#include "numstore/core/stdtypes.h"

#ifdef __cplusplus
extern "C" {
#endif

struct dpg_table
{
  struct i_mem      mem;
  struct htable    *t;
  struct slab_alloc alloc;
};

DEFINE_DBG_ASSERT (struct dpg_table, dirty_pg_table, d, {
  ASSERT (d);
  ASSERT (d->t);
})

///////////////////////
///// Lifecycle
struct dpg_table *dpgt_open (struct i_mem mem, error *e);
void dpgt_close (struct dpg_table *t);
void dpgt_crash (struct dpg_table *t);

///////////////////////
///// Utilities
err_t dpgt_merge_into (struct dpg_table *dest, struct dpg_table *src, error *e);
bool dpgt_equal (struct dpg_table *left, struct dpg_table *right);
typedef void (*dpgt_action) (pgno pg, lsn rec_lsn, void *ctx);
void dpgt_foreach (const struct dpg_table *t, dpgt_action action, void *ctx);

///////////////////////
///// Getters
u32 dpgt_get_size (const struct dpg_table *d);
lsn dpgt_min_rec_lsn (struct dpg_table *d);

///////////////////////
///// Main API
bool dpgt_exists (const struct dpg_table *t, pgno pg);
err_t dpgt_upsert (struct dpg_table *t, pgno pg, lsn rec_lsn, error *e);
err_t dpgt_add_if_ne (struct dpg_table *t, pgno pg, lsn rec_lsn, error *e);
bool dpgt_get (lsn *dest, struct dpg_table *t, pgno pg);
void dpgt_remove_expect (struct dpg_table *t, pgno pg);
void dpgt_update (struct dpg_table *t, pgno pg, lsn new_rec_lsn);

#ifdef __cplusplus
}
#endif
