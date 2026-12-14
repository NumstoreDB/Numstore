#pragma once

#include "numstore/core/arena_alloc.h"
#include "numstore/core/error.h" // error
#include "numstore/core/string.h"
#include "numstore/nslang/types/type_accessor.h"

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

struct arena_alloc;
struct type;

/******************************************************************************
 * SECTION: Sub Type
 * ----------------------------------------------------------------------------
 * @brief A sub type accesses sub elements of a type
 ******************************************************************************/

struct subtype
{
  struct string        vname;
  struct type_accessor ta;
};

struct subtype subtype_create (struct string vname, struct type_accessor ta);
bool subtype_equal (const struct subtype *left, const struct subtype *right);
struct type *subtype_get_type (
    struct type          *stype,
    struct type_accessor *ta,
    struct arena_alloc   *alloc,
    error                *e
);

#ifdef __cplusplus
}
#endif
