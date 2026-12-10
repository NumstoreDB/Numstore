list(
    APPEND NS_CORE_CPP_SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/Error.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Latch.cpp
)

ns_add_library(numstore_core_cpp ${NS_CORE_CPP_SRCS})
target_link_libraries(numstore_core_cpp PUBLIC numstore)
