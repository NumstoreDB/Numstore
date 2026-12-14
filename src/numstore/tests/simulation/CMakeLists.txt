list(
    APPEND NS_SRCS
    ${CMAKE_CURRENT_SOURCE_DIR}/db_state_machine.c
    ${CMAKE_CURRENT_SOURCE_DIR}/mem_vhmap.c
    ${CMAKE_CURRENT_SOURCE_DIR}/numstore_simulation.c
    ${CMAKE_CURRENT_SOURCE_DIR}/operation_generator.c
    ${CMAKE_CURRENT_SOURCE_DIR}/ref_state_machine.c
)

set(NS_SRCS ${NS_SRCS} PARENT_SCOPE)
