#include "numstore/core/ExtArray.hpp"

#include "numstore/core/testing.h"

#include <utility>

namespace numstore {

ExtArray::ExtArray (ErrorHandler &error, Memory &mem)
    : error (&error), mem (&mem), arr (ext_array_create (mem.get_c ()))
{}

ExtArray::ExtArray (ExtArray &&o) : error (o.error), mem (o.mem), arr (o.arr)
{
  o.arr.data = nullptr;
  o.arr.len  = 0;
  o.arr.cap  = 0;
}

ExtArray::~ExtArray ()
{
  ext_array_free (&arr);
}

Result<ExtArray, err_t>
ExtArray::clone ()
{
  ExtArray dest (*error, *mem);
  err_t    ret = ext_array_clone (&dest.arr, &arr, error->get_c ());
  if (ret < 0) {
    return Result<ExtArray, err_t>::err (ret);
  }
  return Result<ExtArray, err_t>::ok (std::move (dest));
}

Result<u64, err_t>
ExtArray::insert (u32 ofst, const void *src, u32 slen)
{
  return error->check (ext_array_insert (&arr, ofst, src, slen, error->get_c ()));
}

u64
ExtArray::read (struct stride str, u32 size, void *dest) const
{
  return ext_array_read (&arr, str, size, dest);
}

u64
ExtArray::write (struct stride str, u32 size, const void *src)
{
  return ext_array_write (&arr, str, size, src);
}

u64
ExtArray::remove (struct stride str, u32 size, void *dest)
{
  return ext_array_remove (&arr, str, size, dest);
}

u64
ExtArray::len () const
{
  return ext_array_get_len (&arr);
}

struct ext_array *
ExtArray::get_c ()
{
  return &arr;
}

#ifndef NDEBUG

TEST (cpp_ext_array_smoke)
{
  ErrorHandler  err;
  DefaultMemory mem (err);
  ExtArray      arr (err, mem);

  const u32     src[] = {1, 2, 3, 4, 5};
  test_assert (arr.insert (0, src, sizeof (src)).is_ok ());
  test_assert_int_equal (arr.len (), sizeof (src));
  test_assert (arr.get_c ()->data != nullptr);

  struct stride all     = {0, 1, 5};
  u32           dest[5] = {0};
  test_assert_int_equal (arr.read (all, sizeof (u32), dest), 5);
  test_assert_memequal (dest, src, sizeof (src));

  const u32     nine  = 9;
  struct stride first = {0, 1, 1};
  test_assert_int_equal (arr.write (first, sizeof (u32), &nine), 1);

  Result<ExtArray, err_t> copy = arr.clone ();
  test_assert (copy.is_ok ());
  test_assert_int_equal (copy.value ().len (), sizeof (src));

  u32 removed = 0;
  test_assert_int_equal (arr.remove (first, sizeof (u32), &removed), 1);
  test_assert_int_equal (removed, 9);
  test_assert_int_equal (arr.len (), 4 * sizeof (u32));
}

#endif // NDEBUG

} // namespace numstore
