list(
    APPEND NS_SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/read_var_page_tests.c
    ${CMAKE_CURRENT_SOURCE_DIR}/visit_variables_tests.c
)

set(NS_SRCS ${NS_SRCS} PARENT_SCOPE)
