/**
 * @file
 * @brief Mem variable hash map
 *
 * An in memory variable hash map - used mostly for testing
 * replicating get delete insert semantics in memory
 */

#pragma once

#include "numstore/core/error.h"
#include "numstore/core/ext_array.h"
#include "numstore/core/htable.h"
#include "numstore/core/slab_alloc.h"
#include "numstore/nslang/types/variables.h"

#ifdef __cplusplus
extern "C" {
#endif

struct mem_vhmap
{
  struct i_mem      mem;
  struct htable    *vhasht; // Hash table of variables
  struct slab_alloc alloc;  // Allocator for variable frames
};

struct var_with_data
{
  struct variable  var;
  struct ext_array data;
};

// Lifecycle
struct mem_vhmap *mem_vhmap_create (struct i_mem mem, error *e);
void mem_vhmap_free (struct mem_vhmap *db);
struct mem_vhmap *mem_vhmap_clone (struct i_mem mem, const struct mem_vhmap *src, error *e);

// Create Get Remove
struct var_with_data *mem_vhmap_add (struct mem_vhmap *db, struct variable *var, error *e);
struct var_with_data *mem_vhmap_get (struct mem_vhmap *db, struct string name);
void mem_vhmap_remove (struct mem_vhmap *db, struct string name);

// Utilities
struct var_with_data *mem_vhmap_random (struct mem_vhmap *db);

#ifdef __cplusplus
}
#endif
