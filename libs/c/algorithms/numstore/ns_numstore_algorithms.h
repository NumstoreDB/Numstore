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

/**
 * @file
 * @brief Internals of numstore user exposed type
 */

#ifndef NS_NUMSTORE_ALGORITHMS_H
#define NS_NUMSTORE_ALGORITHMS_H

#include "ns_error.h"
#include "pager/ns_pager.h"
#include "types/ns_variables.h"

#ifdef __cplusplus
extern "C" {
#endif

err_t numstore_init_pager (struct pager *p, error *e);

sb_size numstore_insert_from_name (
    struct pager       *p,
    struct txn         *tx,
    struct string       vname,  // Name of the variable
    sb_size             ofst,   // Offset (in elements)
    b_size              len,    // Length of the data
    struct arena_alloc *valloc, // Where to allocate the variable
    struct variable    *var,    // If not null - save the variable
    struct stream      *src,    // Input stream
    error              *e
);

// Insert into a variable based on already knowing the variable
// Removes a variable lookup operation
sb_size numstore_insert (
    struct pager    *p,
    struct txn      *tx,
    struct variable *var,
    sb_size          ofst,
    b_size           len,
    struct stream   *src,
    error           *e
);

////// Read
sb_size numstore_read (
    struct pager      *p,
    struct txn        *tx,
    struct variable   *var,
    struct user_stride ustr,
    struct stream     *dest,
    error             *e
);

////// Read malloc

err_t numstore_read_malloc_from_name (
    struct pager       *p,
    struct txn         *tx,
    struct string       name,   // Name of the variable
    struct user_stride  ustr,   // Stride to read
    struct arena_alloc *valloc, // Allocator for variable in get
    struct variable    *var,    // If not null - save the variable
    void              **dest,   // Dest buffer
    b_size             *dlen,   // If not null - save output len
    struct i_mem        mem,    // Where to allocate on
    error              *e
);

err_t numstore_read_malloc (
    struct pager      *p,
    struct txn        *tx,
    struct variable   *var,
    struct user_stride ustr,
    void             **dest,
    b_size            *dlen,
    struct i_mem       mem,
    error             *e
);

////// Write

sb_size numstore_write (
    struct pager      *p,
    struct txn        *tx,
    struct variable   *var,
    struct user_stride ustr,
    struct stream     *src,
    error             *e
);

////// Remove

sb_size numstore_remove_from_name (
    struct pager       *p,
    struct txn         *tx,
    struct string       name,  // Name of the variable
    struct user_stride  ustr,  // Stride to remove
    struct arena_alloc *alloc, // Allocator for variable in get
    struct variable    *var,   // If not null - save the variable
    struct stream      *dest,  // Output stream (can be null)
    error              *e
);

sb_size numstore_remove (
    struct pager      *p,
    struct txn        *tx,
    struct variable   *var,
    struct user_stride ustr,
    struct stream     *dest,
    error             *e
);

////// Remove Malloc

err_t numstore_remove_malloc (
    struct pager      *p,
    struct txn        *tx,
    struct variable   *var,
    struct user_stride ustr,
    void             **dest,
    b_size            *dlen,
    struct i_mem       mem,
    error             *e
);

////// Get

err_t numstore_get (
    struct pager       *p,
    struct txn         *tx,
    bool                if_exists,
    struct string       name,  // Name of the variable
    struct arena_alloc *alloc, // Allocator for variable in get
    struct variable    *var,   // If not null - save the variable
    error              *e
);

////// Delete

err_t numstore_delete (
    struct pager *p,
    struct txn   *tx,
    struct string name, // Name of the variable
    bool          if_exists,
    error        *e
);

////// Create

err_t numstore_create (
    struct pager       *p,
    struct txn         *tx,
    struct string       name,   // Name of new variable
    struct type         type,   // Type for new variable
    struct arena_alloc *valloc, // Allocator for variable
    struct variable    *var,    // If not null - save the variable
    error              *e
);

#ifdef __cplusplus
}
#endif

#endif
