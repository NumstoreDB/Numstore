#include "numstore/nslang/tokens.h"

#include "numstore/core/csx_assert.h"
#include "numstore/core/string.h"

#ifndef NDEBUG
#  include "numstore/core/testing.h"
#endif

#include <stddef.h>

bool
token_equal (const struct token *left, const struct token *right)
{
  if (left->type != right->type) {
    return false;
  }

  switch (left->type) {
      // Other
    case TT_STRING:
    case TT_IDENTIFIER: {
      // TODO: the right side is measured with left's length, so "ab" equals
      // "abc". Compare right->str.len too.
      return string_equal (
          (struct string){left->str.len, (char *)left->str.data},
          (struct string){left->str.len, (char *)right->str.data}
      );
    }

      // Tokens that start with a number or +/-
    case TT_INTEGER: return left->integer == right->integer;
    case TT_FLOAT: return left->floating == right->floating;

    default: {
      return true;
    }
  }
}

const char *
tt_tostr (enum token_t t)
{
  switch (t) {
    TT_FOREACH (case_ENUM_RETURN_STRING)
  }

  UNREACHABLE (); // LCOV_EXCL_LINE
  return NULL;
}

#ifndef NDEBUG
TEST (tt_tostr)
{
#  define TC_TTTOSTR(x)                 \
    const char *x##_str = tt_tostr (x); \
    (void)x##_str;                      \
    i_log_info ("%s\n", x##_str);
  TT_FOREACH (TC_TTTOSTR);
}

TEST (token_equal)
{
  TEST_CASE ("different types are never equal")
  {
    struct token left  = tt_integer (1);
    struct token right = tt_float (1.0F);
    test_fail_if (token_equal (&left, &right));
  }

  TEST_CASE ("identifiers compare by text")
  {
    struct token left  = tt_ident ("abc", 3);
    struct token same  = tt_ident ("abc", 3);
    struct token other = tt_ident ("abd", 3);
    test_assert (token_equal (&left, &same));
    test_fail_if (token_equal (&left, &other));
  }

  TEST_CASE ("numbers compare by value")
  {
    struct token one   = tt_integer (1);
    struct token two   = tt_integer (2);
    struct token half  = tt_float (0.5F);
    struct token half2 = tt_float (0.5F);
    test_fail_if (token_equal (&one, &two));
    test_assert (token_equal (&half, &half2));
  }

  TEST_CASE ("other tokens compare by type alone")
  {
    struct token left  = quick_tok (TT_COMMA);
    struct token right = quick_tok (TT_COMMA);
    test_assert (token_equal (&left, &right));
  }
}
#endif
