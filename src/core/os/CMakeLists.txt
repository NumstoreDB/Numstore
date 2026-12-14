list(
    APPEND NS_SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/malloc.c
    ${CMAKE_CURRENT_SOURCE_DIR}/os.c
    ${CMAKE_CURRENT_SOURCE_DIR}/Memory.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Os.cpp
)

add_subdirectory(faulty)
add_subdirectory(posix)
add_subdirectory(windows)

set(NS_SRCS ${NS_SRCS} PARENT_SCOPE)
