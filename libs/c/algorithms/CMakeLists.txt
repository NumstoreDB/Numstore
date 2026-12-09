list(APPEND NS_ALGORITHMS_SRCS ${CMAKE_CURRENT_SOURCE_DIR}/ns_node_updates.c)

add_subdirectory(numstore)
add_subdirectory(rope)
add_subdirectory(var)

ns_add_library(numstore_algorithms ${NS_ALGORITHMS_SRCS})
target_link_libraries(
    numstore_algorithms
    PUBLIC numstore_nslang numstore_nscore
)
