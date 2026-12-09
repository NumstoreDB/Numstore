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

#ifndef NS_STRUCT_T_H
#define NS_STRUCT_T_H

#include "ns_arena_alloc.h"
#include "ns_error.h"    // error
#include "ns_stdtypes.h" // u32 ...etc
#include "types/ns_kvt.h"
#include "types/ns_types.h"

#ifdef __cplusplus
extern "C" {
#endif
// pgno ...etc

err_t struct_t_create (
    struct struct_t    *dest,
    struct kvt_list     list,
    struct arena_alloc *dalloc,
    error              *e
);
bool struct_t_equal (const struct struct_t *left, const struct struct_t *right);
struct type *struct_t_resolve_key (t_size *offset, struct struct_t *t, struct string key);

err_t struct_t_get_serial_size (u16 *dest, const struct struct_t *t, error *e);
void struct_t_serialize (struct serializer *dest, const struct struct_t *src);
err_t struct_t_deserialize (
    struct struct_t     *dest,
    struct deserializer *src,
    struct arena_alloc  *a,
    error               *e
);
err_t struct_t_validate (const struct struct_t *s, error *e);
i32 struct_t_snprintf (char *str, u32 size, const struct struct_t *st);
u32 struct_t_byte_size (const struct struct_t *t);
err_t struct_t_random (
    struct struct_t    *st,
    struct arena_alloc *alloc,
    u32                 depth,
    t_size              max_tsize,
    error              *e
);

#ifdef __cplusplus
}
#endif

#endif
