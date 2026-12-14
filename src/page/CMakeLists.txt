list(
    APPEND NS_SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/page.c
    ${CMAKE_CURRENT_SOURCE_DIR}/page_data_list.c
    ${CMAKE_CURRENT_SOURCE_DIR}/page_fsm.c
    ${CMAKE_CURRENT_SOURCE_DIR}/page_inner_node.c
    ${CMAKE_CURRENT_SOURCE_DIR}/page_var_hash_page.c
    ${CMAKE_CURRENT_SOURCE_DIR}/page_var_page.c
    ${CMAKE_CURRENT_SOURCE_DIR}/page_var_tail.c
)

set(NS_SRCS ${NS_SRCS} PARENT_SCOPE)
