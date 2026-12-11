list(
    APPEND NS_NUMSTORE_CPP_SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/testing/simulation/NumstoreTestEngine.cpp
)

ns_add_library(numstore_cpp ${NS_NUMSTORE_CPP_SRCS})
target_link_libraries(
    numstore_cpp
    PUBLIC
        numstore
        numstore_core_cpp
        numstore_disk_pager_cpp
        numstore_disk_wal_cpp
)
