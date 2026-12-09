/// Copyright 2026 Theo Lincke
///
/// Licensed under the Apache License, Version 2.0 (the "License");
/// you may not use this file except in compliance with the License.
/// You may obtain a copy of the License at
///
///     http://www.apache.org/licenses/LICENSE-2.0
///
/// Unless required by applicable law or agreed to in writing, software
/// distributed under the License is distributed on an "AS IS" BASIS,
/// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
/// See the License for the specific language governing permissions and
/// limitations under the License.

#ifndef NS_UNION_T_H
#define NS_UNION_T_H

#include "ns_arena_alloc.h"
#include "ns_error.h"    // error
#include "ns_stdtypes.h" // u32 ...etc
#include "types/ns_kvt.h"
#include "types/ns_types.h"

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

struct arena_alloc;
struct deserializer;
struct kvt_list;
struct serializer;
struct string;
struct union_t;

struct type *union_t_resolve_key (struct union_t *t, struct string key);

err_t union_t_create (
    struct union_t     *dest,
    struct kvt_list     list,
    struct arena_alloc *dalloc,
    error              *e
);

err_t union_t_get_serial_size (u16 *dest, const struct union_t *t, error *e);
void union_t_serialize (struct serializer *dest, const struct union_t *src);
err_t union_t_deserialize (
    struct union_t      *dest,
    struct deserializer *src,
    struct arena_alloc  *a,
    error               *e
);
err_t union_t_validate (const struct union_t *s, error *e);
i32 union_t_snprintf (char *str, u32 size, const struct union_t *st);
u32 union_t_byte_size (const struct union_t *t);
err_t union_t_random (
    struct union_t     *un,
    struct arena_alloc *alloc,
    u32                 depth,
    t_size              max_tsize,
    error              *e
);
bool union_t_equal (const struct union_t *left, const struct union_t *right);

#ifdef __cplusplus
}
#endif

#endif
