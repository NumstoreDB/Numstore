#pragma once

#include "numstore/core/Error.hpp"
#include "numstore/core/os/Memory.hpp"
#include "numstore/core/os/Os.hpp"
#include "numstore/core/stdtypes.h"
#include "numstore/disk_wal/wal_istream.h"

namespace numstore {

class WalIStream {
 public:
  WalIStream (WalIStream &&o);

  ~WalIStream ();

  static Result<WalIStream, err_t> open (
      ErrorHandler &error,
      const char   *fname,
      Memory       &mem,
      Os           &os
  );

  Result<void, err_t> close ();
  Result<void, err_t> simulate_crash ();
  Result<u32, err_t> read_all (u32 *checksum, void *data, u32 len);
  Result<void, err_t> seek (lsn pos);
  lsn mark ();

  struct wal_istream *get_c ();

 private:
  WalIStream (ErrorHandler &error, Memory &mem, Os &os, struct wal_istream *wal);

  ErrorHandler       *error;
  Memory             *mem;
  Os                 *os;
  struct wal_istream *wal;
};

} // namespace numstore
