#pragma once

#include "Platform.hpp"
#include "ns_error.h"

#include <new>
#include <type_traits>
#include <utility>

namespace numstore {

////////////////////////////////////
/// Rust - like error as value
/// like std::expected but c++11

template <class T, class E>
class NODISCARD Result {
  union {
    T value_;
    E error_;
  };

  bool isok;

  /**
   * If T == E, then Result(T t) and Result(E e) are the
   * same. Make a little empty struct to make the
   * constructors different
   */
  struct ETag
  {};

  struct RTag
  {};

  Result (ETag, E e) : error_ (std::move (e)), isok (false) {};
  Result (RTag, T t) : value_ (std::move (t)), isok (true) {};

 public:
  Result (const Result &o) : isok (o.isok)
  {
    if (isok) {
      new (&value_) T (o.value_);
    } else {
      new (&error_) E (o.error_);
    }
  }

  Result (Result &&o) : isok (o.isok)
  {
    if (isok) {
      new (&value_) T (std::move (o.value_));
    } else {
      new (&error_) E (std::move (o.error_));
    }
  }

  ~Result ()
  {
    if (isok) {
      value_.~T ();
    } else {
      error_.~E ();
    }
  }

  static Result<T, E>
  ok (T value)
  {
    return Result (RTag{}, std::move (value));
  }

  static Result<T, E>
  err (E value)
  {
    return Result (ETag{}, std::move (value));
  }

  bool
  is_ok () const
  {
    return isok;
  }

  T &
  value ()
  {
    ASSERT (isok);
    return value_;
  }

  const E &
  error () const
  {
    ASSERT (!isok);
    return error_;
  }
};

template <class E>
class NODISCARD Result<void, E> {
  E    error_;
  bool isok;

  Result (bool isok, E e) : error_ (std::move (e)), isok (isok)
  {}

 public:
  static Result<void, E>
  ok ()
  {
    return Result (true, E ());
  }

  static Result<void, E>
  err (E value)
  {
    return Result (false, std::move (value));
  }

  bool
  is_ok () const
  {
    return isok;
  }

  const E &
  error () const
  {
    ASSERT (!isok);
    return error_;
  }
};

////////////////////////////////////
/// C++ wrapper for error

class ErrorHandler {
 public:
  ErrorHandler () noexcept : e (error_create ())
  {}

  ErrorHandler (const ErrorHandler &)            = delete;
  ErrorHandler &operator= (const ErrorHandler &) = delete;

  NODISCARD error *
  get ()
  {
    return &e;
  }

  NODISCARD bool
  ok () const noexcept
  {
    return e.cause_code == SUCCESS;
  }

  NODISCARD err_t
  code () const noexcept
  {
    return e.cause_code;
  }

  NODISCARD const char *
  message () const noexcept
  {
    return e.cause_msg;
  }

  void
  silence () noexcept
  {
    error_silence (&e);
  }

  void
  unsilence () noexcept
  {
    error_unsilence (&e);
  }

  void
  reset () noexcept
  {
    error_reset (&e);
  }

  // Helpers
  template <typename T>
  Result<T *, err_t>
  non_null (T *ptr)
  {
    if (ptr == nullptr) {
      return Result<T *, err_t>::err (code ());
    } else {
      return Result<T *, err_t>::ok (ptr);
    }
  }

  template <typename T, typename U = typename std::make_unsigned<T>::type>
  Result<U, err_t>
  check (T val)
  {
    static_assert (std::is_signed<T>::value, "T must be signed");
    if (val < 0) {
      return Result<U, err_t>::err (code ());
    }
    return Result<U, err_t>::ok (static_cast<U> (val));
  }

  Result<void, err_t>
  success (err_t ret)
  {
    if (ret < 0) {
      return Result<void, err_t>::err (code ());
    }
    return Result<void, err_t>::ok ();
  }

 private:
  error e;
};

} // namespace numstore
