#include "numstore.h"
#include "numstore/core/stdtypes.h"

#ifndef NDEBUG
#  include "numstore/core/testing.h"
#endif

#ifndef NDEBUG
TEST (0010_plan_call_after_failed_query)
{
  test_assert_int_equal (ns_cleanup ("test"), 0);
  nsdb_t *db = ns_open ("test");
  test_assert (db != NULL);

  u32 src[4] = {0, 1, 2, 3};
  u32 dest[4];
  test_assert_int_equal (ns_execute (db, NULL, "create foo u32"), 0);
  test_assert_int_equal (ns_write (db, NULL, src, sizeof src, "insert foo 0 4"), 4);

  nsdb_plan_t *plan = ns_plan_fcreate (db, "read foo");
  test_assert (plan != NULL);

  // Something unrelated fails and nobody reads the error
  test_assert (ns_execute (db, NULL, "this is not a query") != 0);

  // Run the plan
  //
  // This crashed on the clean error assert (and in a release build the
  // plan ran with the stale error of the query above)
  //      CAUSE:
  //          ns_execute / ns_read / ... reset the database error before they
  //          run, the ns_plan_* functions didn't
  //      NOW:
  //          every call works on an error of its own, so the pending error
  //          of the database can't reach it. Nothing resets the database's
  //          error any more - it stays until someone takes it
  test_assert_int_equal (ns_plan_read (plan, NULL, dest, sizeof dest), 4);

  // The error of the bad query is still there, and it is taken once
  test_assert (ns_plan_strerror (plan, false) != NULL);
  test_assert (ns_plan_strerror (plan, false) == NULL);

  // A plan that fails doesn't poison the next call either
  nsdb_plan_t *bad = ns_plan_fcreate (db, "read nope");
  test_assert (bad != NULL);
  test_assert (ns_plan_read (bad, NULL, dest, sizeof dest) < 0);
  test_assert_int_equal (ns_plan_read (plan, NULL, dest, sizeof dest), 4);
  test_assert (ns_strerror (db, false) != NULL);

  nsdb_var_t *var = ns_plan_get_var (plan, NULL);
  test_assert (var != NULL);
  test_assert_int_equal (ns_var_len (var), 4);
  ns_var_free (var);

  ns_plan_free (bad);
  ns_plan_free (plan);
  test_assert_int_equal (ns_close (db), 0);
}
#endif
