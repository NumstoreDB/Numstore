#pragma once

#include "numstore/core/arena_alloc.h" // arena_alloc
#include "numstore/core/error.h"       // err_t
#include "numstore/core/latch.h"       // latch
#include "numstore/core/stdtypes.h"    // u32 ...etc

#ifdef __cplusplus
extern "C" {
#endif

struct arena_alloc;

struct dbl_buffer
{
  latch               latch;
  void               *data;
  u32                 size;
  u32                 nelem_cap;
  u32                 nelem;
  struct arena_alloc *alloc;
};

err_t dblb_create (
    struct dbl_buffer  *dest,
    struct arena_alloc *alloc,
    u32                 size,
    u32                 initial_cap,
    error              *e
);
err_t dblb_append (struct dbl_buffer *d, const void *data, u32 nelem, error *e);
err_t dblb_ensure_space (struct dbl_buffer *d, u32 nelem, error *e);
void *dblb_append_alloc (struct dbl_buffer *d, u32 nelem, error *e);
void dblb_reset (struct dbl_buffer *d);

#ifdef __cplusplus
}
#endif
