#pragma once

#include "numstore/core/Error.hpp"
#include "numstore/core/bytes.h"
#include "numstore/core/os/Memory.hpp"
#include "numstore/core/os/os.h"
#include "numstore/core/stdtypes.h"

namespace numstore {

class File;
class Mutex;
class Cond;
class Timer;
class Thread;

/**
 * Base os class - can't be constructed, use
 * SystemOs or FaultyOs for base instantiations
 */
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

  Result<void, err_t> remove_quiet (const char *fname);
  Result<void, err_t> unlink (const char *fname);
  Result<bool, err_t> file_exists (const char *fname);

  struct i_os get_c ();

 protected:
  Os (ErrorHandler &error, struct i_os os);

  ErrorHandler *error;
  struct i_os   os;
};

class SystemOs : public Os {
 public:
  SystemOs (SystemOs &&o);
  ~SystemOs ();

  static Result<SystemOs, err_t> open (ErrorHandler &error, Memory &mem);

 private:
  SystemOs (ErrorHandler &error, Memory &mem, struct i_os os);

  Memory *mem;
};

class FaultyOs : public Os {
 public:
  FaultyOs (FaultyOs &&o);
  ~FaultyOs ();

  static Result<FaultyOs, err_t> open (ErrorHandler &error, Memory &mem, Os &delegate);

  void set_fail (float fail_percent);
  void fail_after (int count);
  u32 num_calls ();
  void reset ();

 private:
  FaultyOs (ErrorHandler &error, Memory &mem, Os &delegate, struct i_os os);

  Memory *mem;
  Os     *delegate;
};

class File {
 public:
  File (File &&o);

  ~File ();

  Result<void, err_t> close ();
  Result<void, err_t> fsync ();
  Result<u64, err_t> size ();
  Result<u64, err_t> read_all (void *dest, u64 nbytes);
  Result<u64, err_t> pread_all (void *dest, u64 n, u64 offset);
  Result<void, err_t> read_all_expect (void *dest, u64 nbytes);
  Result<void, err_t> pread_all_expect (void *dest, u64 n, u64 offset);
  Result<void, err_t> write_all (const void *src, u64 nbytes);
  Result<void, err_t> pwrite_all (const void *src, u64 n, u64 offset);
  Result<void, err_t> writev_all (struct bytes *arrs, int iovcnt);
  Result<void, err_t> truncate (u64 bytes);
  Result<void, err_t> prealloc (u64 bytes);
  Result<u64, err_t> seek (u64 offset, seek_t whence);

  i_file get_c ();

 private:
  friend class Os;

  File (ErrorHandler &error, Os &os, i_file file);

  ErrorHandler *error;
  Os           *os;
  i_file        file;
};

class Mutex {
 public:
  Mutex (Mutex &&o);

  ~Mutex ();

  void lock ();
  void unlock ();

  i_mutex get_c ();

 private:
  friend class Os;

  Mutex (Os &os, i_mutex mutex);

  Os     *os;
  i_mutex mutex;
};

class Cond {
 public:
  Cond (Cond &&o);

  ~Cond ();

  void wait (Mutex &m);
  bool timed_wait (Mutex &m, u64 msec);
  void signal ();
  void broadcast ();

  i_cond get_c ();

 private:
  friend class Os;

  Cond (Os &os, i_cond cond);

  Os    *os;
  i_cond cond;
};

class Timer {
 public:
  Timer (Timer &&o);

  ~Timer ();

  u64 now_ns ();

  i_timer get_c ();

 private:
  friend class Os;

  Timer (Os &os, i_timer timer);

  Os     *os;
  i_timer timer;
};

class Thread {
 public:
  Thread (Thread &&o);

  ~Thread ();

  void join ();

  i_thread get_c ();

 private:
  friend class Os;

  Thread (Os &os, i_thread thread);

  Os      *os;
  i_thread thread;
};

} // namespace numstore
