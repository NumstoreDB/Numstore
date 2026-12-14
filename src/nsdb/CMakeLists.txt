list(APPEND NS_SRCS ${CMAKE_CURRENT_SOURCE_DIR}/nsdb.c)

add_subdirectory(tests)

set(NS_SRCS ${NS_SRCS} PARENT_SCOPE)
