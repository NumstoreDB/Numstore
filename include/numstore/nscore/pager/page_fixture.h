#pragma once

#include "numstore/core/arena_alloc.h"
#include "numstore/core/error.h"
#include "numstore/core/os/malloc.h"
#include "numstore/core/os/os.h"
#include "numstore/core/stdtypes.h"
#include "numstore/nscore/pager/pager.h"
#include "numstore/page/page.h"
#include "numstore/page/page_data_list.h"
#include "numstore/page/page_h.h"
#include "numstore/page/page_inner_node.h"

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * TODO - split these into seperate modules - keep this just page fixture
 */

struct pgr_fixture
{
  struct pager      *p;
  struct arena_alloc alloc;
  struct txn         tx;
  struct i_mem       mem;
  struct i_os        os;
};

// Lifecycle
err_t pgr_fixture_create (struct pgr_fixture *dest, error *e);
err_t pgr_fixture_teardown (struct pgr_fixture *f, error *e);
err_t pgr_fixture_create_with (
    struct pgr_fixture *dest,
    struct i_os         os,
    struct i_mem        mem,
    error              *e
);
err_t pgr_fixture_teardown_with (struct pgr_fixture *f, error *e);

// Utilities
spgno pgr_fixture_new_page (struct pgr_fixture *f, error *e);
spgno pgr_fixture_new_page_txn (struct pgr_fixture *f, error *e);
pgno pgr_fixture_new_page_txn_evict (struct pgr_fixture *f, error *e);
err_t pgr_load_page (struct pgr_fixture *f, pgno pg, error *e);
err_t pgr_fixture_fill_buffer_pool (struct pgr_fixture *f, u32 npages, error *e);

/******************************************************************************
 * SECTION: Tree fixture 2
 * ----------------------------------------------------------------------------
 * @brief easier to use than page tree builder
 ******************************************************************************/

struct tree_descr
{
  u8                *data;
  u32                dlen;
  struct tree_descr *next;
  u32                nlen;
};

spgno build_tree_from_descr (struct pager *p, struct txn *tx, struct tree_descr descr, error *e);

/******************************************************************************
 * SECTION: Fake Database Building
 * ----------------------------------------------------------------------------
 * @brief Building fake page layouts to test with
 ******************************************************************************/

struct in_page_builder
{
  struct pager  *pager;
  struct txn    *txn;

  // NULL = no linking, else link to this page
  page_h        *prev;
  page_h        *next;

  struct in_data children;

  u32            dclen; // desired len of [children] (fills the rest with random)
};

struct dl_page_builder
{
  struct pager  *pager;
  struct txn    *txn;

  // NULL = no linking, else link to this page
  page_h        *prev;
  page_h        *next;

  struct dl_data data; // NULL = all random, else use these first

  u32            dclen; // desired len of [children] (fills the rest with random)
};

err_t build_fake_inner_node (page_h *dest, struct in_page_builder b, error *e);
err_t build_fake_data_list (page_h *dest, struct dl_page_builder b, error *e);

// Declarative api for building page trees

struct page_desc
{
  enum page_type type; // INNER_NODE | DATA_LIST
  page_h         out;  // output page
  b_size         size; // For DATA_LIST, the size

  union {
    // Children inner nodes
    struct
    {
      struct page_desc *children; // List of child pages
      u32               clen;     // length of [children]
      u32               dclen;    //
    } inner;

    // Children data list
    struct dl_data data_list;
  };
};

struct page_tree_builder
{
  struct pager    *pager;
  struct page_desc root;
  struct txn      *txn;
};

err_t build_page_tree (struct page_tree_builder *builder, error *e);

#ifdef __cplusplus
}
#endif
