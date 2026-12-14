#include "numstore/nslang/types/subtype.h"

#include "numstore/core/arena_alloc.h"
#include "numstore/core/error.h"
#include "numstore/core/string.h"
#include "numstore/core/testing.h"
#include "numstore/nslang/compiler.h"
#include "numstore/nslang/types/type_accessor.h"

#include <stdbool.h>

/******************************************************************************
 * SECTION: Sub Type
 ******************************************************************************/

struct subtype
subtype_create (struct string vname, struct type_accessor ta)
{
  return (struct subtype){
      .vname = vname,
      .ta    = ta,
  };
}

bool
subtype_equal (const struct subtype *left, const struct subtype *right)
{
  return (string_equal (left->vname, right->vname) && type_accessor_equal (left->ta, right->ta))
         != 0;
}

#ifndef NDEBUG
TEST (subtype_equal)
{
#  define STE_TC(left, right, expected)                           \
    TEST_CASE ("%s == %s == %d", left, right, expected)           \
    {                                                             \
      struct subtype leftst;                                      \
      struct subtype rightst;                                     \
                                                                  \
      compile_subtype (&leftst, left, &ctx->alloc, &ctx->e);      \
      compile_subtype (&rightst, right, &ctx->alloc, &ctx->e);    \
                                                                  \
      if (expected) {                                             \
        test_assert (subtype_equal (&leftst, &rightst));          \
      } else {                                                    \
        test_assert (subtype_equal (&leftst, &rightst) == false); \
      }                                                           \
    }

  STE_TC ("foo.bar", "foo.bar", true);
  STE_TC ("foo.bar[0]", "foo.bar[0]", true);
  STE_TC ("foo.bar[1]", "foo.bar[0]", false);
  STE_TC ("foo.bar[0][1]", "foo.bar[0]", false);
  STE_TC ("foo[0][1]", "foo.bar[0]", false);
  STE_TC ("biz.bar[0]", "foo.bar[0]", false);

  arena_alloc_free_all (&ctx->alloc);
}
#endif
