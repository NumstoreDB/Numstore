#pragma once

#include "numstore/core/arena_alloc.h"
#include "numstore/core/dbl_buffer.h"
#include "numstore/core/error.h"
#include "numstore/core/stdtypes.h" // u32 ...etc
#include "numstore/core/string.h"

#ifdef __cplusplus
extern "C" {
#endif

struct arena_alloc;

/// The longest source text lex_tokens accepts. Its length is a u32, so
/// callers measure text with strnlen bounded by this.
#define MAX_COMPILE_TEXT_LEN UINT32_MAX

struct lexer
{
  const char         *src;
  u32                 src_len;
  u32                 start;
  u32                 current;

  struct token       *tokens;

  u32                 ntokens;
  struct dbl_buffer   _tokens;
  struct arena_alloc *alloc;
};

err_t lex_tokens (
    const char         *src,
    struct arena_alloc *alloc,
    u32                 src_len,
    struct lexer       *lex,
    error              *e
);

/// True if [text, text + len) lexes as a primitive type or a keyword rather
/// than an identifier, so it cannot be used as a variable name.
bool lex_is_keyword (const char *text, u32 len);

/// Fills [buffer] with a random identifier of [length] bytes, the last one
/// the null terminator. It is never a keyword or a primitive type name.
void var_random_name (char *buffer, u32 length);

/// A random identifier of minlen to maxlen bytes, allocated from [alloc]
err_t rand_varname (
    struct string      *dest,
    struct arena_alloc *alloc,
    u32                 minlen,
    u32                 maxlen,
    error              *e
);

#ifdef __cplusplus
}
#endif
