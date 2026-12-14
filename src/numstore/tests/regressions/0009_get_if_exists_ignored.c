#include "numstore.h"
#include "numstore/core/stdtypes.h"

#ifndef NDEBUG
#  include "numstore/core/testing.h"
#endif

#ifndef NDEBUG
TEST (0009_get_if_exists_ignored)
{
  test_assert_int_equal (ns_cleanup ("test"), 0);
  nsdb_t *db = ns_open ("test");
  test_assert (db != NULL);

  // Get a variable that doesn't exist
  //
  // FIXED
  //      CAUSE:
  //          nsdb_plan_get_var passed false to numstore_get instead of the
  //          if_exists flag of the query, so the miss was an error
  //      FIX:
  //          nsdb_plan_get_var turns its query into a get (query_to_get),
  //          passes that flag and returns NULL with a clean error on a
  //          miss. NULL from a get is only a failure when ns_strerror
  //          isn't NULL - pynumstore returns None and numstore-rs returns
  //          Ok(None) for it
  nsdb_var_t *var = ns_get_var (db, NULL, "get if exists nope");
  test_assert (var == NULL);
  test_assert (ns_strerror (db, false) == NULL);

  // delete has the flag too
  var = ns_get_var (db, NULL, "delete if exists nope");
  test_assert (var == NULL);
  test_assert (ns_strerror (db, false) == NULL);

  // Without the flag a miss is still an error
  var = ns_get_var (db, NULL, "get nope");
  test_assert (var == NULL);
  test_assert (ns_strerror (db, false) != NULL);

  // And a variable that exists comes back either way
  test_assert_int_equal (ns_execute (db, NULL, "create foo u32"), 0);
  var = ns_get_var (db, NULL, "get if exists foo");
  test_assert (var != NULL);
  ns_var_free (var);

  test_assert_int_equal (ns_close (db), 0);
}
#endif
