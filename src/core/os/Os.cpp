#include "numstore/core/os/Os.hpp"

#include "numstore/core/testing.h"

#include <mutex>
#include <utility>

namespace numstore {

Os::Os (ErrorHandler &error, struct i_os os) : error (&error), os (os)
{}

Result<File, err_t>
Os::open_file_rw (const char *fname)
{
  i_file dest;
  err_t  ret = os.table->open_file_rw (os.self, &dest, fname, error->get_c ());
  if (ret < 0) {
    return Result<File, err_t>::err (ret);
  }
  return Result<File, err_t>::ok (File (*error, *this, dest));
}

Result<File, err_t>
Os::open_file_r (const char *fname)
{
  i_file dest;
  err_t  ret = os.table->open_file_r (os.self, &dest, fname, error->get_c ());
  if (ret < 0) {
    return Result<File, err_t>::err (ret);
  }
  return Result<File, err_t>::ok (File (*error, *this, dest));
}

Result<File, err_t>
Os::open_file_w (const char *fname)
{
  i_file dest;
  err_t  ret = os.table->open_file_w (os.self, &dest, fname, error->get_c ());
  if (ret < 0) {
    return Result<File, err_t>::err (ret);
  }
  return Result<File, err_t>::ok (File (*error, *this, dest));
}

Result<Thread, err_t>
Os::create_thread (void *(*start) (void *), void *arg)
{
  i_thread dest;
  err_t    ret = os.table->thread_create (os.self, &dest, start, arg, error->get_c ());
  if (ret < 0) {
    return Result<Thread, err_t>::err (ret);
  }
  return Result<Thread, err_t>::ok (Thread (*this, dest));
}

Result<Mutex, err_t>
Os::create_mutex ()
{
  i_mutex dest;
  err_t   ret = os.table->mutex_create (os.self, &dest, error->get_c ());
  if (ret < 0) {
    return Result<Mutex, err_t>::err (ret);
  }
  return Result<Mutex, err_t>::ok (Mutex (*this, dest));
}

Result<Cond, err_t>
Os::create_cond ()
{
  i_cond dest;
  err_t  ret = os.table->cond_create (os.self, &dest, error->get_c ());
  if (ret < 0) {
    return Result<Cond, err_t>::err (ret);
  }
  return Result<Cond, err_t>::ok (Cond (*this, dest));
}

Result<Timer, err_t>
Os::create_timer ()
{
  i_timer dest;
  err_t   ret = os.table->timer_create (os.self, &dest, error->get_c ());
  if (ret < 0) {
    return Result<Timer, err_t>::err (ret);
  }
  return Result<Timer, err_t>::ok (Timer (*this, dest));
}

Result<void, err_t>
Os::remove_quiet (const char *fname)
{
  return error->success (os.table->remove_quiet (os.self, fname, error->get_c ()));
}

Result<void, err_t>
Os::unlink (const char *fname)
{
  return error->success (os.table->unlink (os.self, fname, error->get_c ()));
}

Result<bool, err_t>
Os::file_exists (const char *fname)
{
  bool  dest = false;
  err_t ret  = os.table->file_exists (os.self, fname, &dest, error->get_c ());
  if (ret < 0) {
    return Result<bool, err_t>::err (ret);
  }
  return Result<bool, err_t>::ok (dest);
}

struct i_os
Os::get_c ()
{
  return os;
}

SystemOs::SystemOs (ErrorHandler &error, Memory &mem, struct i_os os) : Os (error, os), mem (&mem)
{}

SystemOs::SystemOs (SystemOs &&o) : Os (*o.error, o.os), mem (o.mem)
{
  o.os.self = nullptr;
}

SystemOs::~SystemOs ()
{
  if (os.self != nullptr) {
    system_os_free (os);
  }
}

Result<SystemOs, err_t>
SystemOs::open (ErrorHandler &error, Memory &mem)
{
  struct i_os os;
  err_t       ret = system_os_create (mem.get_c (), &os, error.get_c ());
  if (ret < 0) {
    return Result<SystemOs, err_t>::err (ret);
  }
  return Result<SystemOs, err_t>::ok (SystemOs (error, mem, os));
}

FaultyOs::FaultyOs (ErrorHandler &error, Memory &mem, Os &delegate, struct i_os os)
    : Os (error, os), mem (&mem), delegate (&delegate)
{}

FaultyOs::FaultyOs (FaultyOs &&o) : Os (*o.error, o.os), mem (o.mem), delegate (o.delegate)
{
  o.os.self = nullptr;
}

FaultyOs::~FaultyOs ()
{
  if (os.self != nullptr) {
    faulty_os_free (os);
  }
}

Result<FaultyOs, err_t>
FaultyOs::open (ErrorHandler &error, Memory &mem, Os &delegate)
{
  struct i_os os;
  err_t       ret = faulty_os_create (mem.get_c (), delegate.get_c (), 0.0, &os, error.get_c ());
  if (ret < 0) {
    return Result<FaultyOs, err_t>::err (ret);
  }
  return Result<FaultyOs, err_t>::ok (FaultyOs (error, mem, delegate, os));
}

void
FaultyOs::set_fail (float fail_percent)
{
  faulty_os_set_fail (os, fail_percent);
}

void
FaultyOs::fail_after (int count)
{
  faulty_os_fail_after (os, count);
}

u32
FaultyOs::num_calls ()
{
  return faulty_num_os_calls (os);
}

void
FaultyOs::reset ()
{
  faulty_os_reset (os);
}

File::File (ErrorHandler &error, Os &os, i_file file) : error (&error), os (&os), file (file)
{}

File::File (File &&o) : error (o.error), os (o.os), file (o.file)
{
  o.file.self = nullptr;
}

File::~File ()
{
  if (file.self != nullptr) {
    (void)close ();
  }
}

Result<void, err_t>
File::close ()
{
  err_t ret = os->get_c ().table->close_file (os->get_c ().self, file.self, error->get_c ());
  file.self = nullptr;
  return error->success (ret);
}

Result<void, err_t>
File::fsync ()
{
  return error->success (file.table->fsync (file.self, error->get_c ()));
}

Result<u64, err_t>
File::size ()
{
  return error->check (file.table->file_size (file.self, error->get_c ()));
}

Result<u64, err_t>
File::read_all (void *dest, u64 nbytes)
{
  return error->check (file.table->read_all (file.self, dest, nbytes, error->get_c ()));
}

Result<u64, err_t>
File::pread_all (void *dest, u64 n, u64 offset)
{
  return error->check (file.table->pread_all (file.self, dest, n, offset, error->get_c ()));
}

Result<void, err_t>
File::read_all_expect (void *dest, u64 nbytes)
{
  return error->success (file_read_all_expect (file, dest, nbytes, error->get_c ()));
}

Result<void, err_t>
File::pread_all_expect (void *dest, u64 n, u64 offset)
{
  return error->success (file_pread_all_expect (file, dest, n, offset, error->get_c ()));
}

Result<void, err_t>
File::write_all (const void *src, u64 nbytes)
{
  return error->success (file.table->write_all (file.self, src, nbytes, error->get_c ()));
}

Result<void, err_t>
File::pwrite_all (const void *src, u64 n, u64 offset)
{
  return error->success (file.table->pwrite_all (file.self, src, n, offset, error->get_c ()));
}

Result<void, err_t>
File::writev_all (struct bytes *arrs, int iovcnt)
{
  return error->success (file.table->writev_all (file.self, arrs, iovcnt, error->get_c ()));
}

Result<void, err_t>
File::truncate (u64 bytes)
{
  return error->success (file.table->truncate (file.self, bytes, error->get_c ()));
}

Result<void, err_t>
File::prealloc (u64 bytes)
{
  return error->success (file.table->prealloc (file.self, bytes, error->get_c ()));
}

Result<u64, err_t>
File::seek (u64 offset, seek_t whence)
{
  return error->check (file.table->seek (file.self, offset, whence, error->get_c ()));
}

i_file
File::get_c ()
{
  return file;
}

Mutex::Mutex (Os &os, i_mutex mutex) : os (&os), mutex (mutex)
{}

Mutex::Mutex (Mutex &&o) : os (o.os), mutex (o.mutex)
{
  o.mutex.self = nullptr;
}

Mutex::~Mutex ()
{
  if (mutex.self != nullptr) {
    os->get_c ().table->mutex_free (os->get_c ().self, mutex.self);
  }
}

void
Mutex::lock ()
{
  mutex.table->mutex_lock (mutex.self);
}

void
Mutex::unlock ()
{
  mutex.table->mutex_unlock (mutex.self);
}

i_mutex
Mutex::get_c ()
{
  return mutex;
}

Cond::Cond (Os &os, i_cond cond) : os (&os), cond (cond)
{}

Cond::Cond (Cond &&o) : os (o.os), cond (o.cond)
{
  o.cond.self = nullptr;
}

Cond::~Cond ()
{
  if (cond.self != nullptr) {
    os->get_c ().table->cond_free (os->get_c ().self, cond.self);
  }
}

void
Cond::wait (Mutex &m)
{
  cond.table->cond_wait (cond.self, m.get_c ().self);
}

bool
Cond::timed_wait (Mutex &m, u64 msec)
{
  return cond.table->cond_timed_wait (cond.self, m.get_c ().self, msec);
}

void
Cond::signal ()
{
  cond.table->cond_signal (cond.self);
}

void
Cond::broadcast ()
{
  cond.table->cond_broadcast (cond.self);
}

i_cond
Cond::get_c ()
{
  return cond;
}

Timer::Timer (Os &os, i_timer timer) : os (&os), timer (timer)
{}

Timer::Timer (Timer &&o) : os (o.os), timer (o.timer)
{
  o.timer.self = nullptr;
}

Timer::~Timer ()
{
  if (timer.self != nullptr) {
    os->get_c ().table->timer_free (os->get_c ().self, timer.self);
  }
}

u64
Timer::now_ns ()
{
  return timer.table->timer_now_ns (timer.self);
}

i_timer
Timer::get_c ()
{
  return timer;
}

Thread::Thread (Os &os, i_thread thread) : os (&os), thread (thread)
{}

Thread::Thread (Thread &&o) : os (o.os), thread (o.thread)
{
  o.thread.self = nullptr;
}

Thread::~Thread ()
{
  if (thread.self != nullptr) {
    join ();
  }
}

void
Thread::join ()
{
  os->get_c ().table->thread_join (os->get_c ().self, thread.self);
  thread.self = nullptr;
}

i_thread
Thread::get_c ()
{
  return thread;
}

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
  test_assert (os.get_c ().self != nullptr);

  test_assert (os.remove_quiet (CPP_OS_TEST_FILE).is_ok ());
  test_fail_if (os.file_exists (CPP_OS_TEST_FILE).value ());

  TEST_CASE ("file")
  {
    File f = std::move (os.open_file_rw (CPP_OS_TEST_FILE).value ());
    test_assert (f.get_c ().self != nullptr);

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
    test_assert (t.get_c ().self != nullptr);
    t.join ();
    test_assert_int_equal (flag, 1);

    Mutex m = std::move (os.create_mutex ().value ());
    Cond  c = std::move (os.create_cond ().value ());
    test_assert (m.get_c ().self != nullptr);
    test_assert (c.get_c ().self != nullptr);
    {
      std::lock_guard<Mutex> g (m);
      c.signal ();
      c.broadcast ();
      test_fail_if (c.timed_wait (m, 1));
    }

    Timer timer = std::move (os.create_timer ().value ());
    test_assert (timer.get_c ().self != nullptr);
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
