list(
    APPEND NS_NSLANG_SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/ns_lexer.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ns_tokens.c
)

add_subdirectory(parsers)
add_subdirectory(types)

ns_add_library(numstore_nslang ${NS_NSLANG_SRCS})
target_link_libraries(numstore_nslang PUBLIC numstore_page)
