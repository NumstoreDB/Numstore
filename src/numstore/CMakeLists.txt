# This appends to NS_SRCS
add_subdirectory(tests)

# testing/simulation is work in progress and is not built yet.
# Its test is TEST_DISABLED, so unit_tests does not reference it.

list(APPEND NS_SRCS ${CMAKE_CURRENT_SOURCE_DIR}/numstore.c)

set(NS_SRCS ${NS_SRCS} PARENT_SCOPE)
