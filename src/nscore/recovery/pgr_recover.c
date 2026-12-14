#include "numstore/core/error.h"
#include "numstore/nscore/dpg_table/dirty_page_table.h"
#include "numstore/nscore/pager/pager.h"
#include "numstore/nscore/recovery/pager_recovery.h"

/*
 * Entry point for ARIES crash recovery.
 *
 * Marks PGR_ISRESTARTING for the duration of recovery. This no longer gates
 * the WAL-before-page flush in pgr_flush() - undo appends CLRs, so the rule
 * holds during recovery too.  Runs the three phases in order and frees the
 * aries_ctx on completion, whether or not an error occurred.
 */
static err_t
pgr_restart (struct pager *p, struct aries_ctx *ctx, error *e)
{
  DBG_ASSERT (pager, p);
  p->flags |= PGR_ISRESTARTING;

  // ANALYSIS
  if (pgr_restart_analysis (p, ctx, e) < 0) {
    goto theend;
  }

  if (ctx->redo_lsn != LSN_NULL) {
    // REDO
    if (pgr_restart_redo (p, ctx, e) < 0) {
      goto theend;
    }

    // UNDO
    if (pgr_restart_undo (p, ctx, e) < 0) {
      goto theend;
    }
  }

  // TODO: ARIES takes a checkpoint right after restart (section 6). Recovery
  // leaves that to the periodic checkpoint thread for now, because
  // pgr_deletion_blocking_checkpoint is static to ns_pgr_checkpoint.c.

theend:
  // Runs on failure too. A merge failure is recorded in [e] and returned below.
  (void)dpgt_merge_into (p->dpt, ctx->dpt, e);
  aries_ctx_free (ctx);
  p->flags &= ~PGR_ISRESTARTING;

  return error_trace (e);
}

err_t
pgr_recover (struct pager *p, error *e)
{
  DBG_ASSERT (pager, p);

  struct aries_ctx ctx;
  if (aries_ctx_create (&ctx, p->mem, e) < 0) {
    return error_trace (e);
  }

  if (pgr_restart (p, &ctx, e) < 0) {
    return error_trace (e);
  }

  // Start transactions one past maximum txid
  atomic_store (&p->next_tid, ctx.max_tid + 1);

  return SUCCESS;
}
