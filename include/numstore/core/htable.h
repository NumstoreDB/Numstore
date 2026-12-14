#pragma once

#include "numstore/core/error.h" // error
#include "numstore/core/latch.h" // latch
#include "numstore/core/os/malloc.h"
#include "numstore/core/platform.h" // HEADER_FUNC
#include "numstore/core/stdtypes.h" // u32 ...etc
#include "numstore/core/string.h"

#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

struct string;

typedef enum
{
  HTIR_SUCCESS,
  HTIR_EXISTS,
  HTIR_FULL,
} hti_res;

typedef enum
{
  HTAR_SUCCESS,
  HTAR_DOESNT_EXIST,
} hta_res;

u32 fnv1a_hash (struct string s);

struct hnode
{
  struct hnode *next;
  u32           hcode;
};

HEADER_FUNC void
hnode_init (struct hnode *dest, const u32 hcode)
{
  dest->hcode = hcode;
  dest->next  = NULL;
}

struct htable
{
  struct i_mem  mem;
  u32           cap;
  u32           size;
  latch         latch;
  struct hnode *table[];
};

struct htable *htable_create (u32 n, struct i_mem mem, error *e);
void htable_free (struct htable *t);

typedef bool (*hnode_eq) (const struct hnode *, const struct hnode *);
typedef void (*hnode_update) (struct hnode *, void *ctx);
typedef struct hnode *(*hnode_new) (void *ctx, error *e);

void htable_insert (struct htable *t, struct hnode *node);
err_t htable_upsert (
    struct htable *t,
    struct hnode  *key,
    void          *ctx,
    hnode_eq       eq,
    hnode_update   update,
    hnode_new      newnode,
    error         *e
);

struct hnode **htable_lookup (struct htable *t, const struct hnode *key, hnode_eq eq);
struct hnode *htable_delete (struct htable *t, struct hnode **from);
struct hnode **htable_random (struct htable *t);

HEADER_FUNC u32
htable_size (const struct htable *t)
{
  ASSERT (t);
  return t->size;
}

void htable_foreach (
    const struct htable *t,
    void (*action) (struct hnode *v, void *ctx),
    void *ctx
);

#ifdef __cplusplus
}
#endif
