#include "os/Os.hpp"

#include "ns_testing.h"

#include <mutex>

namespace numstore {

#ifndef NDEBUG

#  define CPP_OS_TEST_FILE "cpp_os_smoke.db"

static void *
cpp_os_thread_fn (void *arg)
{
  *static_cast<int *> (arg) = 1;
  return nullptr;
}

TEST (cpp_system_os_smoke)
{
  ErrorHandler            err;
  DefaultMemory           mem (err);

  Result<SystemOs, err_t> r = SystemOs::open (err, mem);
  test_assert (r.is_ok ());
  SystemOs os = std::move (r.value ());
  test_assert (os.get ().self != nullptr);

  test_assert (os.remove_quiet (CPP_OS_TEST_FILE).is_ok ());
  test_fail_if (os.file_exists (CPP_OS_TEST_FILE).value ());

  TEST_CASE ("file")
  {
    File f = std::move (os.open_file_rw (CPP_OS_TEST_FILE).value ());
    test_assert (f.get ().self != nullptr);

    const u8 data[4] = {1, 2, 3, 4};
    test_assert (f.write_all (data, 4).is_ok ());
    test_assert (f.pwrite_all (data, 4, 4).is_ok ());
    u8           more[2] = {5, 6};
    struct bytes iov     = {more, 2};
    test_assert_int_equal (f.seek (0, I_SEEK_END).value (), 8);
    test_assert (f.writev_all (&iov, 1).is_ok ());
    test_assert (f.fsync ().is_ok ());
    test_assert_int_equal (f.size ().value (), 10);

    u8 dest[4] = {0};
    test_assert_int_equal (f.pread_all (dest, 4, 4).value (), 4);
    test_assert_memequal (dest, data, 4);
    test_assert (f.pread_all_expect (dest, 4, 0).is_ok ());
    test_assert_memequal (dest, data, 4);

    test_assert_int_equal (f.seek (0, I_SEEK_SET).value (), 0);
    test_assert_int_equal (f.read_all (dest, 4).value (), 4);
    test_assert_int_equal (f.seek (0, I_SEEK_SET).value (), 0);
    test_assert (f.read_all_expect (dest, 4).is_ok ());

    test_assert (f.prealloc (64).is_ok ());
    test_assert (f.truncate (4).is_ok ());
    test_assert_int_equal (f.size ().value (), 4);
    test_assert (f.close ().is_ok ());
  }

  TEST_CASE ("read only and write only")
  {
    test_assert (os.file_exists (CPP_OS_TEST_FILE).value ());
    test_assert (os.open_file_r (CPP_OS_TEST_FILE).is_ok ());
    test_assert (os.open_file_w (CPP_OS_TEST_FILE).is_ok ());
    test_assert (os.unlink (CPP_OS_TEST_FILE).is_ok ());
  }

  TEST_CASE ("thread, mutex, cond, timer")
  {
    int    flag = 0;
    Thread t    = std::move (os.create_thread (cpp_os_thread_fn, &flag).value ());
    test_assert (t.get ().self != nullptr);
    t.join ();
    test_assert_int_equal (flag, 1);

    Mutex m = std::move (os.create_mutex ().value ());
    Cond  c = std::move (os.create_cond ().value ());
    test_assert (m.get ().self != nullptr);
    test_assert (c.get ().self != nullptr);
    {
      std::lock_guard<Mutex> g (m);
      c.signal ();
      c.broadcast ();
      test_fail_if (c.timed_wait (m, 1));
    }

    Timer timer = std::move (os.create_timer ().value ());
    test_assert (timer.get ().self != nullptr);
    u64 a = timer.now_ns ();
    test_assert (timer.now_ns () >= a);
  }
}

static void *
cpp_os_cond_waiter (void *arg)
{
  void                 **args = static_cast<void **> (arg);
  Mutex                 *m    = static_cast<Mutex *> (args[0]);
  Cond                  *c    = static_cast<Cond *> (args[1]);
  int                   *flag = static_cast<int *> (args[2]);

  std::lock_guard<Mutex> g (*m);
  *flag = 1;
  c->signal ();
  return nullptr;
}

TEST (cpp_os_cond_wait_smoke)
{
  ErrorHandler  err;
  DefaultMemory mem (err);
  SystemOs      os      = std::move (SystemOs::open (err, mem).value ());

  Mutex         m       = std::move (os.create_mutex ().value ());
  Cond          c       = std::move (os.create_cond ().value ());
  int           flag    = 0;
  void         *args[3] = {&m, &c, &flag};

  m.lock ();
  Thread t = std::move (os.create_thread (cpp_os_cond_waiter, args).value ());
  while (flag == 0) {
    c.wait (m);
  }
  m.unlock ();
  t.join ();
  test_assert_int_equal (flag, 1);
}

TEST (cpp_faulty_os_smoke)
{
  ErrorHandler            err;
  DefaultMemory           mem (err);
  SystemOs                base = std::move (SystemOs::open (err, mem).value ());

  Result<FaultyOs, err_t> r    = FaultyOs::open (err, mem, base);
  test_assert (r.is_ok ());
  FaultyOs os = std::move (r.value ());

  test_assert (os.remove_quiet (CPP_OS_TEST_FILE).is_ok ());
  test_assert (os.num_calls () > 0);

  TEST_CASE ("fail after")
  {
    err.silence ();
    os.fail_after (0);
    Result<File, err_t> f = os.open_file_rw (CPP_OS_TEST_FILE);
    test_fail_if (f.is_ok ());
    err.reset ();
    err.unsilence ();
  }

  os.set_fail (0.0F);
  os.reset ();
  test_assert (os.remove_quiet (CPP_OS_TEST_FILE).is_ok ());
}

#endif // NDEBUG

} // namespace numstore
