#include "ArenaAllocator.hpp"

#include "ns_testing.h"

#include <cstring>

namespace numstore {

#ifndef NDEBUG

TEST (cpp_arena_allocator_smoke)
{
  ErrorHandler          err;
  DefaultMemory         mem (err);
  ArenaAllocator        alloc (err, mem);

  Result<void *, err_t> a = alloc.malloc (4, sizeof (u32));
  test_assert (a.is_ok ());
  std::memset (a.value (), 0xAB, 4 * sizeof (u32));

  const char            src[] = "hello";
  Result<void *, err_t> c     = alloc.copy (src, sizeof (src));
  test_assert (c.is_ok ());
  test_assert_memequal (c.value (), src, sizeof (src));
  test_assert (alloc.get ()->total_used > 0);

  alloc.free_all ();
  test_assert_int_equal (alloc.get ()->total_used, 0);
}

TEST (cpp_arena_allocator_settings_smoke)
{
  ErrorHandler                err;
  DefaultMemory               mem (err);
  struct arena_alloc_settings settings = {
      0,
      0,
      10.0F,
      64,
      4096,
      0,
      default_mem (),
  };
  ArenaAllocator alloc (err, mem, settings);
  test_assert (alloc.malloc (1, 16).is_ok ());
}

TEST (cpp_builder_smoke)
{
  ErrorHandler   err;
  DefaultMemory  mem (err);
  ArenaAllocator alloc (err, mem);
  Builder        b (err, alloc);

  test_assert (b.malloc_temp (2, sizeof (u64)).is_ok ());
  test_assert (b.malloc_persist (2, sizeof (u64)).is_ok ());
  test_assert (b.get ()->persistent == alloc.get ());
}

#endif // NDEBUG

} // namespace numstore
