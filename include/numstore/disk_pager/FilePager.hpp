#pragma once

#include "numstore/core/Error.hpp"
#include "numstore/core/os/Memory.hpp"
#include "numstore/core/os/Os.hpp"
#include "numstore/core/stdtypes.h"
#include "numstore/disk_pager/file_pager.h"

namespace numstore {

class FilePager {
 public:
  FilePager (FilePager &&o);

  ~FilePager ();

  static Result<FilePager, err_t> open (
      ErrorHandler &error,
      const char   *dbname,
      Memory       &mem,
      Os           &os,
      u32           header_len
  );

  Result<void, err_t> close ();
  Result<void, err_t> simulate_crash ();
  Result<void, err_t> reset ();
  bool isnew ();
  p_size npages () const;
  Result<void, err_t> extend (pgno dest);
  Result<void, err_t> read (u8 *dest, pgno pg);
  Result<void, err_t> write (const u8 *src, pgno pg);
  Result<void, err_t> read_header (u8 *dest, u32 ofst, u32 size);
  Result<void, err_t> write_header (const u8 *src, u32 ofst, u32 size);

  struct file_pager *get_c ();

 private:
  FilePager (ErrorHandler &error, Memory &mem, Os &os, struct file_pager *pager);

  ErrorHandler      *error;
  Memory            *mem;
  Os                *os;
  struct file_pager *pager;
};

} // namespace numstore
