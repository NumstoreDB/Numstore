#pragma once

#include "numstore/core/csx_assert.h"
#include "numstore/core/error.h"
#include "numstore/core/stdtypes.h"
#include "numstore/core/string.h"
#include "numstore/nslang/types/types.h"

#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define DEFAULT_VARIABLE    "."
#define MAX_VARIABLE_LENGTH 4096

struct variable
{
  struct string vname;
  struct type  *dtype;
  pgno          var_root;
  pgno          rpt_root;
  b_size        nbytes;
};

DEFINE_DBG_ASSERT (struct variable, variable, v, {
  ASSERT (v);
  ASSERT (v->vname.data != NULL);
  ASSERT (v->vname.len > 0);
  t_size tsize = type_byte_size (v->dtype);
  ASSERT (v->nbytes % tsize == 0);
});

err_t i_print_variable (struct variable *v, error *e);

err_t var_copy (struct variable *dest, struct variable *src, struct arena_alloc *alloc, error *e);

// If name is NULL - returns default variable name
struct string vname_or_default (const char *name);
bool variable_equal (const struct variable *left, const struct variable *right);
err_t validate_vname (struct string vname, error *e);
err_t rand_varname_same_hash (
    struct string      *name1,
    struct string      *name2,
    struct arena_alloc *alloc,
    error              *e
);
err_t rand_varname_different_hash (
    struct string      *name1,
    struct string      *name2,
    struct arena_alloc *alloc,
    error              *e
);
err_t variable_copy (
    struct variable       *dest,
    const struct variable *src,
    struct arena_alloc    *alloc,
    error                 *e
);
b_size var_resolve_index (struct variable *v, sb_size bofst);
err_t var_resolve_index_ofst_size (
    struct variable *v,
    b_size          *dest,
    sb_size          sofst,
    t_size           tsize,
    error           *e
);
// How many of [nelem] elements of [size] bytes, [stride] elements apart and
// starting at [bofst], fit in the variable as whole elements
b_size var_resolve_nelem (
    struct variable *v,
    b_size           bofst,
    b_size           nelem,
    t_size           size,
    sb_size          stride
);

#ifdef __cplusplus
}
#endif
