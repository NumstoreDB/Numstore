list(
    APPEND NS_SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/arena_alloc.c
    ${CMAKE_CURRENT_SOURCE_DIR}/byte_accessor.c
    ${CMAKE_CURRENT_SOURCE_DIR}/cbuffer.c
    ${CMAKE_CURRENT_SOURCE_DIR}/crash.c
    ${CMAKE_CURRENT_SOURCE_DIR}/crc.c
    ${CMAKE_CURRENT_SOURCE_DIR}/data_validator.c
    ${CMAKE_CURRENT_SOURCE_DIR}/dbl_buffer.c
    ${CMAKE_CURRENT_SOURCE_DIR}/error.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ext_array.c
    ${CMAKE_CURRENT_SOURCE_DIR}/gr_lock.c
    ${CMAKE_CURRENT_SOURCE_DIR}/htable.c
    ${CMAKE_CURRENT_SOURCE_DIR}/latch.c
    ${CMAKE_CURRENT_SOURCE_DIR}/linked_list.c
    ${CMAKE_CURRENT_SOURCE_DIR}/logging.c
    ${CMAKE_CURRENT_SOURCE_DIR}/numerics.c
    ${CMAKE_CURRENT_SOURCE_DIR}/periodic_task.c
    ${CMAKE_CURRENT_SOURCE_DIR}/robin_hood_ht.c
    ${CMAKE_CURRENT_SOURCE_DIR}/serial.c
    ${CMAKE_CURRENT_SOURCE_DIR}/slab_alloc.c
    ${CMAKE_CURRENT_SOURCE_DIR}/stream.c
    ${CMAKE_CURRENT_SOURCE_DIR}/stride.c
    ${CMAKE_CURRENT_SOURCE_DIR}/string.c
    ${CMAKE_CURRENT_SOURCE_DIR}/testing.c
    ${CMAKE_CURRENT_SOURCE_DIR}/tests.c
    ${CMAKE_CURRENT_SOURCE_DIR}/utils.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ArenaAllocator.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Error.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ExtArray.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/GrLock.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Latch.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/PeriodicTask.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/SlabAllocator.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Stream.cpp
)

add_subdirectory(os)

set(NS_SRCS ${NS_SRCS} PARENT_SCOPE)
