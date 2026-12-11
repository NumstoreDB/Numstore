#include "WalOStream.hpp"

#include "ns_testing.h"

namespace numstore {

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
  test_assert (wal.get () != nullptr);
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
