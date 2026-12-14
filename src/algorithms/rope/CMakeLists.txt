list(
    APPEND NS_SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/balance_and_release.c
    ${CMAKE_CURRENT_SOURCE_DIR}/rope_dl_init.c
    ${CMAKE_CURRENT_SOURCE_DIR}/rope_dl_scan.c
    ${CMAKE_CURRENT_SOURCE_DIR}/rope_get_number_of_layers.c
    ${CMAKE_CURRENT_SOURCE_DIR}/rope_in_scan.c
    ${CMAKE_CURRENT_SOURCE_DIR}/rope_insert.c
    ${CMAKE_CURRENT_SOURCE_DIR}/rope_layer_scan.c
    ${CMAKE_CURRENT_SOURCE_DIR}/rope_page_stats.c
    ${CMAKE_CURRENT_SOURCE_DIR}/rope_read.c
    ${CMAKE_CURRENT_SOURCE_DIR}/rope_rebalance.c
    ${CMAKE_CURRENT_SOURCE_DIR}/rope_remove.c
    ${CMAKE_CURRENT_SOURCE_DIR}/rope_seek.c
    ${CMAKE_CURRENT_SOURCE_DIR}/rope_validate.c
    ${CMAKE_CURRENT_SOURCE_DIR}/rope_write.c
)

set(NS_SRCS ${NS_SRCS} PARENT_SCOPE)
