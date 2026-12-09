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

#ifndef NS_WAL_OSTREAM_H
#define NS_WAL_OSTREAM_H

#include "ns_cbuffer.h"
#include "ns_error.h"
#include "ns_latch.h"
#include "ns_stdtypes.h"
#include "os/ns_malloc.h"
#include "os/ns_os.h"

#ifdef __cplusplus
extern "C" {
#endif

struct wal_ostream
{
  struct i_mem   mem;
  struct i_os    os; // the OS that opened [fd] - it must close it too
  i_file         fd;
  latch          l;
  lsn            flushed_lsn;

  /// Length of the file on disk. Read once at open and kept up to date from
  /// there - a wal never shrinks except through [walos_truncate], so this only
  /// moves when a flush pushes the writer past the old end.
  lsn            file_size;

  error          e;

  struct cbuffer buffer;
  u8             _buffer[WAL_BUFFER_CAP];
};

// Lifecycle
struct wal_ostream *walos_open (
    const char  *fname,
    struct i_mem mem,
    struct i_os  os,
    lsn          seek_to,
    error       *e
);
err_t walos_close (struct wal_ostream *w, error *e);
err_t walos_crash (struct wal_ostream *w, error *e);

// Primary API - Crash on write behavior
void walos_flush_all (struct wal_ostream *w);
void walos_write_all (struct wal_ostream *w, u32 *checksum, const void *data, u32 len);
lsn walos_get_lsn (struct wal_ostream *w);
err_t walos_zero_tail (struct wal_ostream *w, const void *zeros, u32 len, error *e);
slsn walos_truncate (struct wal_ostream *w, error *e);

#ifdef __cplusplus
}
#endif

#endif
