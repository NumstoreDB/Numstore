#include "Stream.hpp"

#include "ns_testing.h"

namespace numstore {

#ifndef NDEBUG

TEST (cpp_stream_smoke)
{
  ErrorHandler err;
  const u8     src[4] = {1, 2, 3, 4};

  TEST_CASE ("ibuf to bytes")
  {
    IBufStream in (err, src, sizeof (src));
    u8         dest[4] = {0};
    test_assert_int_equal (in.read (dest, 1, 4).value (), 4);
    test_assert_memequal (dest, src, sizeof (src));
    test_assert (in.get () != nullptr);
  }

  TEST_CASE ("bytes to obuf")
  {
    u8         dest[4] = {0};
    OBufStream out (err, dest, sizeof (dest));
    test_assert_int_equal (out.write (src, 1, 4).value (), 4);
    test_assert_memequal (dest, src, sizeof (src));
  }

  TEST_CASE ("ibuf to obuf array")
  {
    IBufStream         in (err, src, sizeof (src));
    OBufArrayStream<4> out (err);
    test_assert_int_equal (out.read (in, 1, 4).value (), 4);
    test_assert_memequal (out.data (), src, sizeof (src));
  }

  TEST_CASE ("dyn obuf grows")
  {
    DynOBufStream out (err, 0);
    test_assert_int_equal (out.write (src, 1, 4).value (), 4);
    test_assert_int_equal (out.len (), 4);
    test_assert_memequal (out.data (), src, sizeof (src));
    test_fail_if (out.isdone ());
    out.finish ();
    test_assert (out.isdone ());
  }
}

#endif // NDEBUG

} // namespace numstore
