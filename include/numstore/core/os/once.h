#pragma once

#include "numstore/core/platform.h"

#if PLATFORM_WINDOWS
#  ifndef WIN32_LEAN_AND_MEAN
#    define WIN32_LEAN_AND_MEAN
#  endif
#  ifndef _WIN32_WINNT
#    define _WIN32_WINNT 0x0601 // Windows 7+: INIT_ONCE, SetFileInformationByHandle
#  endif
#  include <windows.h>
#else
#  include <pthread.h>
#  include <time.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#if PLATFORM_WINDOWS
typedef INIT_ONCE i_once;
#  define I_ONCE_INIT INIT_ONCE_STATIC_INIT
#else
typedef pthread_once_t i_once;
#  define I_ONCE_INIT PTHREAD_ONCE_INIT
#endif

void i_once_run (i_once *once, void (*fn) (void));

#ifdef __cplusplus
}
#endif
