#include "ExtArray.hpp"

#include "ns_testing.h"

namespace numstore {

#ifndef NDEBUG

TEST (cpp_ext_array_smoke)
{
  ErrorHandler  err;
  DefaultMemory mem (err);
  ExtArray      arr (err, mem);

  const u32     src[] = {1, 2, 3, 4, 5};
  test_assert (arr.insert (0, src, sizeof (src)).is_ok ());
  test_assert_int_equal (arr.len (), sizeof (src));
  test_assert (arr.get ()->data != nullptr);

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
