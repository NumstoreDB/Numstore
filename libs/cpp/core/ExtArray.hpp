#pragma once

#include "Error.hpp"
#include "ns_ext_array.h"
#include "ns_stride.h"
#include "os/Memory.hpp"

namespace numstore {

class ExtArray {
 public:
  ExtArray (ErrorHandler &error, Memory &mem)
      : error (&error), mem (&mem), arr (ext_array_create (mem.get ()))
  {}

  ExtArray (ExtArray &&o) : error (o.error), mem (o.mem), arr (o.arr)
  {
    o.arr.data = nullptr;
    o.arr.len  = 0;
    o.arr.cap  = 0;
  }

  ExtArray (const ExtArray &)            = delete;
  ExtArray &operator= (const ExtArray &) = delete;

  ~ExtArray ()
  {
    ext_array_free (&arr);
  }

  Result<ExtArray, err_t>
  clone ()
  {
    ExtArray dest (*error, *mem);
    err_t    ret = ext_array_clone (&dest.arr, &arr, error->get ());
    if (ret < 0) {
      return Result<ExtArray, err_t>::err (ret);
    }
    return Result<ExtArray, err_t>::ok (std::move (dest));
  }

  Result<u64, err_t>
  insert (u32 ofst, const void *src, u32 slen)
  {
    return error->check (ext_array_insert (&arr, ofst, src, slen, error->get ()));
  }

  u64
  read (struct stride str, u32 size, void *dest) const
  {
    return ext_array_read (&arr, str, size, dest);
  }

  u64
  write (struct stride str, u32 size, const void *src)
  {
    return ext_array_write (&arr, str, size, src);
  }

  u64
  remove (struct stride str, u32 size, void *dest)
  {
    return ext_array_remove (&arr, str, size, dest);
  }

  u64
  len () const
  {
    return ext_array_get_len (&arr);
  }

  struct ext_array *
  get ()
  {
    return &arr;
  }

 private:
  ErrorHandler    *error;
  Memory          *mem;
  struct ext_array arr;
};

} // namespace numstore
