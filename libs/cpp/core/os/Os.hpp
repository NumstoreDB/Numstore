#pragma once

#include "Error.hpp"
#include "os/Memory.hpp"
#include "os/ns_os.h"

namespace numstore {

class File;
class Mutex;
class Cond;
class Timer;
class Thread;

class Os {
 public:
  Os (const Os &)            = delete;
  Os &operator= (const Os &) = delete;

  Result<File, err_t> open_file_rw (const char *fname);
  Result<File, err_t> open_file_r (const char *fname);
  Result<File, err_t> open_file_w (const char *fname);
  Result<Thread, err_t> create_thread (void *(*start) (void *), void *arg);
  Result<Mutex, err_t> create_mutex ();
  Result<Cond, err_t> create_cond ();
  Result<Timer, err_t> create_timer ();

  Result<void, err_t>
  remove_quiet (const char *fname)
  {
    return error->success (os.table->remove_quiet (os.self, fname, error->get ()));
  }

  Result<void, err_t>
  unlink (const char *fname)
  {
    return error->success (os.table->unlink (os.self, fname, error->get ()));
  }

  Result<bool, err_t>
  file_exists (const char *fname)
  {
    bool  dest = false;
    err_t ret  = os.table->file_exists (os.self, fname, &dest, error->get ());
    if (ret < 0) {
      return Result<bool, err_t>::err (ret);
    }
    return Result<bool, err_t>::ok (dest);
  }

  struct i_os
  get ()
  {
    return os;
  }

 protected:
  Os (ErrorHandler &error, struct i_os os) : error (&error), os (os)
  {}

  ErrorHandler *error;
  struct i_os   os;
};

class SystemOs : public Os {
 public:
  SystemOs (SystemOs &&o) : Os (*o.error, o.os), mem (o.mem)
  {
    o.os.self = nullptr;
  }

  ~SystemOs ()
  {
    if (os.self != nullptr) {
      system_os_free (os);
    }
  }

  static Result<SystemOs, err_t>
  open (ErrorHandler &error, Memory &mem)
  {
    struct i_os os;
    err_t       ret = system_os_create (mem.get (), &os, error.get ());
    if (ret < 0) {
      return Result<SystemOs, err_t>::err (ret);
    }
    return Result<SystemOs, err_t>::ok (SystemOs (error, mem, os));
  }

 private:
  SystemOs (ErrorHandler &error, Memory &mem, struct i_os os) : Os (error, os), mem (&mem)
  {}

  Memory *mem;
};

class FaultyOs : public Os {
 public:
  FaultyOs (FaultyOs &&o) : Os (*o.error, o.os), mem (o.mem), delegate (o.delegate)
  {
    o.os.self = nullptr;
  }

  ~FaultyOs ()
  {
    if (os.self != nullptr) {
      faulty_os_free (os);
    }
  }

  static Result<FaultyOs, err_t>
  open (ErrorHandler &error, Memory &mem, Os &delegate)
  {
    struct i_os os;
    err_t       ret = faulty_os_create (mem.get (), delegate.get (), 0.0, &os, error.get ());
    if (ret < 0) {
      return Result<FaultyOs, err_t>::err (ret);
    }
    return Result<FaultyOs, err_t>::ok (FaultyOs (error, mem, delegate, os));
  }

  void
  set_fail (float fail_percent)
  {
    faulty_os_set_fail (os, fail_percent);
  }

  void
  fail_after (int count)
  {
    faulty_os_fail_after (os, count);
  }

  u32
  num_calls ()
  {
    return faulty_num_os_calls (os);
  }

  void
  reset ()
  {
    faulty_os_reset (os);
  }

 private:
  FaultyOs (ErrorHandler &error, Memory &mem, Os &delegate, struct i_os os)
      : Os (error, os), mem (&mem), delegate (&delegate)
  {}

  Memory *mem;
  Os     *delegate;
};

class File {
 public:
  File (File &&o) : error (o.error), os (o.os), file (o.file)
  {
    o.file.self = nullptr;
  }

  File (const File &)            = delete;
  File &operator= (const File &) = delete;

  ~File ()
  {
    if (file.self != nullptr) {
      (void)close ();
    }
  }

  Result<void, err_t>
  close ()
  {
    err_t ret = os->get ().table->close_file (os->get ().self, file.self, error->get ());
    file.self = nullptr;
    return error->success (ret);
  }

  Result<void, err_t>
  fsync ()
  {
    return error->success (file.table->fsync (file.self, error->get ()));
  }

  Result<u64, err_t>
  size ()
  {
    return error->check (file.table->file_size (file.self, error->get ()));
  }

  Result<u64, err_t>
  read_all (void *dest, u64 nbytes)
  {
    return error->check (file.table->read_all (file.self, dest, nbytes, error->get ()));
  }

  Result<u64, err_t>
  pread_all (void *dest, u64 n, u64 offset)
  {
    return error->check (file.table->pread_all (file.self, dest, n, offset, error->get ()));
  }

  Result<void, err_t>
  read_all_expect (void *dest, u64 nbytes)
  {
    return error->success (file_read_all_expect (file, dest, nbytes, error->get ()));
  }

  Result<void, err_t>
  pread_all_expect (void *dest, u64 n, u64 offset)
  {
    return error->success (file_pread_all_expect (file, dest, n, offset, error->get ()));
  }

  Result<void, err_t>
  write_all (const void *src, u64 nbytes)
  {
    return error->success (file.table->write_all (file.self, src, nbytes, error->get ()));
  }

  Result<void, err_t>
  pwrite_all (const void *src, u64 n, u64 offset)
  {
    return error->success (file.table->pwrite_all (file.self, src, n, offset, error->get ()));
  }

  Result<void, err_t>
  writev_all (struct bytes *arrs, int iovcnt)
  {
    return error->success (file.table->writev_all (file.self, arrs, iovcnt, error->get ()));
  }

  Result<void, err_t>
  truncate (u64 bytes)
  {
    return error->success (file.table->truncate (file.self, bytes, error->get ()));
  }

  Result<void, err_t>
  prealloc (u64 bytes)
  {
    return error->success (file.table->prealloc (file.self, bytes, error->get ()));
  }

  Result<u64, err_t>
  seek (u64 offset, seek_t whence)
  {
    return error->check (file.table->seek (file.self, offset, whence, error->get ()));
  }

  i_file
  get ()
  {
    return file;
  }

 private:
  friend class Os;

  File (ErrorHandler &error, Os &os, i_file file) : error (&error), os (&os), file (file)
  {}

  ErrorHandler *error;
  Os           *os;
  i_file        file;
};

class Mutex {
 public:
  Mutex (Mutex &&o) : os (o.os), mutex (o.mutex)
  {
    o.mutex.self = nullptr;
  }

  Mutex (const Mutex &)            = delete;
  Mutex &operator= (const Mutex &) = delete;

  ~Mutex ()
  {
    if (mutex.self != nullptr) {
      os->get ().table->mutex_free (os->get ().self, mutex.self);
    }
  }

  void
  lock ()
  {
    mutex.table->mutex_lock (mutex.self);
  }

  void
  unlock ()
  {
    mutex.table->mutex_unlock (mutex.self);
  }

  i_mutex
  get ()
  {
    return mutex;
  }

 private:
  friend class Os;

  Mutex (Os &os, i_mutex mutex) : os (&os), mutex (mutex)
  {}

  Os     *os;
  i_mutex mutex;
};

class Cond {
 public:
  Cond (Cond &&o) : os (o.os), cond (o.cond)
  {
    o.cond.self = nullptr;
  }

  Cond (const Cond &)            = delete;
  Cond &operator= (const Cond &) = delete;

  ~Cond ()
  {
    if (cond.self != nullptr) {
      os->get ().table->cond_free (os->get ().self, cond.self);
    }
  }

  void
  wait (Mutex &m)
  {
    cond.table->cond_wait (cond.self, m.get ().self);
  }

  bool
  timed_wait (Mutex &m, u64 msec)
  {
    return cond.table->cond_timed_wait (cond.self, m.get ().self, msec);
  }

  void
  signal ()
  {
    cond.table->cond_signal (cond.self);
  }

  void
  broadcast ()
  {
    cond.table->cond_broadcast (cond.self);
  }

  i_cond
  get ()
  {
    return cond;
  }

 private:
  friend class Os;

  Cond (Os &os, i_cond cond) : os (&os), cond (cond)
  {}

  Os    *os;
  i_cond cond;
};

class Timer {
 public:
  Timer (Timer &&o) : os (o.os), timer (o.timer)
  {
    o.timer.self = nullptr;
  }

  Timer (const Timer &)            = delete;
  Timer &operator= (const Timer &) = delete;

  ~Timer ()
  {
    if (timer.self != nullptr) {
      os->get ().table->timer_free (os->get ().self, timer.self);
    }
  }

  u64
  now_ns ()
  {
    return timer.table->timer_now_ns (timer.self);
  }

  i_timer
  get ()
  {
    return timer;
  }

 private:
  friend class Os;

  Timer (Os &os, i_timer timer) : os (&os), timer (timer)
  {}

  Os     *os;
  i_timer timer;
};

class Thread {
 public:
  Thread (Thread &&o) : os (o.os), thread (o.thread)
  {
    o.thread.self = nullptr;
  }

  Thread (const Thread &)            = delete;
  Thread &operator= (const Thread &) = delete;

  ~Thread ()
  {
    if (thread.self != nullptr) {
      join ();
    }
  }

  void
  join ()
  {
    os->get ().table->thread_join (os->get ().self, thread.self);
    thread.self = nullptr;
  }

  i_thread
  get ()
  {
    return thread;
  }

 private:
  friend class Os;

  Thread (Os &os, i_thread thread) : os (&os), thread (thread)
  {}

  Os      *os;
  i_thread thread;
};

inline Result<File, err_t>
Os::open_file_rw (const char *fname)
{
  i_file dest;
  err_t  ret = os.table->open_file_rw (os.self, &dest, fname, error->get ());
  if (ret < 0) {
    return Result<File, err_t>::err (ret);
  }
  return Result<File, err_t>::ok (File (*error, *this, dest));
}

inline Result<File, err_t>
Os::open_file_r (const char *fname)
{
  i_file dest;
  err_t  ret = os.table->open_file_r (os.self, &dest, fname, error->get ());
  if (ret < 0) {
    return Result<File, err_t>::err (ret);
  }
  return Result<File, err_t>::ok (File (*error, *this, dest));
}

inline Result<File, err_t>
Os::open_file_w (const char *fname)
{
  i_file dest;
  err_t  ret = os.table->open_file_w (os.self, &dest, fname, error->get ());
  if (ret < 0) {
    return Result<File, err_t>::err (ret);
  }
  return Result<File, err_t>::ok (File (*error, *this, dest));
}

inline Result<Thread, err_t>
Os::create_thread (void *(*start) (void *), void *arg)
{
  i_thread dest;
  err_t    ret = os.table->thread_create (os.self, &dest, start, arg, error->get ());
  if (ret < 0) {
    return Result<Thread, err_t>::err (ret);
  }
  return Result<Thread, err_t>::ok (Thread (*this, dest));
}

inline Result<Mutex, err_t>
Os::create_mutex ()
{
  i_mutex dest;
  err_t   ret = os.table->mutex_create (os.self, &dest, error->get ());
  if (ret < 0) {
    return Result<Mutex, err_t>::err (ret);
  }
  return Result<Mutex, err_t>::ok (Mutex (*this, dest));
}

inline Result<Cond, err_t>
Os::create_cond ()
{
  i_cond dest;
  err_t  ret = os.table->cond_create (os.self, &dest, error->get ());
  if (ret < 0) {
    return Result<Cond, err_t>::err (ret);
  }
  return Result<Cond, err_t>::ok (Cond (*this, dest));
}

inline Result<Timer, err_t>
Os::create_timer ()
{
  i_timer dest;
  err_t   ret = os.table->timer_create (os.self, &dest, error->get ());
  if (ret < 0) {
    return Result<Timer, err_t>::err (ret);
  }
  return Result<Timer, err_t>::ok (Timer (*this, dest));
}

} // namespace numstore
