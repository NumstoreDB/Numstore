list(
    APPEND NS_SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/parse_multi_user_stride.c
    ${CMAKE_CURRENT_SOURCE_DIR}/parse_query.c
    ${CMAKE_CURRENT_SOURCE_DIR}/parse_subtype.c
    ${CMAKE_CURRENT_SOURCE_DIR}/parse_type.c
    ${CMAKE_CURRENT_SOURCE_DIR}/parse_type_ref.c
    ${CMAKE_CURRENT_SOURCE_DIR}/parse_user_stride.c
)

set(NS_SRCS ${NS_SRCS} PARENT_SCOPE)
