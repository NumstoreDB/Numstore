#include "numstore/core/Stream.hpp"

#include "numstore/core/testing.h"

namespace numstore {

Stream::Stream (ErrorHandler &error, struct stream *str) : error (&error), str (str)
{}

Stream::~Stream ()
{
  stream_close (str);
}

Result<u32, err_t>
Stream::read (void *dest, u32 size, u32 n)
{
  i32 read = stream_bread (dest, size, n, str, error->get_c ());
  return error->check (read);
}

Result<u32, err_t>
Stream::read (Stream &src, u32 size, u32 n)
{
  i32 read = stream_read (str, size, n, src.str, error->get_c ());
  return error->check (read);
}

Result<u32, err_t>
Stream::write (const void *src, u32 size, u32 n)
{
  i32 written = stream_bwrite (src, size, n, str, error->get_c ());
  return error->check (written);
}

void
Stream::finish ()
{
  stream_finish (str);
}

bool
Stream::isdone () const
{
  return stream_isdone (str);
}

struct stream *
Stream::get_c ()
{
  return str;
}

IBufStream::IBufStream (ErrorHandler &error, const void *buf, u32 size) : Stream (error, &str)
{
  stream_ibuf_init (&str, &ctx, buf, size);
}

OBufStream::OBufStream (ErrorHandler &error, void *buf, u32 size) : Stream (error, &str)
{
  stream_obuf_init (&str, &ctx, buf, size);
}

DynOBufStream::DynOBufStream (ErrorHandler &error, u32 limit) : Stream (error, &str)
{
  stream_dyn_obuf_init (&str, &ctx, limit);
}

const u8 *
DynOBufStream::data () const
{
  return ctx.buffer.data;
}

u32
DynOBufStream::len () const
{
  return ctx.buffer.len;
}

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
    test_assert (in.get_c () != nullptr);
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
