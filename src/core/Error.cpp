#include "numstore/core/Error.hpp"

#include "numstore/core/testing.h"

#include <string>

namespace numstore {

ErrorHandler::ErrorHandler () : e (error_create ())
{}

error *
ErrorHandler::get_c ()
{
  return &e;
}

bool
ErrorHandler::ok () const
{
  return e.cause_code == SUCCESS;
}

err_t
ErrorHandler::code () const
{
  return e.cause_code;
}

const char *
ErrorHandler::message () const
{
  return e.cause_msg;
}

void
ErrorHandler::silence ()
{
  error_silence (&e);
}

void
ErrorHandler::unsilence ()
{
  error_unsilence (&e);
}

void
ErrorHandler::reset ()
{
  error_reset (&e);
}

Result<void, err_t>
ErrorHandler::success (err_t ret)
{
  if (ret < 0) {
    return Result<void, err_t>::err (code ());
  }
  return Result<void, err_t>::ok ();
}

#ifndef NDEBUG

TEST (cpp_error_smoke)
{
  ErrorHandler err;
  err.silence ();
  test_assert (err.ok ());

  TEST_CASE ("error_causef writes through get_c ()")
  {
    error_causef (err.get_c (), ERR_SYNTAX, "bad token %d", 7);
    test_fail_if (err.ok ());
    test_assert_int_equal (err.code (), ERR_SYNTAX);
    test_assert (std::string (err.message ()) == "bad token 7");
  }

  TEST_CASE ("helpers carry the code")
  {
    int x = 0;
    test_assert (err.non_null (&x).is_ok ());
    test_assert_int_equal (err.non_null<int> (nullptr).error (), ERR_SYNTAX);
    test_assert_int_equal ((int)err.check ((i32)3).value (), 3);
    test_assert_int_equal (err.check ((i32)-1).error (), ERR_SYNTAX);
    test_assert (err.success (SUCCESS).is_ok ());
    test_assert_int_equal (err.success (ERR_SYNTAX).error (), ERR_SYNTAX);
  }

  TEST_CASE ("reset clears it")
  {
    err.reset ();
    test_assert (err.ok ());
  }

  err.unsilence ();
}

#endif // NDEBUG

} // namespace numstore
