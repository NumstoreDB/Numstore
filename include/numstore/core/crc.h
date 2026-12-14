#pragma once

#include "numstore/core/stdtypes.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 checksum_init (void);
void checksum_execute (u32 *state, const u8 *data, const u32 len);

#ifdef __cplusplus
}
#endif
