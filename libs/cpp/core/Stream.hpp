#pragma once

#include "Error.hpp"
#include "ns_stdtypes.h"
#include "ns_stream.h"

#include <array>

namespace numstore {

class Stream {
 public:
  Stream (const Stream &)            = delete;
  Stream &operator= (const Stream &) = delete;

  ~Stream ()
  {
    stream_close (str);
  }

  Result<u32, err_t>
  read (void *dest, u32 size, u32 n)
  {
    i32 read = stream_bread (dest, size, n, str, error->get ());
    return error->check (read);
  }

  Result<u32, err_t>
  read (Stream &src, u32 size, u32 n)
  {
    i32 read = stream_read (str, size, n, src.str, error->get ());
    return error->check (read);
  }

  Result<u32, err_t>
  write (const void *src, u32 size, u32 n)
  {
    i32 written = stream_bwrite (src, size, n, str, error->get ());
    return error->check (written);
  }

  void
  finish ()
  {
    stream_finish (str);
  }

  bool
  isdone () const
  {
    return stream_isdone (str);
  }

  struct stream *
  get ()
  {
    return str;
  }

 protected:
  Stream (ErrorHandler &error, struct stream *str) : error (&error), str (str)
  {}

 private:
  ErrorHandler  *error;
  struct stream *str;
};

class IBufStream : public Stream {
 public:
  IBufStream (ErrorHandler &error, const void *buf, u32 size) : Stream (error, &str)
  {
    stream_ibuf_init (&str, &ctx, buf, size);
  }

 private:
  struct stream_ibuf_ctx ctx;
  struct stream          str;
};

class OBufStream : public Stream {
 public:
  OBufStream (ErrorHandler &error, void *buf, u32 size) : Stream (error, &str)
  {
    stream_obuf_init (&str, &ctx, buf, size);
  }

 private:
  struct stream_obuf_ctx ctx;
  struct stream          str;
};

class DynOBufStream : public Stream {
 public:
  DynOBufStream (ErrorHandler &error, u32 limit) : Stream (error, &str)
  {
    stream_dyn_obuf_init (&str, &ctx, limit);
  }

  const u8 *
  data () const
  {
    return ctx.buffer.data;
  }

  u32
  len () const
  {
    return ctx.buffer.len;
  }

 private:
  struct stream_dyn_obuf_ctx ctx;
  struct stream              str;
};

template <size_t N>
struct OBufArrayStorage
{
  std::array<u8, N> buf = {};
};

template <size_t N>
class OBufArrayStream : private OBufArrayStorage<N>, public OBufStream {
 public:
  explicit OBufArrayStream (ErrorHandler &error)
      : OBufArrayStorage<N> (), OBufStream (error, this->buf.data (), N)
  {}

  const u8 *
  data () const
  {
    return this->buf.data ();
  }
};

} // namespace numstore
