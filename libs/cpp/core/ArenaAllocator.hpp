#pragma once

#include "Error.hpp"
#include "ns_arena_alloc.h"

namespace numstore {

class ArenaAllocator {
 public:
  ArenaAllocator (ErrorHandler &error) : error (&error)
  {
    arena_alloc_create_default (&alloc);
  }

  ArenaAllocator (struct arena_alloc_settings settings, ErrorHandler &error) : error (&error)
  {
    arena_alloc_create (&alloc, settings);
  }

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
  copy (void *data, u32 size)
  {
    void *ret = arena_alloc_copy (&alloc, data, size, error->get ());
    return error->non_null (ret);
  }

 private:
  ErrorHandler      *error;
  struct arena_alloc alloc;
};

class Builder {
 public:
  Builder (struct arena_alloc *alloc, ErrorHandler &error) : error (&error)
  {
    builder_init (&builder, alloc);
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

 private:
  ErrorHandler  *error;
  struct builder builder;
};

} // namespace numstore
