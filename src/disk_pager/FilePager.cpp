#include "numstore/disk_pager/FilePager.hpp"

#include "numstore/core/testing.h"

#include <cstring>
#include <utility>

namespace numstore {

FilePager::FilePager (ErrorHandler &error, Memory &mem, Os &os, struct file_pager *pager)
    : error (&error), mem (&mem), os (&os), pager (pager)
{}

FilePager::FilePager (FilePager &&o) : error (o.error), mem (o.mem), os (o.os), pager (o.pager)
{
  o.pager = nullptr;
}

FilePager::~FilePager ()
{
  if (pager != nullptr) {
    (void)close ();
  }
}

Result<FilePager, err_t>
FilePager::open (ErrorHandler &error, const char *dbname, Memory &mem, Os &os, u32 header_len)
{
  struct file_pager *p = fpgr_open (dbname, mem.get_c (), os.get_c (), header_len, error.get_c ());
  if (p == nullptr) {
    return Result<FilePager, err_t>::err (error.code ());
  }
  return Result<FilePager, err_t>::ok (FilePager (error, mem, os, p));
}

Result<void, err_t>
FilePager::close ()
{
  err_t ret = fpgr_close (pager, error->get_c ());
  pager     = nullptr;
  return error->success (ret);
}

Result<void, err_t>
FilePager::simulate_crash ()
{
  err_t ret = fpgr_crash (pager, error->get_c ());
  pager     = nullptr;
  return error->success (ret);
}

Result<void, err_t>
FilePager::reset ()
{
  return error->success (fpgr_reset (pager, error->get_c ()));
}

bool
FilePager::isnew ()
{
  return fpgr_isnew (pager);
}

p_size
FilePager::npages () const
{
  return fpgr_get_npages (pager);
}

Result<void, err_t>
FilePager::extend (pgno dest)
{
  return error->success (fpgr_extend (pager, dest, error->get_c ()));
}

Result<void, err_t>
FilePager::read (u8 *dest, pgno pg)
{
  return error->success (fpgr_read (pager, dest, pg, error->get_c ()));
}

Result<void, err_t>
FilePager::write (const u8 *src, pgno pg)
{
  return error->success (fpgr_write (pager, src, pg, error->get_c ()));
}

Result<void, err_t>
FilePager::read_header (u8 *dest, u32 ofst, u32 size)
{
  return error->success (fpgr_read_header (pager, dest, ofst, size, error->get_c ()));
}

Result<void, err_t>
FilePager::write_header (const u8 *src, u32 ofst, u32 size)
{
  return error->success (fpgr_write_header (pager, src, ofst, size, error->get_c ()));
}

struct file_pager *
FilePager::get_c ()
{
  return pager;
}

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
  test_assert (pager.get_c () != nullptr);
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
