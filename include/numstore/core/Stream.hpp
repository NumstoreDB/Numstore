#pragma once

#include "numstore/core/Error.hpp"
#include "numstore/core/stdtypes.h"
#include "numstore/core/stream.h"

#include <array>
#include <cstddef>

namespace numstore {

class Stream {
 public:
  Stream (const Stream &)            = delete;
  Stream &operator= (const Stream &) = delete;

  ~Stream ();

  Result<u32, err_t> read (void *dest, u32 size, u32 n);
  Result<u32, err_t> read (Stream &src, u32 size, u32 n);
  Result<u32, err_t> write (const void *src, u32 size, u32 n);
  void finish ();
  bool isdone () const;

  struct stream *get_c ();

 protected:
  Stream (ErrorHandler &error, struct stream *str);

 private:
  ErrorHandler  *error;
  struct stream *str;
};

class IBufStream : public Stream {
 public:
  IBufStream (ErrorHandler &error, const void *buf, u32 size);

 private:
  struct stream_ibuf_ctx ctx;
  struct stream          str;
};

class OBufStream : public Stream {
 public:
  OBufStream (ErrorHandler &error, void *buf, u32 size);

 private:
  struct stream_obuf_ctx ctx;
  struct stream          str;
};

class DynOBufStream : public Stream {
 public:
  DynOBufStream (ErrorHandler &error, u32 limit);

  const u8 *data () const;
  u32 len () const;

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
