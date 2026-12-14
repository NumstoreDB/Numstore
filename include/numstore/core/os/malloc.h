#pragma once

#include "numstore/core/csx_assert.h"
#include "numstore/core/error.h"
#include "numstore/core/stdtypes.h"

#ifdef __cplusplus
extern "C" {
#endif

////////////////////////////
/// Global allocator interface

struct i_mem_vtable
{
  void *(*malloc) (void *self, const u32 nelem, const u32 size, error *e);
  void *(*calloc) (void *self, const u32 nelem, const u32 size, error *e);
  void *(*realloc) (void *self, void *ptr, const u32 nelem, const u32 size, error *e);
  void (*free) (void *self, void *v);
};

struct i_mem
{
  const struct i_mem_vtable *table;
  void                      *self;
};

DEFINE_DBG_ASSERT (struct i_mem, i_mem, m, {
  ASSERT (m);
  ASSERT (m->table);
})

/// The system default allocator - malloc/calloc/realloc/free
struct i_mem default_mem (void);

// Faulty memory
err_t faulty_mem_create (struct i_mem delegate, float fail_percent, struct i_mem *dest, error *e);
void faulty_mem_set_fail (struct i_mem mem, float fail_percent);
void faulty_mem_fail_after (struct i_mem mem, int count);
void faulty_mem_reset (struct i_mem mem);
u32 faulty_num_mallocs (struct i_mem mem);
void faulty_mem_free (struct i_mem mem);

// Free if not null
#define mem_cfree(mem, ptr)                  \
  do {                                       \
    if ((ptr) != NULL) {                     \
      (mem).table->free ((mem).self, (ptr)); \
    }                                        \
  }                                          \
  while (0)

#ifdef __cplusplus
}
#endif
