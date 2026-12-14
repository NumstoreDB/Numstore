list(APPEND NS_SRCS ${CMAKE_CURRENT_SOURCE_DIR}/node_updates.c)

add_subdirectory(numstore)
add_subdirectory(rope)
add_subdirectory(var)

set(NS_SRCS ${NS_SRCS} PARENT_SCOPE)
