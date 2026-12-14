#include "numstore/core/os/Memory.hpp"

#include "numstore/core/testing.h"

#include <utility>

namespace numstore {

Memory::Memory (ErrorHandler &error, struct i_mem mem) : error (&error), mem (mem)
{}

Result<void *, err_t>
Memory::malloc (u32 nelem, u32 size)
{
  void *ret = mem.table->malloc (mem.self, nelem, size, error->get_c ());
  return error->non_null (ret);
}

Result<void *, err_t>
Memory::calloc (u32 nelem, u32 size)
{
  void *ret = mem.table->calloc (mem.self, nelem, size, error->get_c ());
  return error->non_null (ret);
}

Result<void *, err_t>
Memory::realloc (void *ptr, u32 nelem, u32 size)
{
  void *ret = mem.table->realloc (mem.self, ptr, nelem, size, error->get_c ());
  return error->non_null (ret);
}

void
Memory::free (void *ptr)
{
  mem.table->free (mem.self, ptr);
}

struct i_mem
Memory::get_c ()
{
  return mem;
}

DefaultMemory::DefaultMemory (ErrorHandler &error) : Memory (error, default_mem ())
{}

FaultyMemory::FaultyMemory (ErrorHandler &error, Memory &delegate, struct i_mem faulty)
    : Memory (error, faulty), delegate (&delegate)
{}

FaultyMemory::FaultyMemory (FaultyMemory &&o) : Memory (*o.error, o.mem), delegate (o.delegate)
{
  o.mem.self = nullptr;
}

FaultyMemory::~FaultyMemory ()
{
  if (mem.self != nullptr) {
    faulty_mem_free (mem);
  }
}

Result<FaultyMemory, err_t>
FaultyMemory::open (ErrorHandler &error, Memory &delegate)
{
  struct i_mem faulty;
  err_t        ret = faulty_mem_create (delegate.get_c (), 0.0, &faulty, error.get_c ());
  if (ret < 0) {
    return Result<FaultyMemory, err_t>::err (ret);
  }
  return Result<FaultyMemory, err_t>::ok (FaultyMemory (error, delegate, faulty));
}

void
FaultyMemory::set_fail (float fail_percent)
{
  faulty_mem_set_fail (mem, fail_percent);
}

void
FaultyMemory::fail_after (int count)
{
  faulty_mem_fail_after (mem, count);
}

void
FaultyMemory::reset ()
{
  faulty_mem_reset (mem);
}

u32
FaultyMemory::num_mallocs ()
{
  return faulty_num_mallocs (mem);
}

#ifndef NDEBUG

TEST (cpp_default_memory_smoke)
{
  ErrorHandler  err;
  DefaultMemory mem (err);
  test_assert (mem.get_c ().table != nullptr);

  Result<void *, err_t> m = mem.malloc (4, sizeof (u32));
  test_assert (m.is_ok ());

  Result<void *, err_t> r = mem.realloc (m.value (), 8, sizeof (u32));
  test_assert (r.is_ok ());
  mem.free (r.value ());

  Result<void *, err_t> c = mem.calloc (4, sizeof (u32));
  test_assert (c.is_ok ());
  test_assert_int_equal (static_cast<u32 *> (c.value ())[3], 0);
  mem.free (c.value ());
}

TEST (cpp_faulty_memory_smoke)
{
  ErrorHandler                err;
  DefaultMemory               base (err);

  Result<FaultyMemory, err_t> r = FaultyMemory::open (err, base);
  test_assert (r.is_ok ());
  FaultyMemory mem = std::move (r.value ());

  void        *ok  = mem.malloc (1, 8).value ();
  mem.free (ok);
  test_assert_int_equal (mem.num_mallocs (), 1);

  TEST_CASE ("fail after")
  {
    err.silence ();
    mem.fail_after (0);
    Result<void *, err_t> m = mem.malloc (1, 8);
    test_fail_if (m.is_ok ());
    test_assert_int_equal (m.error (), ERR_NOMEM);
    err.reset ();
    err.unsilence ();
  }

  TEST_CASE ("set fail then reset")
  {
    mem.set_fail (0.0F);
    mem.reset ();
    void *again = mem.malloc (1, 8).value ();
    mem.free (again);
  }
}

#endif // NDEBUG

} // namespace numstore
