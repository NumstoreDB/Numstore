list(APPEND NS_SRCS ${CMAKE_CURRENT_SOURCE_DIR}/aries_tests.c)

add_subdirectory(numstore)
add_subdirectory(regressions)
add_subdirectory(simulation)

set(NS_SRCS ${NS_SRCS} PARENT_SCOPE)
