#include "numstore/core/SlabAllocator.hpp"

#include "numstore/core/testing.h"

namespace numstore {

#ifndef NDEBUG

struct SlabPoint
{
  SlabPoint (int x, int y) : x (x), y (y)
  {}

  int x;
  int y;
};

TEST (cpp_slab_allocator_smoke)
{
  ErrorHandler               err;
  DefaultMemory              mem (err);
  SlabAllocator<SlabPoint>   slab (err, mem, 4);

  Result<SlabPoint *, err_t> p = slab.malloc (1, 2);
  test_assert (p.is_ok ());
  test_assert_int_equal (p.value ()->x, 1);
  test_assert_int_equal (p.value ()->y, 2);
  test_assert_int_equal (slab.get_c ()->size, sizeof (SlabPoint));

  slab.free (p.value ());
}

#endif // NDEBUG

} // namespace numstore
