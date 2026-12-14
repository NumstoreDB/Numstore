#pragma once

#include "numstore/core/logging.h"  // i_log...
#include "numstore/core/platform.h" // UNREACHABLE_HINT, HEADER_FUNC

#ifdef __cplusplus
extern "C" {
#endif

#define crash()              \
  do {                       \
    UNREACHABLE_WARN_PUSH () \
    *(volatile int *)0 = 1;  \
    UNREACHABLE_HINT ();     \
    UNREACHABLE_WARN_POP ()  \
  }                          \
  while (0)

#define UNIMPLEMENTED() UNREACHABLE ()

#define UNREACHABLE() \
  do {                \
    crash ();         \
  }                   \
  while (0)

#ifndef NDEBUG

////////////////////////////////////////////////////////////
/// PANIC

#  define panic(msg)                    \
    do {                                \
      i_log_error ("PANIC! %s\n", msg); \
      i_log_flush ();                   \
      crash ();                         \
    }                                   \
    while (0)

////////////////////////////////////////////////////////////
/// ASSERT

#  define ASSERT(expr)                                                                   \
    do {                                                                                 \
      if (!(expr)) {                                                                     \
        i_log_assert ("%s failed at %s:%d (%s)\n", #expr, __FILE__, __LINE__, __func__); \
        i_log_flush ();                                                                  \
        crash ();                                                                        \
      }                                                                                  \
    }                                                                                    \
    while (0)

HEADER_FUNC void *
non_null (void *ptr)
{
  ASSERT (ptr != NULL);
  return ptr;
}

HEADER_FUNC int
gte0 (int val)
{
  ASSERT (val >= 0);
  return val;
}

#  define ASSERT_NN(ptr) non_null (ptr)
#  define ASSERT_GTE0(v) gte0 (v)

#  define DEFINE_DBG_ASSERT(type, name, var, body) \
    HEADER_FUNC void name##_assert__ (const type *var) body

#  define DBG_ASSERT(name, expr) name##_assert__ (expr)

#  define DBG_ASSERT_IF_NN(name, expr) \
    do {                               \
      if ((expr) != NULL) {            \
        name##_assert__ (expr);        \
      }                                \
    }                                  \
    while (0)

#else

// Throw a compile time error to discourage various debug macros
#  define NOT_FOR_PRODUCTION() // typedef char
                               // PANIC_in_release_mode_is_not_allowed[-1]

// Release doesn't allow these two
#  define panic(msg)           NOT_FOR_PRODUCTION ()

// Little trick to convince the compiler that the expression is being used
#  define ASSERT(expr)         ((void)sizeof ((expr) ? 1 : 0))

#  define DEFINE_DBG_ASSERT(type, name, var, body)     \
    HEADER_FUNC void name##_assert (const type *(var)) \
    {                                                  \
      (void)(var);                                     \
    }

#  define ASSERT_NN(ptr) ptr
#  define ASSERT_GTE0(v) v

#  define DBG_ASSERT(name, expr) ((void)sizeof ((expr)))

#  define DBG_ASSERT_IF_NN(name, expr)
#endif

#ifdef __cplusplus
}
#endif
