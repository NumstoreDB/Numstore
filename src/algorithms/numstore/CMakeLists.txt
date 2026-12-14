list(
    APPEND NS_SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/numstore_create.c
    ${CMAKE_CURRENT_SOURCE_DIR}/numstore_delete.c
    ${CMAKE_CURRENT_SOURCE_DIR}/numstore_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/numstore_init_pager.c
    ${CMAKE_CURRENT_SOURCE_DIR}/numstore_insert.c
    ${CMAKE_CURRENT_SOURCE_DIR}/numstore_read.c
    ${CMAKE_CURRENT_SOURCE_DIR}/numstore_read_malloc.c
    ${CMAKE_CURRENT_SOURCE_DIR}/numstore_remove.c
    ${CMAKE_CURRENT_SOURCE_DIR}/numstore_remove_malloc.c
    ${CMAKE_CURRENT_SOURCE_DIR}/numstore_write.c
)

add_subdirectory(tests)

set(NS_SRCS ${NS_SRCS} PARENT_SCOPE)
