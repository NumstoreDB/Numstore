#pragma once

#include "numstore/core/arena_alloc.h"
#include "numstore/core/error.h"
#include "numstore/core/stdtypes.h"
#include "numstore/nscore/pager/pager.h"
#include "numstore/nslang/types/variables.h"

#ifdef __cplusplus
extern "C" {
#endif

err_t ns_init_var_hash_map (struct pager *p, error *e);
err_t ns_valid (struct pager *p, error *e);

struct ns_var_get_params
{
  struct pager       *p;
  struct txn         *tx;

  struct string       vname;
  struct arena_alloc *alloc;

  struct variable     dest;
};

// create and get
err_t ns_var_get (struct ns_var_get_params *params, error *e);

struct ns_var_get_or_create_params
{
  struct pager       *p;
  struct txn         *tx;

  struct string       vname;
  struct type        *type;
  struct arena_alloc *alloc;

  struct variable     dest;
};

err_t ns_var_get_or_create (struct ns_var_get_or_create_params *params, error *e);
spgno ns_var_create (
    struct pager *p,
    struct txn   *tx,
    struct string vname,
    struct type  *type,
    error        *e
);

// Delete
err_t ns_var_delete (struct pager *p, struct txn *tx, struct string vname, error *e);

// Visit
typedef err_t (*var_consumer) (struct variable *v, void *ctx, error *e);
err_t ns_visit_variables (struct pager *p, var_consumer var, void *ctx, error *e);

// Update
err_t ns_var_update_by_var_root (
    struct pager *p,
    struct txn   *tx,
    pgno          root,
    pgno          newpg,
    b_size        nbytes,
    error        *e
);

// Variable pages

err_t ns_variable_valid (struct pager *p, pgno var_root, error *e);

struct ns_read_var_page_params
{
  struct pager        *p;
  struct txn          *tx;

  // The loaded root PG_VAR_PAGE. It may be released to walk the
  // overflow chain, but on SUCCESS it is re-acquired, so it points
  // at the same page in the same mode (S / X) going out as coming in.
  page_h              *vp;

  // Where the variable name and type are allocated when
  // save_vname / save_type is set. Must be non-NULL if either
  // is true; ignored if both are false.
  struct arena_alloc  *alloc;

  // Output. rpt_root, nbytes and var_root are ALWAYS written.
  // vname / dtype are written only if matches is true and the
  // corresponding save_* flag is set.
  struct variable     *dest;

  // Optional. If check is non-NULL, the variable name is compared
  // against it. If it differs, matches is set to false and the
  // function returns early (nothing past the name is read or saved).
  // Otherwise (equal, or check == NULL) matches is set to true and
  // the function continues, saving vname / dtype per the flags below.
  bool                 matches;
  const struct string *check;

  // Which things to save onto [alloc]
  bool                 save_vname;
  bool                 save_type;
};

err_t ns_read_var_page (struct ns_read_var_page_params *params, error *e);

struct ns_write_var_page_params
{
  struct pager          *p;
  struct txn            *tx;
  page_h                *vp;  // The currently loaded variable page
  const struct variable *var; // The variable to write
};

err_t ns_write_var_page (struct ns_write_var_page_params *params, error *e);

enum ns_find_var_page_mode
{
  FP_CREATE,
  FP_FIND,
};

struct ns_find_var_page_params
{
  struct pager              *p;
  struct txn                *tx;
  struct arena_alloc        *alloc;

  struct string              vname;
  struct variable           *dvar;

  enum ns_find_var_page_mode mode;

  // You don't need to set these
  p_size                     hpos;
  page_h                    *prev;
  page_h                    *cur;
};

err_t ns_find_var_page (struct ns_find_var_page_params *pms, error *e);

#ifdef __cplusplus
}
#endif
