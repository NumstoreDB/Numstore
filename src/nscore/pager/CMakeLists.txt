list(
    APPEND NS_SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/page_fixture.c
    ${CMAKE_CURRENT_SOURCE_DIR}/pager.c
    ${CMAKE_CURRENT_SOURCE_DIR}/pgr_begin_txn.c
    ${CMAKE_CURRENT_SOURCE_DIR}/pgr_cancel.c
    ${CMAKE_CURRENT_SOURCE_DIR}/pgr_checkpoint.c
    ${CMAKE_CURRENT_SOURCE_DIR}/pgr_close.c
    ${CMAKE_CURRENT_SOURCE_DIR}/pgr_commit.c
    ${CMAKE_CURRENT_SOURCE_DIR}/pgr_crash.c
    ${CMAKE_CURRENT_SOURCE_DIR}/pgr_delete.c
    ${CMAKE_CURRENT_SOURCE_DIR}/pgr_evict.c
    ${CMAKE_CURRENT_SOURCE_DIR}/pgr_flush.c
    ${CMAKE_CURRENT_SOURCE_DIR}/pgr_get.c
    ${CMAKE_CURRENT_SOURCE_DIR}/pgr_get_writable.c
    ${CMAKE_CURRENT_SOURCE_DIR}/pgr_logging.c
    ${CMAKE_CURRENT_SOURCE_DIR}/pgr_new.c
    ${CMAKE_CURRENT_SOURCE_DIR}/pgr_open.c
    ${CMAKE_CURRENT_SOURCE_DIR}/pgr_release.c
    ${CMAKE_CURRENT_SOURCE_DIR}/pgr_reserve.c
    ${CMAKE_CURRENT_SOURCE_DIR}/pgr_rollback.c
    ${CMAKE_CURRENT_SOURCE_DIR}/pgr_unfix.c
    ${CMAKE_CURRENT_SOURCE_DIR}/pgr_write_header.c
)

add_subdirectory(tests)

set(NS_SRCS ${NS_SRCS} PARENT_SCOPE)
