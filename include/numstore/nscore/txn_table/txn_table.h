#pragma once

#include "numstore/core/dbl_buffer.h"
#include "numstore/core/error.h"
#include "numstore/core/slab_alloc.h"
#include "numstore/core/stdtypes.h"
#include "numstore/nscore/txn_table/txn.h"

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

struct txn_table
{
  struct i_mem   mem;
  latch          l;
  struct htable *t;

  bool           isfrozen;
};

DEFINE_DBG_ASSERT (struct txn_table, txn_table, t, { ASSERT (t); })

///////////////////////
///// Lifecycle
struct txn_table *txnt_open (struct i_mem mem, error *e);
void txnt_close (struct txn_table *t);
void txnt_crash (struct txn_table *t);

///////////////////////
///// Getters
slsn txnt_max_u_undo_lsn (struct txn_table *t);
u32 txnt_get_size (const struct txn_table *dest);
slsn txnt_min_lsn (struct txn_table *t);

///////////////////////
///// Utilties
typedef void (*txnt_action) (struct txn *t, void *ctx);
void txnt_foreach (const struct txn_table *t, txnt_action action, void *ctx);
bool txnt_equal_ignore_state (struct txn_table *left, struct txn_table *right);
err_t txnt_merge_into (
    struct txn_table  *dest,
    struct txn_table  *src,
    struct dbl_buffer *txn_dest,
    struct slab_alloc *alloc,
    struct i_mem       mem,
    error             *e
);

///////////////////////
///// Main API
bool txn_exists (const struct txn_table *t, txid tid);
void txnt_insert_txn (struct txn_table *t, struct txn *tx);
void txnt_insert_txn_if_not_exists (struct txn_table *t, struct txn *tx);
bool txnt_get (struct txn **dest, struct txn_table *t, txid tid);
void txnt_get_expect (struct txn **dest, struct txn_table *t, txid tid);
void txnt_remove_txn (bool *exists, struct txn_table *t, const struct txn *tx);
void txnt_remove_txn_expect (struct txn_table *t, const struct txn *unsafe_tx);

#ifdef __cplusplus
}
#endif
