list(
    APPEND NS_SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/lexer.c
    ${CMAKE_CURRENT_SOURCE_DIR}/tokens.c
)

add_subdirectory(parsers)
add_subdirectory(types)

set(NS_SRCS ${NS_SRCS} PARENT_SCOPE)
