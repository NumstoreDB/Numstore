list(APPEND NS_DISK_PAGER_CPP_SRCS ${CMAKE_CURRENT_SOURCE_DIR}/FilePager.cpp)

ns_add_library(numstore_disk_pager_cpp ${NS_DISK_PAGER_CPP_SRCS})

target_link_libraries(
    numstore_disk_pager_cpp
    PUBLIC numstore_disk_pager numstore_core_cpp
)
