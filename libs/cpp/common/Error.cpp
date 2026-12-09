#include "common/Error.hpp"

#include "ns_testing.h"

namespace numstore {

#ifndef NDEBUG

TEST (cpp_error_check)
{
  TEST_CASE ("success is a value")
  {
    test_assert (check (SUCCESS).has_value ());
  }

  TEST_CASE ("an error code is the matching Errc")
  {
    Result<void> r = check (ERR_CORRUPT);
    test_fail_if (r.has_value ());
    test_assert (r.error () == Errc::Corrupt);
  }
}

TEST (cpp_error_wraps_c_error)
{
  Error err;
  err.silence ();
  test_assert (err.ok ());

  TEST_CASE ("error_causef writes through get ()")
  {
    error_causef (err.get (), ERR_SYNTAX, "bad token %d", 7);
    test_assert (err.code () == Errc::Syntax);
    test_assert (err.message () == "bad token 7");
  }

  TEST_CASE ("reset clears it")
  {
    err.reset ();
    test_assert (err.ok ());
  }
}

#endif // NDEBUG

} // namespace numstore
