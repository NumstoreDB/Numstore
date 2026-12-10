#pragma once

#include "Error.hpp"
#include "ns_slab_alloc.h"

namespace numstore {

template <class T>
class SlabAllocator {
 public:
  SlabAllocator (ErrorHandler *error, struct i_mem mem, u32 cap_per_slab)
  {
    slab_alloc_init (&alloc, mem, sizeof (T), cap_per_slab);
  }

  ~SlabAllocator ()
  {
    slab_alloc_destroy (&alloc);
  }

  template <typename... Args>
  Result<T *, err_t>
  malloc (Args &&...args)
  {
    void *ptr = slab_alloc_alloc (&alloc, error->get ());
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

 private:
  ErrorHandler     *error;
  struct slab_alloc alloc;
};

} // namespace numstore
