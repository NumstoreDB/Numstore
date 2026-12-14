list(
    APPEND NS_SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/aries_ctx.c
    ${CMAKE_CURRENT_SOURCE_DIR}/pgr_detect_wal_and_recover.c
    ${CMAKE_CURRENT_SOURCE_DIR}/pgr_recover.c
    ${CMAKE_CURRENT_SOURCE_DIR}/pgr_restart_analysis.c
    ${CMAKE_CURRENT_SOURCE_DIR}/pgr_restart_redo.c
    ${CMAKE_CURRENT_SOURCE_DIR}/pgr_restart_undo.c
)

set(NS_SRCS ${NS_SRCS} PARENT_SCOPE)
