list(
    APPEND NS_DISK_WAL_CPP_SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/WalIStream.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/WalOStream.cpp
)

ns_add_library(numstore_disk_wal_cpp ${NS_DISK_WAL_CPP_SRCS})
target_link_libraries(
    numstore_disk_wal_cpp
    PUBLIC numstore_disk_wal numstore_core_cpp
)
