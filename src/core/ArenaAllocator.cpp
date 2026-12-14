#include "numstore/core/ArenaAllocator.hpp"

#include "numstore/core/testing.h"

#include <cstring>

namespace numstore {

ArenaAllocator::ArenaAllocator (ErrorHandler &error, Memory &mem) : error (&error), mem (&mem)
{
  arena_alloc_create_default_with (&alloc, mem.get_c ());
}

ArenaAllocator::ArenaAllocator (
    ErrorHandler               &error,
    Memory                     &mem,
    struct arena_alloc_settings settings
)
    : error (&error), mem (&mem)
{
  settings.mem = mem.get_c ();
  arena_alloc_create (&alloc, settings);
}

ArenaAllocator::~ArenaAllocator ()
{
  arena_alloc_free_all (&alloc);
}

Result<void *, err_t>
ArenaAllocator::malloc (u32 req, u32 size)
{
  void *ret = arena_malloc (&alloc, req, size, error->get_c ());
  return error->non_null (ret);
}

Result<void *, err_t>
ArenaAllocator::copy (const void *data, u32 size)
{
  void *ret = arena_alloc_copy (&alloc, data, size, error->get_c ());
  return error->non_null (ret);
}

void
ArenaAllocator::free_all ()
{
  arena_alloc_free_all (&alloc);
}

struct arena_alloc *
ArenaAllocator::get_c ()
{
  return &alloc;
}

Builder::Builder (ErrorHandler &error, ArenaAllocator &alloc) : error (&error), alloc (&alloc)
{
  builder_init (&builder, alloc.get_c ());
}

Builder::~Builder ()
{
  builder_free (&builder);
}

Result<void *, err_t>
Builder::malloc_temp (u32 nelem, u32 size)
{
  void *ret = builder_malloc_temp (&builder, nelem, size, error->get_c ());
  return error->non_null (ret);
}

Result<void *, err_t>
Builder::malloc_persist (u32 nelem, u32 size)
{
  void *ret = builder_malloc_persist (&builder, nelem, size, error->get_c ());
  return error->non_null (ret);
}

struct builder *
Builder::get_c ()
{
  return &builder;
}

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
  test_assert (alloc.get_c ()->total_used > 0);

  alloc.free_all ();
  test_assert_int_equal (alloc.get_c ()->total_used, 0);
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
  test_assert (b.get_c ()->persistent == alloc.get_c ());
}

#endif // NDEBUG

} // namespace numstore
