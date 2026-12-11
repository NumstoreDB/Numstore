#include "FilePager.hpp"

#include "ns_testing.h"

#include <cstring>

namespace numstore {

#ifndef NDEBUG

#  define CPP_FPGR_TEST_FILE "cpp_fpgr_smoke.db"

TEST (cpp_file_pager_smoke)
{
  ErrorHandler  err;
  DefaultMemory mem (err);
  SystemOs      os = std::move (SystemOs::open (err, mem).value ());
  test_assert (os.remove_quiet (CPP_FPGR_TEST_FILE).is_ok ());

  Result<FilePager, err_t> r = FilePager::open (err, CPP_FPGR_TEST_FILE, mem, os, 64);
  test_assert (r.is_ok ());
  FilePager pager = std::move (r.value ());
  test_assert (pager.get () != nullptr);
  test_assert (pager.isnew ());
  test_assert_int_equal (pager.npages (), 0);

  TEST_CASE ("header")
  {
    const u8 hdr[4]  = {9, 8, 7, 6};
    u8       dest[4] = {0};
    test_assert (pager.write_header (hdr, 0, 4).is_ok ());
    test_assert (pager.read_header (dest, 0, 4).is_ok ());
    test_assert_memequal (dest, hdr, 4);
  }

  TEST_CASE ("pages")
  {
    static u8 page[NS_PAGE_SIZE];
    test_assert (pager.extend (2).is_ok ());
    test_assert_int_equal (pager.npages (), 2);
    for (u32 i = 0; i < NS_PAGE_SIZE; i++) {
      page[i] = (u8)i;
    }
    test_assert (pager.write (page, 1).is_ok ());
    std::memset (page, 0xFF, NS_PAGE_SIZE);
    test_assert (pager.read (page, 1).is_ok ());
    for (u32 i = 0; i < NS_PAGE_SIZE; i++) {
      test_assert_int_equal (page[i], (u8)i);
    }
  }

  TEST_CASE ("reset")
  {
    test_assert (pager.reset ().is_ok ());
    test_assert_int_equal (pager.npages (), 0);
  }

  test_assert (pager.close ().is_ok ());

  TEST_CASE ("crash")
  {
    FilePager p = std::move (FilePager::open (err, CPP_FPGR_TEST_FILE, mem, os, 64).value ());
    test_assert (p.isnew ());
    test_assert (p.simulate_crash ().is_ok ());
  }

  test_assert (os.remove_quiet (CPP_FPGR_TEST_FILE).is_ok ());
}

#endif // NDEBUG

} // namespace numstore
