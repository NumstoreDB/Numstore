list(
    APPEND NS_SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/wal_istream.c
    ${CMAKE_CURRENT_SOURCE_DIR}/wal_ostream.c
    ${CMAKE_CURRENT_SOURCE_DIR}/WalIStream.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/WalOStream.cpp
)

set(NS_SRCS ${NS_SRCS} PARENT_SCOPE)
