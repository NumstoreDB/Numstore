#include "numstore/disk_wal/WalIStream.hpp"

#include "numstore/core/testing.h"
#include "numstore/disk_wal/WalOStream.hpp"

#include <utility>

namespace numstore {

WalIStream::WalIStream (ErrorHandler &error, Memory &mem, Os &os, struct wal_istream *wal)
    : error (&error), mem (&mem), os (&os), wal (wal)
{}

WalIStream::WalIStream (WalIStream &&o) : error (o.error), mem (o.mem), os (o.os), wal (o.wal)
{
  o.wal = nullptr;
}

WalIStream::~WalIStream ()
{
  if (wal != nullptr) {
    (void)close ();
  }
}

Result<WalIStream, err_t>
WalIStream::open (ErrorHandler &error, const char *fname, Memory &mem, Os &os)
{
  struct wal_istream *w = walis_open (fname, mem.get_c (), os.get_c (), error.get_c ());
  if (w == nullptr) {
    return Result<WalIStream, err_t>::err (error.code ());
  }
  return Result<WalIStream, err_t>::ok (WalIStream (error, mem, os, w));
}

Result<void, err_t>
WalIStream::close ()
{
  err_t ret = walis_close (wal, error->get_c ());
  wal       = nullptr;
  return error->success (ret);
}

Result<void, err_t>
WalIStream::simulate_crash ()
{
  err_t ret = walis_crash (wal, error->get_c ());
  wal       = nullptr;
  return error->success (ret);
}

Result<u32, err_t>
WalIStream::read_all (u32 *checksum, void *data, u32 len)
{
  return error->check (walis_read_all (wal, checksum, data, len, error->get_c ()));
}

Result<void, err_t>
WalIStream::seek (lsn pos)
{
  return error->success (walis_seek (wal, pos, error->get_c ()));
}

lsn
WalIStream::mark ()
{
  return walis_mark (wal);
}

struct wal_istream *
WalIStream::get_c ()
{
  return wal;
}

#ifndef NDEBUG

#  define CPP_WALIS_TEST_FILE "cpp_walis_smoke.wal"

TEST (cpp_wal_istream_smoke)
{
  ErrorHandler  err;
  DefaultMemory mem (err);
  SystemOs      os = std::move (SystemOs::open (err, mem).value ());
  test_assert (os.remove_quiet (CPP_WALIS_TEST_FILE).is_ok ());

  const u8 data[8] = {1, 2, 3, 4, 5, 6, 7, 8};
  {
    WalOStream out = std::move (WalOStream::open (err, CPP_WALIS_TEST_FILE, mem, os, 0).value ());
    out.write_all (nullptr, data, sizeof (data));
  }

  Result<WalIStream, err_t> r = WalIStream::open (err, CPP_WALIS_TEST_FILE, mem, os);
  test_assert (r.is_ok ());
  WalIStream wal = std::move (r.value ());
  test_assert (wal.get_c () != nullptr);

  u8 buf[4] = {0};
  test_assert_int_equal (wal.read_all (nullptr, buf, sizeof (buf)).value (), SUCCESS);
  test_assert_memequal (buf, data, sizeof (buf));
  test_assert_int_equal (wal.mark (), 4);

  test_assert (wal.seek (0).is_ok ());
  test_assert_int_equal (wal.read_all (nullptr, buf, sizeof (buf)).value (), SUCCESS);
  test_assert_memequal (buf, data, sizeof (buf));
  test_assert_int_equal (wal.read_all (nullptr, buf, sizeof (buf)).value (), SUCCESS);
  test_assert_memequal (buf, data + 4, sizeof (buf));
  test_assert_int_equal (wal.read_all (nullptr, buf, sizeof (buf)).value (), WAL_EOF);
  test_assert (wal.close ().is_ok ());

  TEST_CASE ("crash")
  {
    WalIStream w = std::move (WalIStream::open (err, CPP_WALIS_TEST_FILE, mem, os).value ());
    test_assert (w.simulate_crash ().is_ok ());
  }

  test_assert (os.remove_quiet (CPP_WALIS_TEST_FILE).is_ok ());
}

#endif // NDEBUG

} // namespace numstore
