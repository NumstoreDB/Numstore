#pragma once

#include "numstore/core/csx_assert.h"
#include "numstore/core/error.h"
#include "numstore/core/gr_lock.h"
#include "numstore/core/htable.h"
#include "numstore/core/latch.h"
#include "numstore/core/os/malloc.h"
#include "numstore/core/os/os.h"
#include "numstore/core/slab_alloc.h"
#include "numstore/nscore/lock_table/lt_lock.h"
#include "numstore/nscore/txn_table/txn.h"

#ifdef __cplusplus
extern "C" {
#endif

struct lockt
{
  struct i_os       os;         // The OS every gr_lock in the table is built on
  struct slab_alloc lock_alloc; // Allocate gr locks
  struct htable    *table;      // The table of locks
  latch             l;          // Latch for modifications
};

DEFINE_DBG_ASSERT (struct lockt, lockt, t, {
  ASSERT (t);
  ASSERT (t->table);
})

///////////////////////
///// Lifecycle
err_t lockt_init (struct lockt *t, struct i_mem mem, struct i_os os, error *e);
void lockt_destroy (struct lockt *t);

HEADER_FUNC struct lockt *
lockt_create (struct i_mem mem, struct i_os os, error *e)
{
  struct lockt *lt = (struct lockt *)mem.table->malloc (mem.self, 1, sizeof *lt, e);
  if (lt == NULL) {
    return NULL;
  }
  if (lockt_init (lt, mem, os, e) < 0) {
    mem.table->free (mem.self, lt);
    return NULL;
  }
  return lt;
}

// Undoes lockt_create: destroys the table and frees the struct itself
HEADER_FUNC void
lockt_free (struct lockt *lt, struct i_mem mem)
{
  lockt_destroy (lt);
  mem.table->free (mem.self, lt);
}

///////////////////////
///// Utilities
void i_log_lockt (int log_level, struct lockt *t);

///////////////////////
///// Primary api
err_t lockt_lock (
    struct lockt  *t,
    struct lt_lock lock,
    enum lock_mode mode,
    struct txn    *tx,
    error         *e
);
void lockt_unlock (struct lockt *t, struct lt_lock lock, enum lock_mode mode);
void lockt_unlock_tx (struct lockt *t, struct txn *tx);

#ifdef __cplusplus
}
#endif
