#pragma once

#if defined(__clang__)
#  define NODISCARD __attribute__ ((warn_unused_result))
#elif defined(__GNUC__) && __GNUC__ >= 7
#  define NODISCARD [[nodiscard]]
#else
#  define NODISCARD
#endif
