#pragma once

#include "numstore/core/Error.hpp"
#include "numstore/core/ext_array.h"
#include "numstore/core/os/Memory.hpp"
#include "numstore/core/stdtypes.h"
#include "numstore/core/stride.h"

namespace numstore {

class ExtArray {
 public:
  ExtArray (ErrorHandler &error, Memory &mem);
  ExtArray (ExtArray &&o);

  ~ExtArray ();

  Result<ExtArray, err_t> clone ();
  Result<u64, err_t> insert (u32 ofst, const void *src, u32 slen);
  u64 read (struct stride str, u32 size, void *dest) const;
  u64 write (struct stride str, u32 size, const void *src);
  u64 remove (struct stride str, u32 size, void *dest);
  u64 len () const;

  struct ext_array *get_c ();

 private:
  ErrorHandler    *error;
  Memory          *mem;
  struct ext_array arr;
};

} // namespace numstore
