#####################################################################
### ns_cpp
### C++ wrappers over the C libraries. They wrap, they do not re-implement:
### the C code is the implementation, and its tests are the tests. The .cpp
### files hold only the wrappers' own TESTs, which unit_tests runs.

list(
    APPEND NS_CPP_SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/common/Error.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/common/Latch.cpp
)

ns_add_library(ns_cpp ${NS_CPP_SRCS})
add_library(numstore::cpp ALIAS ns_cpp)
target_link_libraries(ns_cpp PUBLIC ns_numstore)
