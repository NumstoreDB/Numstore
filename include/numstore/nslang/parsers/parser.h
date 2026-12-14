#pragma once

#include "numstore/core/arena_alloc.h"
#include "numstore/core/csx_assert.h" // DEFINE_DBG_ASSERT
#include "numstore/core/platform.h"   // HEADER_FUNC
#include "numstore/core/stdtypes.h"   // u32 ...etc
#include "numstore/nslang/tokens.h"
#include "numstore/nslang/types/query.h"
#include "numstore/nslang/types/subtype.h"
#include "numstore/nslang/types/type_ref.h"

#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************
 * SECTION: Parser
 * ----------------------------------------------------------------------------
 * @brief A parser utility
 *
 * No actual type is parsed, this tool just advances tokens and
 * offers useful utilities for parsing
 ******************************************************************************/

struct parser
{
  struct token   *src;
  u32             src_len;
  u32             pos;
  struct builder *b;
};

DEFINE_DBG_ASSERT (struct parser, parser, p, {
  ASSERT (p->src);
  ASSERT (p->src_len > 0);
  ASSERT (p->pos <= p->src_len);
})

HEADER_FUNC struct parser
parser_init (struct token *src, struct builder *b, u32 src_len)
{
  struct parser ret = {
      .src     = src,
      .src_len = src_len,
      .pos     = 0,
      .b       = b,
  };

  DBG_ASSERT (parser, &ret);

  return ret;
}

HEADER_FUNC u32
parser_remain (struct parser *p)
{
  DBG_ASSERT (parser, p);
  return p->src_len - p->pos;
}

HEADER_FUNC struct token *
parser_peek (struct parser *p)
{
  DBG_ASSERT (parser, p);
  ASSERT (p->pos < p->src_len);

  return (p->pos < p->src_len) ? &p->src[p->pos] : NULL;
}

HEADER_FUNC struct token *
parser_peek_n (struct parser *p, u32 n)
{
  DBG_ASSERT (parser, p);
  ASSERT (p->pos + n < p->src_len);

  u32 target_pos = p->pos + n;
  return (target_pos < p->src_len) ? &p->src[target_pos] : NULL;
}

HEADER_FUNC bool
parser_match (struct parser *p, enum token_t type)
{
  DBG_ASSERT (parser, p);

  struct token *tok = parser_peek (p);

  return tok->type == type;
}

HEADER_FUNC struct token *
parser_advance (struct parser *p)
{
  DBG_ASSERT (parser, p);

  struct token *tok = &p->src[p->pos];
  p->pos++;

  return tok;
}

HEADER_FUNC bool
parser_maybe_parse_integer (struct parser *p, i32 *dest)
{
  DBG_ASSERT (parser, p);

  struct token *tok1 = parser_peek (p);
  if (tok1->type == TT_INTEGER) {
    *dest = parser_advance (p)->integer;
    return true;
  }
  if ((tok1->type == TT_MINUS) && (p->pos + 1 < p->src_len)) {
    struct token *tok2 = parser_peek_n (p, 1);
    if (tok2->type == TT_INTEGER) {
      parser_advance (p);
      *dest = -parser_advance (p)->integer;
      return true;
    }
  }

  return false;
}

// Expect a specific token type, consume it, and advance
HEADER_FUNC err_t
parser_expect (struct parser *p, enum token_t type, error *e)
{
  DBG_ASSERT (parser, p);

  struct token *tok = parser_peek (p);

  if (tok->type != type) {
    return error_causef (
        e,
        ERR_SYNTAX,
        "Expected token type %s at position %" PRIu32 ", got %s",
        tt_tostr (type),
        p->pos,
        tt_tostr (tok->type)
    );
  }

  p->pos++;
  return SUCCESS;
}

HEADER_FUNC bool
parser_at_end (struct parser *p)
{
  DBG_ASSERT (parser, p);
  return p->pos == p->src_len;
}

HEADER_FUNC err_t
parser_check_end (struct parser *p, error *e)
{
  DBG_ASSERT (parser, p);

  if (!parser_at_end (p)) {
    return error_causef (
        e,
        ERR_SYNTAX,
        "Unexpected tokens after "
        "expression at position %" PRIu32,
        p->pos
    );
  }

  return SUCCESS;
}

// Parsers

err_t parse_multi_user_stride (struct parser *parser, struct multi_user_stride *dest, error *e);
err_t parse_query (struct parser *parser, struct query *dest, error *e);
err_t parse_type (struct parser *p, struct type *dest, error *e);
err_t parse_subtype (struct parser *p, struct subtype *dest, error *e);
err_t parse_type_ref (struct parser *p, struct type_ref *dest, error *e);
err_t parse_user_stride (struct parser *parser, struct user_stride *dest, error *e);

#ifdef __cplusplus
}
#endif
