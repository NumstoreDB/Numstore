# ns_add_library(<target> <sources>...)
#
# One of the numstore static libraries. Every library is flat
#
# Only numstore has a public header.
function(ns_add_library target)
    add_library(${target} STATIC ${ARGN})

    string(REGEX REPLACE "^numstore_" "" short_name ${target})
    add_library(numstore::${short_name} ALIAS ${target})

    target_include_directories(
        ${target}
        PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    )
    set_target_properties(
        ${target}
        PROPERTIES POSITION_INDEPENDENT_CODE ON EXPORT_NAME ${short_name}
    )

    if(EXPERIMENTAL_HIERARCHIAL_TXNS)
        target_compile_definitions(
            ${target}
            PRIVATE EXPERIMENTAL_HIERARCHIAL_TXNS
        )
    endif()

    # MSVC needs experimental for c11 atomics
    if(MSVC)
        target_compile_options(${target} PUBLIC /experimental:c11atomics)
    endif()

    # A static library needs the libraries it links to at the consumer's link
    # step, so all of them are installed and exported together
    install(
        TARGETS ${target}
        EXPORT numstoreTargets
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    )
endfunction()
