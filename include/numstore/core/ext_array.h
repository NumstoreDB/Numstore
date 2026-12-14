#pragma once

#include "numstore/core/data_writer.h"
#include "numstore/core/error.h"
#include "numstore/core/stdtypes.h"
#include "numstore/core/stride.h"

#ifdef __cplusplus
extern "C" {
#endif

struct data_writer;
struct stride;

/******************************************************************************
 * SECTION: Extending array
 * ----------------------------------------------------------------------------
 * @brief A [data_writer] that doubles in length when it reaches a limit
 ******************************************************************************/

struct ext_array
{
  struct i_mem mem;
  u8          *data;
  u32          len;
  u32          cap;
};

struct ext_array ext_array_create (struct i_mem mem);
void ext_array_free (struct ext_array *r);
err_t ext_array_clone (struct ext_array *dest, struct ext_array *r, error *e);
i64 ext_array_insert (struct ext_array *r, u32 ofst, const void *src, u32 slen, error *e);
u64 ext_array_read (const struct ext_array *r, struct stride str, u32 size, void *dest);
u64 ext_array_write (const struct ext_array *r, struct stride str, u32 size, const void *src);
u64 ext_array_remove (struct ext_array *r, struct stride str, u32 size, void *dest);
u64 ext_array_get_len (const struct ext_array *r);
void ext_array_data_writer (struct data_writer *dest, struct ext_array *arr);

#ifdef __cplusplus
}
#endif
