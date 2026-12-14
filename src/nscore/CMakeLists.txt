add_subdirectory(dpg_table)
add_subdirectory(lock_table)
add_subdirectory(pager)
add_subdirectory(txn_table)
add_subdirectory(wal)
add_subdirectory(recovery)

set(NS_SRCS ${NS_SRCS} PARENT_SCOPE)
