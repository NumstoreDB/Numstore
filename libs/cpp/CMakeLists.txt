#####################################################################
### numstore_cpp
### C++ wrappers over the C libraries. They wrap, they do not re-implement:
### the C code is the implementation, and its tests are the tests. The .cpp
### files hold only the wrappers' own TESTs, which unit_tests runs.

list(
    APPEND NS_CPP_SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/core/Error.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/core/Latch.cpp
)

ns_add_library(numstore_cpp ${NS_CPP_SRCS})
target_link_libraries(numstore_cpp PUBLIC numstore)
