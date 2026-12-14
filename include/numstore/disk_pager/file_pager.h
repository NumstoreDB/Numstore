/**
 * @file
 * @brief A File pager reads and writes pages to disk
 *
 * As opposed to the pager, the file pager is a dumb pager
 * it just reads and writes data directly to the disk
 */

#pragma once

#include "numstore/core/error.h"
#include "numstore/core/os/malloc.h"
#include "numstore/core/os/os.h"
#include "numstore/core/stdtypes.h"

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************
 * SECTION: File Pager
 * ----------------------------------------------------------------------------
 * @brief concrete os_pager backed by a single OS file
 *
 * file_pager embeds struct os_pager as its first member so it can be used
 * anywhere an struct os_pager * is expected via a simple pointer cast.
 *
 * Callers that need a generic handle should call:
 *
 *   struct os_pager *fp = fpgr_open_os(path, e);
 *
 * Callers that need the concrete type (e.g. tests probing internal state)
 * may use fpgr_open() which returns struct file_pager *.
 *
 ******************************************************************************/

struct file_pager;

struct file_pager *fpgr_open (
    const char  *dbname,
    struct i_mem mem,
    struct i_os  os,
    u32          header_len,
    error       *e
);

err_t fpgr_close (struct file_pager *f, error *e);
err_t fpgr_reset (struct file_pager *f, error *e);
bool fpgr_isnew (struct file_pager *f);

p_size fpgr_get_npages (const struct file_pager *fp);
err_t fpgr_extend (struct file_pager *p, pgno dest, error *e);
err_t fpgr_read (struct file_pager *p, u8 *dest, pgno pgno, error *e);
err_t fpgr_write (struct file_pager *p, const u8 *src, pgno pgno, error *e);
err_t fpgr_write_header (struct file_pager *p, const u8 *src, u32 ofst, u32 size, error *e);

err_t fpgr_read_header (struct file_pager *p, u8 *dest, u32 ofst, u32 size, error *e);

err_t fpgr_crash (struct file_pager *p, error *e);
#ifdef __cplusplus
}
#endif
