include(${PROJECT_SOURCE_DIR}/cmake/NsLibrary.cmake)

# C
add_subdirectory(c/common)
add_subdirectory(c/page)
add_subdirectory(c/nslang)
add_subdirectory(c/disk_pager)
add_subdirectory(c/disk_wal)
add_subdirectory(c/nscore)
add_subdirectory(c/algorithms)
add_subdirectory(c/nsdb)
add_subdirectory(c/numstore)

# Python
add_subdirectory(python/pynumstore)

# Java
add_subdirectory(java/jnumstore/src/main/c)
