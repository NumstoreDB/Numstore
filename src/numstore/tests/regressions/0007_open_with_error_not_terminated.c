#include "numstore.h"

#include <string.h>

#ifndef NDEBUG
#  include "numstore/core/testing.h"
#endif

#ifndef NDEBUG
TEST (0007_open_with_error_not_terminated)
{
  // The error string of a failed open wasn't null terminated
  //      CAUSE:
  //          ns_open_with_error copied MIN (cmlen, elen) bytes of the message
  //          and never wrote the terminator

  TEST_CASE ("ns_open_with_error terminates the message")
  {
    char erstr[MAX_ERRSTR_LEN];
    memset (erstr, 'x', sizeof erstr);

    test_assert (ns_open_with_error ("/no/such/dir/db", erstr, sizeof erstr) == NULL);
    test_assert (memchr (erstr, '\0', sizeof erstr) != NULL);
    test_assert (erstr[0] != '\0');
  }

  TEST_CASE ("ns_open_with_error truncates to a short buffer")
  {
    char erstr[4];
    memset (erstr, 'x', sizeof erstr);

    test_assert (ns_open_with_error ("/no/such/dir/db", erstr, sizeof erstr) == NULL);
    test_assert_int_equal (erstr[3], '\0');
  }
}
#endif
