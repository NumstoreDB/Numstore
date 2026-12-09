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
 * @brief Functions and data structures on bytes or strings
 */

#ifndef SERIAL_H
#define SERIAL_H

#include "ns_latch.h"
#include "ns_stdtypes.h"

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************
 * SECTION: Serializer
 * ----------------------------------------------------------------------------
 * @brief Easy way to Serialize data into a buffer
 ******************************************************************************/

struct serializer
{
  latch     latch;
  u8       *data;
  u32       dlen;
  const u32 dcap;
};

// Not visible from C++: latch is std::atomic there, which makes the struct
// non-copyable, so C++ returns it through a hidden pointer and C does not
#ifndef __cplusplus
struct serializer srlizr_create (u8 *data, u32 dcap);
#endif

bool srlizr_write (struct serializer *dest, const void *src, u32 len);
#define srlizr_write_expect(dest, src, len)   \
  do {                                        \
    bool ret = srlizr_write (dest, src, len); \
    ASSERT (ret);                             \
  }                                           \
  while (0)

/******************************************************************************
 * SECTION: Deserializer
 * ----------------------------------------------------------------------------
 * @brief Easy way to deserialize data from a buffer
 ******************************************************************************/

struct deserializer
{
  latch     latch;
  const u8 *data;
  u32       head;
  const u32 dlen;
};

// Not visible from C++: latch is std::atomic there, which makes the struct
// non-copyable, so C++ returns it through a hidden pointer and C does not
#ifndef __cplusplus
struct deserializer dsrlizr_create (const u8 *data, u32 dlen);
#endif

bool dsrlizr_read (void *dest, u32 dlen, struct deserializer *src);
#define dsrlizr_read_expect(dest, dlen, src)   \
  do {                                         \
    bool ret = dsrlizr_read (dest, dlen, src); \
    ASSERT (ret);                              \
  }                                            \
  while (0)

#ifdef __cplusplus
}
#endif

#endif // SERIAL_H
