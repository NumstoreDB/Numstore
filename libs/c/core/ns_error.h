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

/**
 * @file
 * @brief Useful error handling with strings
 *
 * The approach to error handling in numstore is to
 * pass around an error struct with a message buffer
 * and assign return codes for error handling results
 */

#ifndef ERROR_H
#define ERROR_H

#include "ns_csx_assert.h"
#include "ns_platform.h" // PRINTF_ATTR / unlikely
#include "ns_stdtypes.h" // u32
#include "ns_utils.h"    // FPREFIX_STR

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

enum err_code
{
  SUCCESS                        = 0,  // Operation completed successfully.
  ERR_IO                         = -1, // Generic I/O error (read, write, or fsync failure).
  ERR_NOMEM                      = -2, // Memory allocation failed.
  ERR_ARITH                      = -3, // Integer arithmetic overflow detected.
  ERR_CORRUPT                    = -4, // Corrupted data - user might've tampered with something
  ERR_INVALID_ARGUMENT           = -5, // User provided an invalid argument
  ERR_PG_OUT_OF_RANGE            = -6,
  ERR_SYNTAX                     = -7,
  ERR_INTERP                     = -8,
  ERR_RPTREE_PAGE_STACK_OVERFLOW = -9,
  ERR_DUPLICATE_VARIABLE         = -10,
  ERR_VARIABLE_NE                = -11,
  ERR_DUPLICATE_COMMIT           = -12,
  ERR_UNHANDLED                  = -13,
  ERR_TOO_MANY_FILES             = -14,
  ERR_TOO_MANY_THREADS           = -15,
  ERR_TIMEDOUT                   = -16,

#ifndef NDEBUG
  ERR_CRASHED = -17,
#endif
};

typedef int err_t;

// The most negative error code - the bottom of the valid err_t range
#ifndef NDEBUG
#  define ERR_MIN ERR_CRASHED
#else
#  define ERR_MIN ERR_TOO_MANY_THREADS
#endif

/// Cast [i] to an err_t, asserting it is SUCCESS or a known error code.
/// Use this where a wider integer (an i64 result, an int from elsewhere) is
/// turned into an err_t, so a stray positive value or a garbage code can't
/// pass for an error.
HEADER_FUNC err_t
err_t_cast (const i64 i)
{
  ASSERT (i <= SUCCESS && i >= ERR_MIN);
  return (err_t)i;
}

typedef struct
{
  err_t cause_code;     // Machine-readable error code. @c SUCCESS when no error is
                        // pending.
  char  cause_msg[256]; // Null-terminated human-readable description of the
                        // failure.
  u32   cmlen;          // Length of @c cause_msg in bytes, excluding the null terminator.
  bool  disable_log;    // disable the error log temporarily
} error;

DEFINE_DBG_ASSERT (error, clean_error, e, {
  ASSERT (e);
  ASSERT (e->cause_code == SUCCESS);
  ASSERT (e->cmlen == 0);
})

typedef err_t (*isvalid_func) (void *ctx, error *e);

error error_create (void);
void error_silence (error *e);
void error_unsilence (error *e);
err_t error_causef (error *e, err_t c, const char *fmt, ...) PRINTF_ATTR (3, 4);
void error_log_consume (error *e);

err_t error_trace_at (error *e, const char *file, int line, const char *func);
#define error_trace(e) error_trace_at ((e), FPREFIX_ARGS)

#define WRAP(expr)                     \
  do {                                 \
    if (unlikely ((expr) < SUCCESS)) { \
      return error_trace (e);          \
    }                                  \
  }                                    \
  while (0)

#define WRAP_GOTO(expr, label)         \
  do {                                 \
    if (unlikely ((expr) < SUCCESS)) { \
      goto label;                      \
    }                                  \
  }                                    \
  while (0)

#define CHECK_UNHANDLED_ERROR(e)      \
  do {                                \
    if ((e)->cause_code < 0) {        \
      return error_causef (           \
          (e),                        \
          ERR_UNHANDLED,              \
          "Unhandled error: %d %.*s", \
          (e)->cause_code,            \
          (int)(e)->cmlen,            \
          (e)->cause_msg              \
      );                              \
    }                                 \
  }                                   \
  while (0)

#define error_reset(e)   \
  do {                   \
    (e)->cause_code = 0; \
    (e)->cmlen      = 0; \
  }                      \
  while (0)

#include <stddef.h>

#ifdef NDEBUG
#  define FAULT(expr, label) unlikely (expr)
#endif

#ifdef __cplusplus
}
#endif

#endif // ERROR_H
