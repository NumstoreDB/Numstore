#pragma once

#include "numstore/core/Error.hpp"
#include "numstore/core/os/Memory.hpp"
#include "numstore/core/slab_alloc.h"
#include "numstore/core/stdtypes.h"

#include <new>
#include <utility>

namespace numstore {

template <class T>
class SlabAllocator {
 public:
  SlabAllocator (ErrorHandler &error, Memory &mem, u32 cap_per_slab) : error (&error), mem (&mem)
  {
    slab_alloc_init (&alloc, mem.get_c (), sizeof (T), cap_per_slab);
  }

  SlabAllocator (const SlabAllocator &)            = delete;
  SlabAllocator &operator= (const SlabAllocator &) = delete;

  ~SlabAllocator ()
  {
    slab_alloc_destroy (&alloc);
  }

  template <typename... Args>
  Result<T *, err_t>
  malloc (Args &&...args)
  {
    void *ptr = slab_alloc_alloc (&alloc, error->get_c ());
    T    *obj = ptr ? new (ptr) T (std::forward<Args> (args)...) : nullptr;
    return error->non_null (obj);
  }

  void
  free (T *obj)
  {
    ASSERT (obj);
    obj->~T ();
    slab_alloc_free (&alloc, obj);
  }

  struct slab_alloc *
  get_c ()
  {
    return &alloc;
  }

 private:
  ErrorHandler     *error;
  Memory           *mem;
  struct slab_alloc alloc;
};

} // namespace numstore
