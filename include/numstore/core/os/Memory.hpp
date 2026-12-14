#pragma once

#include "numstore/core/Error.hpp"
#include "numstore/core/os/malloc.h"
#include "numstore/core/stdtypes.h"

namespace numstore {

class Memory {
 public:
  Memory (const Memory &)            = delete;
  Memory &operator= (const Memory &) = delete;

  Result<void *, err_t> malloc (u32 nelem, u32 size);
  Result<void *, err_t> calloc (u32 nelem, u32 size);
  Result<void *, err_t> realloc (void *ptr, u32 nelem, u32 size);
  void free (void *ptr);

  struct i_mem get_c ();

 protected:
  Memory (ErrorHandler &error, struct i_mem mem);

  ErrorHandler *error;
  struct i_mem  mem;
};

class DefaultMemory : public Memory {
 public:
  explicit DefaultMemory (ErrorHandler &error);
};

class FaultyMemory : public Memory {
 public:
  FaultyMemory (FaultyMemory &&o);
  ~FaultyMemory ();

  static Result<FaultyMemory, err_t> open (ErrorHandler &error, Memory &delegate);

  void set_fail (float fail_percent);
  void fail_after (int count);
  void reset ();
  u32 num_mallocs ();

 private:
  FaultyMemory (ErrorHandler &error, Memory &delegate, struct i_mem faulty);

  Memory *delegate;
};

} // namespace numstore
