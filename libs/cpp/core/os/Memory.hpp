#pragma once

#include "Error.hpp"
#include "os/ns_malloc.h"

namespace numstore {

class Memory {
 public:
  Memory (const Memory &)            = delete;
  Memory &operator= (const Memory &) = delete;

  Result<void *, err_t>
  malloc (u32 nelem, u32 size)
  {
    void *ret = mem.table->malloc (mem.self, nelem, size, error->get ());
    return error->non_null (ret);
  }

  Result<void *, err_t>
  calloc (u32 nelem, u32 size)
  {
    void *ret = mem.table->calloc (mem.self, nelem, size, error->get ());
    return error->non_null (ret);
  }

  Result<void *, err_t>
  realloc (void *ptr, u32 nelem, u32 size)
  {
    void *ret = mem.table->realloc (mem.self, ptr, nelem, size, error->get ());
    return error->non_null (ret);
  }

  void
  free (void *ptr)
  {
    mem.table->free (mem.self, ptr);
  }

  struct i_mem
  get ()
  {
    return mem;
  }

 protected:
  Memory (ErrorHandler &error, struct i_mem mem) : error (&error), mem (mem)
  {}

  ErrorHandler *error;
  struct i_mem  mem;
};

class DefaultMemory : public Memory {
 public:
  explicit DefaultMemory (ErrorHandler &error) : Memory (error, default_mem ())
  {}
};

class FaultyMemory : public Memory {
 public:
  FaultyMemory (FaultyMemory &&o) : Memory (*o.error, o.mem), delegate (o.delegate)
  {
    o.mem.self = nullptr;
  }

  ~FaultyMemory ()
  {
    if (mem.self != nullptr) {
      faulty_mem_free (mem);
    }
  }

  static Result<FaultyMemory, err_t>
  open (ErrorHandler &error, Memory &delegate)
  {
    struct i_mem faulty;
    err_t        ret = faulty_mem_create (delegate.get (), 0.0, &faulty, error.get ());
    if (ret < 0) {
      return Result<FaultyMemory, err_t>::err (ret);
    }
    return Result<FaultyMemory, err_t>::ok (FaultyMemory (error, delegate, faulty));
  }

  void
  set_fail (float fail_percent)
  {
    faulty_mem_set_fail (mem, fail_percent);
  }

  void
  fail_after (int count)
  {
    faulty_mem_fail_after (mem, count);
  }

  void
  reset ()
  {
    faulty_mem_reset (mem);
  }

  u32
  num_mallocs ()
  {
    return faulty_num_mallocs (mem);
  }

 private:
  FaultyMemory (ErrorHandler &error, Memory &delegate, struct i_mem faulty)
      : Memory (error, faulty), delegate (&delegate)
  {}

  Memory *delegate;
};

} // namespace numstore
