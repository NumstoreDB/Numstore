#pragma once

#include "Error.hpp"
#include "ns_wal_istream.h"
#include "os/Memory.hpp"
#include "os/Os.hpp"

namespace numstore {

class WalIStream {
 public:
  WalIStream (WalIStream &&o) : error (o.error), mem (o.mem), os (o.os), wal (o.wal)
  {
    o.wal = nullptr;
  }

  WalIStream (const WalIStream &)            = delete;
  WalIStream &operator= (const WalIStream &) = delete;

  ~WalIStream ()
  {
    if (wal != nullptr) {
      (void)close ();
    }
  }

  static Result<WalIStream, err_t>
  open (ErrorHandler &error, const char *fname, Memory &mem, Os &os)
  {
    struct wal_istream *w = walis_open (fname, mem.get (), os.get (), error.get ());
    if (w == nullptr) {
      return Result<WalIStream, err_t>::err (error.code ());
    }
    return Result<WalIStream, err_t>::ok (WalIStream (error, mem, os, w));
  }

  Result<void, err_t>
  close ()
  {
    err_t ret = walis_close (wal, error->get ());
    wal       = nullptr;
    return error->success (ret);
  }

  Result<void, err_t>
  simulate_crash ()
  {
    err_t ret = walis_crash (wal, error->get ());
    wal       = nullptr;
    return error->success (ret);
  }

  Result<u32, err_t>
  read_all (u32 *checksum, void *data, u32 len)
  {
    return error->check (walis_read_all (wal, checksum, data, len, error->get ()));
  }

  Result<void, err_t>
  seek (lsn pos)
  {
    return error->success (walis_seek (wal, pos, error->get ()));
  }

  lsn
  mark ()
  {
    return walis_mark (wal);
  }

  struct wal_istream *
  get ()
  {
    return wal;
  }

 private:
  WalIStream (ErrorHandler &error, Memory &mem, Os &os, struct wal_istream *wal)
      : error (&error), mem (&mem), os (&os), wal (wal)
  {}

  ErrorHandler       *error;
  Memory             *mem;
  Os                 *os;
  struct wal_istream *wal;
};

} // namespace numstore
