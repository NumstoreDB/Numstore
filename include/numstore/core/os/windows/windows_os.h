#pragma once

#include "numstore/core/platform.h"

#if PLATFORM_WINDOWS

#  include "numstore/core/error.h"
#  include "numstore/core/os/malloc.h"
#  include "numstore/core/os/os.h"
#  include "numstore/core/slab_alloc.h"
#  include "numstore/core/stdtypes.h"

#  ifdef __cplusplus
extern "C" {
#  endif

/// File handle slots. Win32 file handles are multiples of 4 and never NULL,
/// so NULL and 1 are free to use as sentinels. Any other value is occupied
/// and IS the HANDLE.
#  define WIN_SLOT_FREE    ((PVOID)0)
#  define WIN_SLOT_PENDING ((PVOID)1)

/// One thread slot. The start routine and argument live here (not on the
/// heap) - the frame outlives the thread because it's only freed on join.
struct windows_thread_frame
{
  HANDLE handle;
  DWORD  id;
  void *(*func) (void *);
  void         *arg;
  volatile LONG occupied; // 0 free, 1 occupied
};

struct windows_timer
{
  LARGE_INTEGER start;
  LARGE_INTEGER frequency;
};

struct windows_os
{
  PVOID volatile handles[MAX_OPEN_FILES];
  struct windows_thread_frame threads[MAX_THREADS];

  volatile LONG               handle_clock;
  volatile LONG               thread_clock;

  struct slab_alloc           mutex_alloc; // CRITICAL_SECTION
  struct slab_alloc           cond_alloc;  // CONDITION_VARIABLE
  struct slab_alloc           timer_alloc; // struct windows_timer

  struct i_mem                mem;
};

struct windows_os *windows_create (struct i_mem mem, error *e);
void windows_free (struct windows_os *w);

// File handles
PVOID volatile *windows_handle_reserve (struct windows_os *os, error *e);
void windows_handle_free (struct windows_os *os, PVOID volatile *slot);
PVOID windows_handle_load (PVOID volatile *slot);
void windows_handle_store (PVOID volatile *slot, PVOID value);

// Threads
struct windows_thread_frame *windows_thread_alloc (struct windows_os *os, error *e);
void windows_thread_free (struct windows_os *os, struct windows_thread_frame *t);

// Slab backed objects
CRITICAL_SECTION *windows_mutex_alloc (struct windows_os *os, error *e);
void windows_mutex_free (struct windows_os *os, CRITICAL_SECTION *m);
CONDITION_VARIABLE *windows_cond_alloc (struct windows_os *os, error *e);
void windows_cond_free (struct windows_os *os, CONDITION_VARIABLE *c);
struct windows_timer *windows_timer_alloc (struct windows_os *os, error *e);
void windows_timer_free (struct windows_os *os, struct windows_timer *t);

#  ifdef __cplusplus
}
#  endif

#endif // PLATFORM_WINDOWS
