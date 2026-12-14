#pragma once

#include "numstore/core/Error.hpp"
#include "numstore/core/os/Memory.hpp"
#include "numstore/core/os/Os.hpp"
#include "numstore/core/stdtypes.h"
#include "numstore/disk_wal/wal_ostream.h"

namespace numstore {

class WalOStream {
 public:
  WalOStream (WalOStream &&o);

  ~WalOStream ();

  static Result<WalOStream, err_t> open (
      ErrorHandler &error,
      const char   *fname,
      Memory       &mem,
      Os           &os,
      lsn           seek_to
  );

  Result<void, err_t> close ();
  Result<void, err_t> simulate_crash ();
  void flush_all ();
  void write_all (u32 *checksum, const void *data, u32 len);
  lsn get_lsn ();
  Result<void, err_t> zero_tail (const void *zeros, u32 len);
  Result<u64, err_t> truncate ();

  struct wal_ostream *get_c ();

 private:
  WalOStream (ErrorHandler &error, Memory &mem, Os &os, struct wal_ostream *wal);

  ErrorHandler       *error;
  Memory             *mem;
  Os                 *os;
  struct wal_ostream *wal;
};

} // namespace numstore
