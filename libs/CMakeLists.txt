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
if(BUILD_PYNUMSTORE_BINDINGS)
    add_subdirectory(python/pynumstore)
endif()

# Java - the JNI library needs the header that javac generates
# (see libs/java/jnumstore/build.gradle)
if(BUILD_JAVA_BINDINGS)
    add_subdirectory(java/jnumstore/src/main/c)
endif()

# C++ wrappers over the C libraries
add_subdirectory(cpp)
