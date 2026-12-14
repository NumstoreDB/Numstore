#pragma once

#include "numstore/core/Error.hpp"
#include "numstore/core/arena_alloc.h"
#include "numstore/core/os/Memory.hpp"
#include "numstore/core/stdtypes.h"

namespace numstore {

class ArenaAllocator {
 public:
  ArenaAllocator (ErrorHandler &error, Memory &mem);
  ArenaAllocator (ErrorHandler &error, Memory &mem, struct arena_alloc_settings settings);

  ArenaAllocator (const ArenaAllocator &)            = delete;
  ArenaAllocator &operator= (const ArenaAllocator &) = delete;

  ~ArenaAllocator ();

  Result<void *, err_t> malloc (u32 req, u32 size);
  Result<void *, err_t> copy (const void *data, u32 size);
  void free_all ();

  struct arena_alloc *get_c ();

 private:
  ErrorHandler      *error;
  Memory            *mem;
  struct arena_alloc alloc;
};

class Builder {
 public:
  Builder (ErrorHandler &error, ArenaAllocator &alloc);

  Builder (const Builder &)            = delete;
  Builder &operator= (const Builder &) = delete;

  ~Builder ();

  Result<void *, err_t> malloc_temp (u32 nelem, u32 size);
  Result<void *, err_t> malloc_persist (u32 nelem, u32 size);

  struct builder *get_c ();

 private:
  ErrorHandler   *error;
  ArenaAllocator *alloc;
  struct builder  builder;
};

} // namespace numstore
