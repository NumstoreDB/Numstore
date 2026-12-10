#pragma once

#include "Platform.hpp"
#include "ns_error.h"

#include <string_view>

namespace numstore {

////////////////////////////////////
/// Rust - like error as value
/// like std::expected but c++11

template <class T, class E>
class NODISCARD Result {
  union {
    T value;
    E error;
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

  Result (ETag tag, E e) : error (std::move (e)), isok (false) {};
  Result (RTag tag, T t) : value (std::move (t)), isok (true) {};

 public:
  Result (const Result &o) : isok (o.isok)
  {
    if (isok) {
      new (&value) T (o.value);
    } else {
      new (&error) E (o.error);
    }
  }

  Result (Result &&o) : isok (o.isok)
  {
    if (isok) {
      new (&value) T (std::move (o.value));
    } else {
      new (&error) E (std::move (o.error));
    }
  }

  ~Result ()
  {
    if (isok) {
      value.~T ();
    } else {
      error.~E ();
    }
  }

  static Result<T, E>
  ok (T value)
  {
    return Result (RTag{}, value);
  }

  static Result<T, E>
  err (E value)
  {
    return Result (ETag{}, value);
  }
};

////////////////////////////////////
/// C++ wrapper for error

class ErrorHandler {
 public:
  ErrorHandler () noexcept : e (error_create ())
  {}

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

  [[nodiscard]] std::string_view
  message () const noexcept
  {
    return {e.cause_msg, e.cmlen};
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
  Result<void *, err_t>
  non_null (void *ptr)
  {
    if (ptr == nullptr) {
      return Result<void *, err_t>::err (code ());
    } else {
      return Result<void *, err_t>::ok (ptr);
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

 private:
  error e;
};

} // namespace numstore
