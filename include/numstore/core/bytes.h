#pragma once

#include "numstore/core/stdtypes.h"

#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************
 * SECTION: Bytes
 * ----------------------------------------------------------------------------
 * @brief A sized byte array
 *
 * Used all throughout the code - a collection of bytes that has a size
 ******************************************************************************/

struct bytes
{
  u8 *head;
  u32 len;
};

struct cbytes
{
  const u8 *head;
  u32       len;
};

#define bytes_from(buffer)                   \
  (struct bytes)                             \
  {                                          \
    .head = (buffer), .len = sizeof (buffer) \
  }

#define bytes_null() (struct bytes){.head = NULL, .len = 0}

#ifdef __cplusplus
}
#endif
