#pragma once

#include "numstore/core/arena_alloc.h"
#include "numstore/core/error.h"
#include "numstore/core/linked_list.h"
#include "numstore/core/stdtypes.h"
#include "numstore/nslang/types/types.h"

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

struct arena_alloc;
struct builder;
struct deserializer;
struct sarray_t;
struct serializer;
struct type;

/******************************************************************************
 * SECTION: SArray Builder
 * ----------------------------------------------------------------------------
 * @brief A builder for a strict array
 ******************************************************************************/

struct dim_llnode
{
  u32           dim;
  struct llnode link;
};

struct sarray_builder
{
  struct llnode  *head;
  struct type    *type;
  struct builder *b;
};

struct sarray_builder sab_create (struct builder *b);
err_t sab_accept_dim (struct sarray_builder *eb, i32 dim, error *e);
err_t sab_accept_type (struct sarray_builder *eb, struct type *t, error *e);
err_t sab_build (struct sarray_t *persistent, struct sarray_builder *eb, error *e);

err_t sarray_t_get_serial_size (u16 *dest, const struct sarray_t *t, error *e);
err_t sarray_t_deserialize (
    struct sarray_t     *persistent,
    struct deserializer *src,
    struct arena_alloc  *a,
    error               *e
);

void sarray_t_serialize (struct serializer *persistent, const struct sarray_t *src);

err_t sarray_t_validate (const struct sarray_t *t, error *e);
i32 sarray_t_snprintf (char *str, u32 size, const struct sarray_t *p);
u32 sarray_t_byte_size (const struct sarray_t *t);
err_t sarray_t_random (
    struct sarray_t    *sa,
    struct arena_alloc *temp,
    u32                 depth,
    t_size              max_tsize,
    error              *e
);
bool sarray_t_equal (const struct sarray_t *left, const struct sarray_t *right);

#ifdef __cplusplus
}
#endif
