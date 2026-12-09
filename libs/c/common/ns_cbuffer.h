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

#ifndef NS_CBUFFER_H
#define NS_CBUFFER_H

#include "ns_bytes.h"
#include "ns_csx_assert.h"
#include "ns_error.h"
#include "ns_platform.h"
#include "ns_stdtypes.h"
#include "os/ns_os.h"

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************
 * SECTION: Circular Buffer
 * ----------------------------------------------------------------------------
 *
 * @brief A ring buffer
 *
 *
 * A cbuffer wraps a fixed-size byte array and maintains head/tail pointers
 * to implement a FIFO queue. No heap allocation is performed - the caller
 * owns the backing memory and decides its lifetime.
 *
 * Layout:
 * @code
 * [-------------++++++++++++++++------------]
 * ^tail          ^head
 * @endcode
 *
 * Data occupies [tail, head). When the buffer is full, head == tail and
 * isfull is true.
 *
 * @par Usage:
 * @code
 *
 * u8             mem[64];
 * struct cbuffer b = cbuffer_create_from (mem);
 *
 * cbuffer_write ("abc", 1, 3, &b);
 *
 * char out[3];
 * u32  nread = cbuffer_read (out, 1, 3, &b); // nread == 3, b is empty again
 *
 * @endcode
 ******************************************************************************/

struct cbuffer
{
  u8  *data;
  u32  cap;
  u32  head;
  u32  tail;
  bool isfull;
};

#define cbuffer_create_from(data) cbuffer_create (data, sizeof (data))

struct cbuffer cbuffer_create (void *data, u32 cap);

HEADER_FUNC u32
cbuffer_len (const struct cbuffer *b)
{
  u32 len;
  if (b->isfull) {
    len = b->cap;
  } else if (b->head >= b->tail) {
    len = b->head - b->tail;
  } else {
    len = b->cap - (b->tail - b->head);
  }
  return len;
}

DEFINE_DBG_ASSERT (struct cbuffer, cbuffer, b, {
  ASSERT (b);
  ASSERT (b->cap > 0);
  ASSERT (b->data);
  if (b->isfull) {
    ASSERT (b->tail == b->head);
  }
  ASSERT (cbuffer_len (b) <= b->cap);
})

HEADER_FUNC bool
cbuffer_isempty (const struct cbuffer *b)
{
  DBG_ASSERT (cbuffer, b);
  return (!b->isfull && b->head == b->tail) != 0;
}

HEADER_FUNC u32
cbuffer_slen (const struct cbuffer *b, const u32 size)
{
  DBG_ASSERT (cbuffer, b);
  ASSERT (size > 0);
  const u32 len = cbuffer_len (b);
  ASSERT (len % size == 0);
  return len / size;
}

HEADER_FUNC u32
cbuffer_avail (const struct cbuffer *b)
{
  DBG_ASSERT (cbuffer, b);
  const u32 len = cbuffer_len (b);
  ASSERT (b->cap >= len);
  return b->cap - len;
}

HEADER_FUNC u32
cbuffer_savail (const struct cbuffer *b, const u32 size)
{
  DBG_ASSERT (cbuffer, b);
  const u32 len = cbuffer_len (b);
  ASSERT (b->cap >= len);
  ASSERT (len % size == 0);
  return (b->cap - len) / size;
}

void cbuffer_discard_all (struct cbuffer *b);
struct bytes cbuffer_get_next_avail_bytes (const struct cbuffer *b);
struct bytes cbuffer_get_next_data_bytes (const struct cbuffer *b);
void cbuffer_fakeread (struct cbuffer *b, u32 bytes);
void cbuffer_fakewrite (struct cbuffer *b, u32 bytes);
u32 cbuffer_read (void *dest, u32 size, u32 n, struct cbuffer *b);
u32 cbuffer_copy (void *dest, u32 size, u32 n, const struct cbuffer *b);
u32 cbuffer_write (const void *src, u32 size, u32 n, struct cbuffer *b);
u32 cbuffer_cbuffer_move (struct cbuffer *dest, u32 sz, u32 cnt, struct cbuffer *src);
u32 cbuffer_cbuffer_copy (struct cbuffer *dest, u32 sz, u32 cnt, const struct cbuffer *src);
i32 cbuffer_write_to_file_1 (i_file *dest, const struct cbuffer *b, u32 len, error *e);
err_t cbuffer_write_to_file_1_expect (i_file *dest, const struct cbuffer *b, u32 len, error *e);
void cbuffer_write_to_file_2 (struct cbuffer *b, u32 nwritten);
bool cbuffer_get (void *dest, u32 size, u32 idx, const struct cbuffer *b);
bool cbuffer_push_back (const void *src, u32 size, struct cbuffer *b);
bool cbuffer_push_front (const void *src, u32 size, struct cbuffer *b);
bool cbuffer_pop_back (void *dest, u32 size, struct cbuffer *b);
bool cbuffer_pop_front (void *dest, u32 size, struct cbuffer *b);
bool cbuffer_peek_back (void *dest, u32 size, const struct cbuffer *b);
bool cbuffer_peek_front (void *dest, u32 size, const struct cbuffer *b);

#define cbuffer_read_expect(dest, size, n, b)     \
  do {                                            \
    u32 __read = cbuffer_read (dest, size, n, b); \
    (void)__read; /* Unused in release */         \
    ASSERT (__read == (n));                       \
  }                                               \
  while (0)

#define cbuffer_write_expect(src, size, n, b)        \
  do {                                               \
    u32 __written = cbuffer_write (src, size, n, b); \
    (void)__written; /* Unused in release */         \
    ASSERT (__written == (n));                       \
  }                                                  \
  while (0)

#define cbuffer_cbuffer_move_max(dest, src)                 \
  do {                                                      \
    cbuffer_cbuffer_move (dest, 1, cbuffer_len (src), src); \
  }                                                         \
  while (0)

#define cbuffer_cbuffer_copy_max(dest, src)                 \
  do {                                                      \
    cbuffer_cbuffer_copy (dest, 1, cbuffer_len (src), src); \
  }                                                         \
  while (0)

#define cbuffer_push_back_expect(src, size, b)     \
  do {                                             \
    bool __ret = cbuffer_push_back (src, size, b); \
    ASSERT (__ret);                                \
  }                                                \
  while (0)

#define cbuffer_push_front_expect(src, size, b)     \
  do {                                              \
    bool __ret = cbuffer_push_front (src, size, b); \
    ASSERT (__ret);                                 \
  }                                                 \
  while (0)

#define cbuffer_pop_back_expect(dest, size, b)     \
  do {                                             \
    bool __ret = cbuffer_pop_back (dest, size, b); \
    ASSERT (__ret);                                \
  }                                                \
  while (0)

#define cbuffer_pop_front_expect(dest, size, b)     \
  do {                                              \
    bool __ret = cbuffer_pop_front (dest, size, b); \
    ASSERT (__ret);                                 \
  }                                                 \
  while (0)

#define cbuffer_peek_back_expect(dest, size, b)     \
  do {                                              \
    bool __ret = cbuffer_peek_back (dest, size, b); \
    ASSERT (__ret);                                 \
  }                                                 \
  while (0)

#define cbuffer_peek_front_expect(dest, size, b)     \
  do {                                               \
    bool __ret = cbuffer_peek_front (dest, size, b); \
    ASSERT (__ret);                                  \
  }                                                  \
  while (0)

#define cbuffer_pushb_back_expect(src, b)         \
  do {                                            \
    u8   _src  = src;                             \
    bool __ret = cbuffer_push_back (&_src, 1, b); \
    ASSERT (__ret);                               \
  }                                               \
  while (0)

#define cbuffer_pushb_front_expect(src, b)         \
  do {                                             \
    u8   _src  = src;                              \
    bool __ret = cbuffer_push_front (&_src, 1, b); \
    ASSERT (__ret);                                \
  }                                                \
  while (0)

#ifdef __cplusplus
}
#endif

#endif
