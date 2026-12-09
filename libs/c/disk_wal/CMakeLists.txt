list(
    APPEND NS_DISK_WAL_SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/ns_wal_istream.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ns_wal_ostream.c
)

ns_add_library(numstore_disk_wal ${NS_DISK_WAL_SRCS})
target_link_libraries(numstore_disk_wal PUBLIC numstore_core)
