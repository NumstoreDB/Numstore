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

#ifndef NS_PARSER_H
#define NS_PARSER_H

#include "ns_arena_alloc.h"
#include "ns_csx_assert.h" // DEFINE_DBG_ASSERT
#include "ns_platform.h"   // HEADER_FUNC
#include "ns_stdtypes.h"   // u32 ...etc
#include "ns_tokens.h"
#include "types/ns_query.h"
#include "types/ns_subtype.h"
#include "types/ns_type_ref.h"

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

#endif
