/// Copyright 2026 Theo Lincke
///
/// Licensed under the Apache License, Version 2.0 (the "License");
/// you may not use this file except in compliance with the License.
/// You may obtain a copy of the License at
///
///     http://www.apache.org/licenses/LICENSE-2.0
///
/// Unless required by applicable law or agreed to in writing, software
/// distributed under the License is distributed on an "AS IS" BASIS,
/// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
/// See the License for the specific language governing permissions and
/// limitations under the License.

#pragma once

#include "ns_error.h"

#include <expected>
#include <string_view>

namespace numstore {

////////////////////////////////////
/// Error codes
///
/// The C err_code values, scoped. Every value is the C constant, so a
/// static_cast between err_t and Errc is exact.

enum class Errc : err_t
{
  Success                 = SUCCESS,
  Io                      = ERR_IO,
  NoMemory                = ERR_NOMEM,
  ArithmeticOverflow      = ERR_ARITH,
  Corrupt                 = ERR_CORRUPT,
  InvalidArgument         = ERR_INVALID_ARGUMENT,
  PageOutOfRange          = ERR_PG_OUT_OF_RANGE,
  Syntax                  = ERR_SYNTAX,
  Interp                  = ERR_INTERP,
  RptreePageStackOverflow = ERR_RPTREE_PAGE_STACK_OVERFLOW,
  DuplicateVariable       = ERR_DUPLICATE_VARIABLE,
  VariableNotFound        = ERR_VARIABLE_NE,
  DuplicateCommit         = ERR_DUPLICATE_COMMIT,
  Unhandled               = ERR_UNHANDLED,
  TooManyFiles            = ERR_TOO_MANY_FILES,
  TooManyThreads          = ERR_TOO_MANY_THREADS,
#ifndef NDEBUG
  Crashed = ERR_CRASHED,
#endif
};

template <class T>
using Result = std::expected<T, Errc>;

// A C return code as a Result
//
//   Result<void> r = check (some_c_function (..., e.get ()));
[[nodiscard]] inline Result<void>
check (err_t ret) noexcept
{
  if (ret < SUCCESS) [[unlikely]] {
    return std::unexpected (static_cast<Errc> (err_t_cast (ret)));
  }
  return {};
}

////////////////////////////////////
/// Error
///
/// Owns a C error. Pass get () to the C functions.

class Error {
 public:
  Error () noexcept : e_ (error_create ()) {}

  [[nodiscard]] error *get () noexcept { return &e_; }
  [[nodiscard]] const error *get () const noexcept { return &e_; }

  [[nodiscard]] bool ok () const noexcept { return e_.cause_code == SUCCESS; }
  [[nodiscard]] Errc code () const noexcept { return static_cast<Errc> (e_.cause_code); }
  [[nodiscard]] std::string_view message () const noexcept { return {e_.cause_msg, e_.cmlen}; }

  void silence () noexcept { error_silence (&e_); }
  void unsilence () noexcept { error_unsilence (&e_); }
  void reset () noexcept { error_reset (&e_); }

 private:
  error e_;
};

} // namespace numstore
