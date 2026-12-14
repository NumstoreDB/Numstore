#include "numstore/disk_wal/WalOStream.hpp"

#include "numstore/core/testing.h"

#include <utility>

namespace numstore {

WalOStream::WalOStream (ErrorHandler &error, Memory &mem, Os &os, struct wal_ostream *wal)
    : error (&error), mem (&mem), os (&os), wal (wal)
{}

WalOStream::WalOStream (WalOStream &&o) : error (o.error), mem (o.mem), os (o.os), wal (o.wal)
{
  o.wal = nullptr;
}

WalOStream::~WalOStream ()
{
  if (wal != nullptr) {
    (void)close ();
  }
}

Result<WalOStream, err_t>
WalOStream::open (ErrorHandler &error, const char *fname, Memory &mem, Os &os, lsn seek_to)
{
  struct wal_ostream *w = walos_open (fname, mem.get_c (), os.get_c (), seek_to, error.get_c ());
  if (w == nullptr) {
    return Result<WalOStream, err_t>::err (error.code ());
  }
  return Result<WalOStream, err_t>::ok (WalOStream (error, mem, os, w));
}

Result<void, err_t>
WalOStream::close ()
{
  err_t ret = walos_close (wal, error->get_c ());
  wal       = nullptr;
  return error->success (ret);
}

Result<void, err_t>
WalOStream::simulate_crash ()
{
  err_t ret = walos_crash (wal, error->get_c ());
  wal       = nullptr;
  return error->success (ret);
}

void
WalOStream::flush_all ()
{
  walos_flush_all (wal);
}

void
WalOStream::write_all (u32 *checksum, const void *data, u32 len)
{
  walos_write_all (wal, checksum, data, len);
}

lsn
WalOStream::get_lsn ()
{
  return walos_get_lsn (wal);
}

Result<void, err_t>
WalOStream::zero_tail (const void *zeros, u32 len)
{
  return error->success (walos_zero_tail (wal, zeros, len, error->get_c ()));
}

Result<u64, err_t>
WalOStream::truncate ()
{
  return error->check (walos_truncate (wal, error->get_c ()));
}

struct wal_ostream *
WalOStream::get_c ()
{
  return wal;
}

#ifndef NDEBUG

#  define CPP_WALOS_TEST_FILE "cpp_walos_smoke.wal"

TEST (cpp_wal_ostream_smoke)
{
  ErrorHandler  err;
  DefaultMemory mem (err);
  SystemOs      os = std::move (SystemOs::open (err, mem).value ());
  test_assert (os.remove_quiet (CPP_WALOS_TEST_FILE).is_ok ());

  Result<WalOStream, err_t> r = WalOStream::open (err, CPP_WALOS_TEST_FILE, mem, os, 0);
  test_assert (r.is_ok ());
  WalOStream wal = std::move (r.value ());
  test_assert (wal.get_c () != nullptr);
  test_assert_int_equal (wal.get_lsn (), 0);

  const u8 data[8] = {1, 2, 3, 4, 5, 6, 7, 8};
  wal.write_all (nullptr, data, sizeof (data));
  test_assert_int_equal (wal.get_lsn (), 8);
  wal.flush_all ();

  const u8 zeros[8] = {0};
  test_assert (wal.zero_tail (zeros, sizeof (zeros)).is_ok ());
  test_assert (wal.truncate ().is_ok ());
  test_assert (wal.close ().is_ok ());

  TEST_CASE ("crash")
  {
    WalOStream w = std::move (WalOStream::open (err, CPP_WALOS_TEST_FILE, mem, os, 0).value ());
    test_assert (w.simulate_crash ().is_ok ());
  }

  test_assert (os.remove_quiet (CPP_WALOS_TEST_FILE).is_ok ());
}

#endif // NDEBUG

} // namespace numstore
