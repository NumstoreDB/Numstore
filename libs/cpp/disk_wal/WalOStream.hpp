#pragma once

#include "Error.hpp"
#include "ns_wal_ostream.h"
#include "os/Memory.hpp"
#include "os/Os.hpp"

namespace numstore {

class WalOStream {
 public:
  WalOStream (WalOStream &&o) : error (o.error), mem (o.mem), os (o.os), wal (o.wal)
  {
    o.wal = nullptr;
  }

  WalOStream (const WalOStream &)            = delete;
  WalOStream &operator= (const WalOStream &) = delete;

  ~WalOStream ()
  {
    if (wal != nullptr) {
      (void)close ();
    }
  }

  static Result<WalOStream, err_t>
  open (ErrorHandler &error, const char *fname, Memory &mem, Os &os, lsn seek_to)
  {
    struct wal_ostream *w = walos_open (fname, mem.get (), os.get (), seek_to, error.get ());
    if (w == nullptr) {
      return Result<WalOStream, err_t>::err (error.code ());
    }
    return Result<WalOStream, err_t>::ok (WalOStream (error, mem, os, w));
  }

  Result<void, err_t>
  close ()
  {
    err_t ret = walos_close (wal, error->get ());
    wal       = nullptr;
    return error->success (ret);
  }

  Result<void, err_t>
  simulate_crash ()
  {
    err_t ret = walos_crash (wal, error->get ());
    wal       = nullptr;
    return error->success (ret);
  }

  void
  flush_all ()
  {
    walos_flush_all (wal);
  }

  void
  write_all (u32 *checksum, const void *data, u32 len)
  {
    walos_write_all (wal, checksum, data, len);
  }

  lsn
  get_lsn ()
  {
    return walos_get_lsn (wal);
  }

  Result<void, err_t>
  zero_tail (const void *zeros, u32 len)
  {
    return error->success (walos_zero_tail (wal, zeros, len, error->get ()));
  }

  Result<u64, err_t>
  truncate ()
  {
    return error->check (walos_truncate (wal, error->get ()));
  }

  struct wal_ostream *
  get ()
  {
    return wal;
  }

 private:
  WalOStream (ErrorHandler &error, Memory &mem, Os &os, struct wal_ostream *wal)
      : error (&error), mem (&mem), os (&os), wal (wal)
  {}

  ErrorHandler       *error;
  Memory             *mem;
  Os                 *os;
  struct wal_ostream *wal;
};

} // namespace numstore
