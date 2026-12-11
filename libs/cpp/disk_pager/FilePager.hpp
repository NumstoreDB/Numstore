#pragma once

#include "Error.hpp"
#include "ns_file_pager.h"
#include "os/Memory.hpp"
#include "os/Os.hpp"

namespace numstore {

class FilePager {
 public:
  FilePager (FilePager &&o) : error (o.error), mem (o.mem), os (o.os), pager (o.pager)
  {
    o.pager = nullptr;
  }

  FilePager (const FilePager &)            = delete;
  FilePager &operator= (const FilePager &) = delete;

  ~FilePager ()
  {
    if (pager != nullptr) {
      (void)close ();
    }
  }

  static Result<FilePager, err_t>
  open (ErrorHandler &error, const char *dbname, Memory &mem, Os &os, u32 header_len)
  {
    struct file_pager *p = fpgr_open (dbname, mem.get (), os.get (), header_len, error.get ());
    if (p == nullptr) {
      return Result<FilePager, err_t>::err (error.code ());
    }
    return Result<FilePager, err_t>::ok (FilePager (error, mem, os, p));
  }

  Result<void, err_t>
  close ()
  {
    err_t ret = fpgr_close (pager, error->get ());
    pager     = nullptr;
    return error->success (ret);
  }

  Result<void, err_t>
  simulate_crash ()
  {
    err_t ret = fpgr_crash (pager, error->get ());
    pager     = nullptr;
    return error->success (ret);
  }

  Result<void, err_t>
  reset ()
  {
    return error->success (fpgr_reset (pager, error->get ()));
  }

  bool
  isnew ()
  {
    return fpgr_isnew (pager);
  }

  p_size
  npages () const
  {
    return fpgr_get_npages (pager);
  }

  Result<void, err_t>
  extend (pgno dest)
  {
    return error->success (fpgr_extend (pager, dest, error->get ()));
  }

  Result<void, err_t>
  read (u8 *dest, pgno pg)
  {
    return error->success (fpgr_read (pager, dest, pg, error->get ()));
  }

  Result<void, err_t>
  write (const u8 *src, pgno pg)
  {
    return error->success (fpgr_write (pager, src, pg, error->get ()));
  }

  Result<void, err_t>
  read_header (u8 *dest, u32 ofst, u32 size)
  {
    return error->success (fpgr_read_header (pager, dest, ofst, size, error->get ()));
  }

  Result<void, err_t>
  write_header (const u8 *src, u32 ofst, u32 size)
  {
    return error->success (fpgr_write_header (pager, src, ofst, size, error->get ()));
  }

  struct file_pager *
  get ()
  {
    return pager;
  }

 private:
  FilePager (ErrorHandler &error, Memory &mem, Os &os, struct file_pager *pager)
      : error (&error), mem (&mem), os (&os), pager (pager)
  {}

  ErrorHandler      *error;
  Memory            *mem;
  Os                *os;
  struct file_pager *pager;
};

} // namespace numstore
