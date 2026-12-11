#include "WalIStream.hpp"

#include "WalOStream.hpp"
#include "ns_testing.h"

namespace numstore {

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
  test_assert (wal.get () != nullptr);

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
