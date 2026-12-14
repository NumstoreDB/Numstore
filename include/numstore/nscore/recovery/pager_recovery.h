#pragma once

#include "numstore/core/arena_alloc.h"
#include "numstore/core/dbl_buffer.h"
#include "numstore/core/error.h"
#include "numstore/core/slab_alloc.h"
#include "numstore/core/stdtypes.h"
#include "numstore/nscore/dpg_table/dirty_page_table.h"
#include "numstore/nscore/pager/pager.h"
#include "numstore/nscore/txn_table/txn_table.h"
#include "numstore/page/page_h.h"

#ifdef __cplusplus
extern "C" {
#endif

struct aries_ctx
{
  /**
   * At the end of the analysis phase,
   * this is the minimum recovery lsn
   *
   * It is the lsn the redo pass starts reading from in
   * the restart phase on recovery
   */
  lsn                redo_lsn;

  /**
   * We keep track of the maximum transaction id that
   * we see in the database in order to pick up where we left
   * off
   */
  txid               max_tid;

  /**
   * These are the reconstruction of the active
   * transaction table and the dirty page table
   * while we run recovery.
   *
   * They are ephemeral and will be destroyed at the
   * end of recovery. Then the pager will create
   * them again because we're in a clean state
   */
  struct txn_table  *txt;
  struct dpg_table  *dpt;

  /**
   * While we scan through the log, we'll
   * be adding transactions to the transaction table
   * and we need a place to allocate / put those transactions
   * (normally we do it on the stack)
   */
  struct dbl_buffer  txn_ptrs;
  struct slab_alloc  alloc;
  struct arena_alloc backing_alloc;
};

///////////////////////
///// Lifecycle
err_t aries_ctx_create (struct aries_ctx *dest, struct i_mem mem, error *e);
void aries_ctx_free (struct aries_ctx *ctx);
struct txn *aries_ctx_txn_alloc (struct aries_ctx *ctx, error *e);

///////////////////////
///// Primary API
err_t pgr_restart_analysis (struct pager *p, struct aries_ctx *ctx, error *e);
err_t pgr_restart_redo (struct pager *p, struct aries_ctx *ctx, error *e);
err_t pgr_restart_undo (struct pager *p, struct aries_ctx *ctx, error *e);
err_t pgr_recover (struct pager *p, error *e);

err_t pgr_detect_wal_and_recover (struct pager *p, error *e);

#ifdef __cplusplus
}
#endif
