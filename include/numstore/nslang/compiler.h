#pragma once

#include "numstore/core/arena_alloc.h"
#include "numstore/core/platform.h"
#include "numstore/core/stride.h"
#include "numstore/nslang/types/query.h"
#include "numstore/nslang/types/subtype.h"
#include "numstore/nslang/types/type_ref.h"
#include "numstore/nslang/types/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************
 * SECTION: Compiler
 * ----------------------------------------------------------------------------
 * @brief Compiler of various objects from strings
 *
 * Allocates types on the provided dalloc if provided
 ******************************************************************************/

err_t compile_type (struct type *dest, const char *text, struct arena_alloc *dalloc, error *e);

HEADER_FUNC struct type *
compile_type_alloc (const char *text, struct arena_alloc *dalloc, error *e)
{
  struct type *ret = (struct type *)arena_malloc (dalloc, 1, sizeof *ret, e);
  if (ret != NULL) {
    // TODO: return NULL when compile_type fails. Only tests call this, and
    // they read the failure from [e], so the half-built type comes back.
    (void)compile_type (ret, text, dalloc, e);
  }
  return ret;
}

err_t compile_subtype (
    struct subtype     *dest,
    const char         *text,
    struct arena_alloc *dalloc,
    error              *e
);

err_t compile_multi_user_stride (
    struct multi_user_stride *dest,
    const char               *text,
    struct arena_alloc       *dalloc,
    error                    *e
);

err_t compile_user_stride (struct user_stride *dest, const char *text, error *e);

err_t compile_type_ref (
    struct type_ref    *dest,
    const char         *text,
    struct arena_alloc *dalloc,
    error              *e
);

err_t compile_query (struct query *dest, const char *text, struct arena_alloc *dalloc, error *e);

// Checks what the grammar can't - e.g. a create type that's too wide
err_t validate_query (const struct query *q, error *e);

HEADER_FUNC err_t
compile_and_validate_query (
    struct query       *dest,
    const char         *text,
    struct arena_alloc *dalloc,
    error              *e
)
{
  WRAP (compile_query (dest, text, dalloc, e));
  return validate_query (dest, e);
}

#ifdef __cplusplus
}
#endif
