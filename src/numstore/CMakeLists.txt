# This appends to NS_SRCS
add_subdirectory(tests)

list(
    APPEND NS_SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/testing/simulation/NumstoreTestEngine.cpp
)

# pynumstore only uses numstore internals - not the public api
if(NOT SKBUILD)
    list(APPEND NS_SRCS ${CMAKE_CURRENT_SOURCE_DIR}/numstore.c)
endif()

set(NS_SRCS ${NS_SRCS} PARENT_SCOPE)
