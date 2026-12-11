list(
    APPEND NS_CORE_CPP_SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/ArenaAllocator.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Error.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ExtArray.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/GrLock.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Latch.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/PeriodicTask.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/SlabAllocator.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Stream.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/os/Memory.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/os/Os.cpp
)

ns_add_library(numstore_core_cpp ${NS_CORE_CPP_SRCS})
target_link_libraries(numstore_core_cpp PUBLIC numstore_core)
