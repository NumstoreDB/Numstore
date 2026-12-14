list(
    APPEND NS_SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/find_var_page.c
    ${CMAKE_CURRENT_SOURCE_DIR}/init_var_hash_map.c
    ${CMAKE_CURRENT_SOURCE_DIR}/read_var_page.c
    ${CMAKE_CURRENT_SOURCE_DIR}/var_create.c
    ${CMAKE_CURRENT_SOURCE_DIR}/var_delete.c
    ${CMAKE_CURRENT_SOURCE_DIR}/var_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/var_get_or_create.c
    ${CMAKE_CURRENT_SOURCE_DIR}/var_update.c
    ${CMAKE_CURRENT_SOURCE_DIR}/visit_variables.c
    ${CMAKE_CURRENT_SOURCE_DIR}/write_var_page.c
)

set(NS_SRCS ${NS_SRCS} PARENT_SCOPE)
