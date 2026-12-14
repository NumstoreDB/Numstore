#pragma once

#include "numstore/core/error.h"
#include "numstore/core/stdtypes.h"
#include "numstore/core/stride.h"

#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************
 * SECTION: Data Writer
 * ----------------------------------------------------------------------------
 *
 * @brief A polymorphic data writer
 *
 * This is a polymorphic set of functions that encodes
 * insert, read write and remove. Useful in testing numstore
 * array patterns by defining them in memory and comparing
 ******************************************************************************/

typedef i64 (*insert_func) (void *ctx, u32 ofst, const void *src, u32 slen, error *e);
typedef i64 (*read_func) (void *ctx, struct stride str, u32 size, void *dest, error *e);
typedef i64 (*write_func) (void *ctx, struct stride str, u32 size, const void *src, error *e);
typedef i64 (*remove_func) (void *ctx, struct stride str, u32 size, void *dest, error *e);
typedef i64 (*get_len_func) (void *ctx, error *e);

struct data_writer_functions
{
  insert_func  insert;
  read_func    read;
  write_func   write;
  remove_func  remove;
  get_len_func getlen;
};

struct data_writer
{
  struct data_writer_functions functions;
  void                        *ctx;
};

#ifdef __cplusplus
}
#endif
