#pragma once

/******************************************************************************
 * SECTION: Atomics
 * ----------------------------------------------------------------------------
 * @brief C11 atomics that also compile as C++
 *
 * The core headers use C11 atomics (_Atomic, atomic_load_explicit, ...).
 * The C++ wrappers include these headers, but C++ before C++23 has no
 * <stdatomic.h>. GCC and MSVC reject _Atomic in C++. Clang accepts it
 * only as an extension.
 *
 * In C++ this header maps the C names onto <atomic>, the same way the
 * C++23 <stdatomic.h> does. std::atomic<T> has the same size and
 * representation as _Atomic T for the types we use (int, unsigned, bool),
 * so structs that hold atomics have the same layout in C and C++.
 *
 * Include this header instead of <stdatomic.h>.
 ******************************************************************************/

#ifdef __cplusplus

#  include <atomic>

#  ifndef _Atomic
#    define _Atomic(T) std::atomic<T>
#  endif

using std::atomic_bool;
using std::atomic_int;
using std::atomic_uint;

using std::memory_order;
using std::memory_order_acq_rel;
using std::memory_order_acquire;
using std::memory_order_consume;
using std::memory_order_relaxed;
using std::memory_order_release;
using std::memory_order_seq_cst;

using std::atomic_compare_exchange_strong;
using std::atomic_compare_exchange_strong_explicit;
using std::atomic_compare_exchange_weak;
using std::atomic_compare_exchange_weak_explicit;
using std::atomic_exchange;
using std::atomic_exchange_explicit;
using std::atomic_fetch_add;
using std::atomic_fetch_add_explicit;
using std::atomic_fetch_and;
using std::atomic_fetch_and_explicit;
using std::atomic_fetch_or;
using std::atomic_fetch_or_explicit;
using std::atomic_fetch_sub;
using std::atomic_fetch_sub_explicit;
using std::atomic_load;
using std::atomic_load_explicit;
using std::atomic_signal_fence;
using std::atomic_store;
using std::atomic_store_explicit;
using std::atomic_thread_fence;

#else

#  include <stdatomic.h>

#endif
