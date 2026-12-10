#pragma once

#include "Error.hpp"
#include "os/ns_malloc.h"

namespace numstore {

class Memory {
 public:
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

  struct i_mem
  get ()
  {
    return mem;
  }

 protected:
  Memory (ErrorHandler &error, struct i_mem mem) : error (&error), mem (mem)
  {}

 private:
  ErrorHandler *error;
  struct i_mem  mem;
};

class DefaultMemory : Memory {
 public:
  DefaultMemory (ErrorHandler &error) : Memory (error, default_mem ())
  {}
};

class FaultyMemory : Memory {
 public:
  ~FaultyMemory ()
  {
    faulty_mem_free (faulty);
  }

  static Result<FaultyMemory, err_t>
  open (ErrorHandler &error)
  {
    return open (error, default_mem ());
  }

  static Result<FaultyMemory, err_t>
  open (ErrorHandler &error, struct i_mem delegate)
  {
    struct i_mem faulty;
    err_t        ret = faulty_mem_create (delegate, 0.0, &faulty, error.get ());
    if (ret < 0) {
      return Result<FaultyMemory, err_t>::err (ret);
    } else {
      return Result<FaultyMemory, err_t>::ok (FaultyMemory (error, faulty));
    }
  }

  void
  set_fail (float fail_percent)
  {
    faulty_mem_set_fail (faulty, fail_percent);
  }

  void
  fail_after (int count)
  {
    faulty_mem_fail_after (faulty, count);
  }

  void
  reset ()
  {
    faulty_mem_reset (faulty);
  }

  void
  mallocs ()
  {
    faulty_mem_reset (faulty);
  }

 private:
  FaultyMemory (ErrorHandler &error, struct i_mem mem) : Memory (error, mem), faulty (mem) {};

  struct i_mem faulty;
};

} // namespace numstore
