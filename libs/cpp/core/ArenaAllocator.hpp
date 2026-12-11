#pragma once

#include "Error.hpp"
#include "ns_arena_alloc.h"
#include "os/Memory.hpp"

namespace numstore {

class ArenaAllocator {
 public:
  ArenaAllocator (ErrorHandler &error, Memory &mem) : error (&error), mem (&mem)
  {
    arena_alloc_create_default_with (&alloc, mem.get ());
  }

  ArenaAllocator (ErrorHandler &error, Memory &mem, struct arena_alloc_settings settings)
      : error (&error), mem (&mem)
  {
    settings.mem = mem.get ();
    arena_alloc_create (&alloc, settings);
  }

  ArenaAllocator (const ArenaAllocator &)            = delete;
  ArenaAllocator &operator= (const ArenaAllocator &) = delete;

  ~ArenaAllocator ()
  {
    arena_alloc_free_all (&alloc);
  }

  Result<void *, err_t>
  malloc (u32 req, u32 size)
  {
    void *ret = arena_malloc (&alloc, req, size, error->get ());
    return error->non_null (ret);
  }

  Result<void *, err_t>
  copy (const void *data, u32 size)
  {
    void *ret = arena_alloc_copy (&alloc, data, size, error->get ());
    return error->non_null (ret);
  }

  void
  free_all ()
  {
    arena_alloc_free_all (&alloc);
  }

  struct arena_alloc *
  get ()
  {
    return &alloc;
  }

 private:
  ErrorHandler      *error;
  Memory            *mem;
  struct arena_alloc alloc;
};

class Builder {
 public:
  Builder (ErrorHandler &error, ArenaAllocator &alloc) : error (&error), alloc (&alloc)
  {
    builder_init (&builder, alloc.get ());
  }

  Builder (const Builder &)            = delete;
  Builder &operator= (const Builder &) = delete;

  ~Builder ()
  {
    builder_free (&builder);
  }

  Result<void *, err_t>
  malloc_temp (u32 nelem, u32 size)
  {
    void *ret = builder_malloc_temp (&builder, nelem, size, error->get ());
    return error->non_null (ret);
  }

  Result<void *, err_t>
  malloc_persist (u32 nelem, u32 size)
  {
    void *ret = builder_malloc_persist (&builder, nelem, size, error->get ());
    return error->non_null (ret);
  }

  struct builder *
  get ()
  {
    return &builder;
  }

 private:
  ErrorHandler   *error;
  ArenaAllocator *alloc;
  struct builder  builder;
};

} // namespace numstore
