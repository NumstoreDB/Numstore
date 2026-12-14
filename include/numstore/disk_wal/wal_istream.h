#pragma once

#include "numstore/core/error.h"
#include "numstore/core/latch.h"
#include "numstore/core/os/malloc.h"
#include "numstore/core/os/os.h"

#ifdef __cplusplus
extern "C" {
#endif

struct wal_istream
{
  struct i_mem mem;
  struct i_os  os;
  i_file       fd;
  lsn          curlsn;
  lsn          lsnidx;

  latch        l;
};

struct wal_istream *walis_open (const char *fname, struct i_mem mem, struct i_os os, error *e);
err_t walis_close (struct wal_istream *w, error *e);
err_t walis_crash (struct wal_istream *w, error *e);

#define WAL_NOT_EOF 0
#define WAL_EOF     1
#define WAL_TERM    2
int walis_read_all (struct wal_istream *w, u32 *checksum, void *data, u32 len, error *e);
err_t walis_seek (struct wal_istream *w, lsn pos, error *e);
lsn walis_mark (struct wal_istream *w); // Start lsn of the next record

#ifdef __cplusplus
}
#endif
