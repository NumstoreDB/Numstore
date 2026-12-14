#pragma once

#include "numstore/core/arena_alloc.h"
#include "numstore/core/error.h"
#include "numstore/core/linked_list.h"
#include "numstore/core/stdtypes.h"
#include "numstore/core/string.h"

#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************
 * SECTION: Key Value Type List
 * ----------------------------------------------------------------------------
 * @brief A list of string key type value
 ******************************************************************************/

struct kvt_list
{
  u16            len;
  struct string *keys;
  struct type  **types;
};

struct kv_llnode
{
  struct string key;
  struct type  *value;
  struct llnode link;
};

struct kvt_list_builder
{
  struct llnode  *head;
  u16             klen;
  u16             tlen;
  struct builder *b;
};

struct kvt_list_builder kvlb_create (struct builder *b);
err_t kvlb_accept_key (struct kvt_list_builder *ub, struct string key, error *e);
err_t kvlb_accept_type (struct kvt_list_builder *ub, struct type *t, error *e);
err_t kvlb_build (struct kvt_list *dest, struct kvt_list_builder *ub, error *e);

#ifdef __cplusplus
}
#endif
