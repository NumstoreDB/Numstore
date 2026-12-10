#pragma once

#include "Error.hpp"
#include "ns_stdtypes.h"
#include "ns_stream.h"

namespace numstore {

class Stream {
 public:
  Stream (struct stream *str) : str (str)
  {}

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
  write (void *dest, u32 size, u32 n)
  {
    i32 written = stream_bwrite (dest, size, n, str, error->get ());
    return error->check (written);
  }

 private:
  ErrorHandler  *error;
  struct stream *str;
};

class IBufStream : Stream {
 public:
  IBufStream (void *buf, u32 size) : Stream (&str)
  {
    stream_ibuf_init (&str, &ctx, buf, size);
  }

 private:
  struct stream_ibuf_ctx ctx;
  struct stream          str;
};

class OBufStream : Stream {
 public:
  OBufStream (void *buf, u32 size) : Stream (&str)
  {
    stream_obuf_init (&str, &ctx, buf, size);
  }

 private:
  struct stream_obuf_ctx ctx;
  struct stream          str;
};

} // namespace numstore
