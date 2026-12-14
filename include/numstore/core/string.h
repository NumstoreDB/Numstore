/**
 * @file
 * @brief Functions and data structures on bytes or strings
 */

#pragma once

#include "numstore/core/error.h"
#include "numstore/core/os/malloc.h"
#include "numstore/core/stdtypes.h"

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************
 * SECTION: String
 * ----------------------------------------------------------------------------
 * @brief A sized constant string
 *
 * Avoids the heavy usage of c - strings
 ******************************************************************************/

struct string
{
  uint32_t    len;
  const char *data;
};

DEFINE_DBG_ASSERT (struct string, string, s, {
  ASSERT (s);
  ASSERT (s->data);
  ASSERT (s->len > 0);
})

DEFINE_DBG_ASSERT (struct string, cstring, s, {
  DBG_ASSERT (string, s);
  ASSERT (s->data[s->len] == 0);
})

struct string strfcstr (const char *cstr);
u64 line_length (const char *buf, u64 max);
int strings_all_unique (const struct string *strs, u32 count);
bool string_equal (struct string s1, struct string s2);
const struct string *strings_are_disjoint (
    const struct string *left,
    u32                  llen,
    const struct string *right,
    u32                  rlen
);
bool string_contains (struct string superset, struct string subset);
bool string_less_string (struct string left, struct string right);
bool string_greater_string (struct string left, struct string right);
bool string_less_equal_string (struct string left, struct string right);
bool string_greater_equal_string (struct string left, struct string right);
err_t string_copy (struct string *dest, struct string src, struct i_mem mem, error *e);
#define strfmt(str) (str)->len, (str)->data

#ifdef __cplusplus
}
#endif
