add_executable(ns_dlread ns_dlread.c)
target_link_libraries(ns_dlread PRIVATE numstore)

add_executable(ns_nspprint ns_nspprint.c)
target_link_libraries(ns_nspprint PRIVATE numstore)

add_executable(ns_nsspprint ns_nsspprint.c)
target_link_libraries(ns_nsspprint PRIVATE numstore)

add_executable(ns_simtest ns_simtest.c)
target_link_libraries(ns_simtest PRIVATE numstore)

add_executable(ns_walpprint ns_walpprint.c)
target_link_libraries(ns_walpprint PRIVATE numstore)

add_executable(print_all_vars print_all_vars.c)
target_link_libraries(print_all_vars PRIVATE numstore)

add_executable(print_query print_query.c)
target_link_libraries(print_query PRIVATE numstore)

add_executable(print_type print_type.c)
target_link_libraries(print_type PRIVATE numstore)

add_executable(resolve_type_ref resolve_type_ref.c)
target_link_libraries(resolve_type_ref PRIVATE numstore)

#####################################################################
### unit_tests
### gen_tests.py scrapes TEST(...) out of every library and writes the main().
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    find_package(Python3 COMPONENTS Interpreter REQUIRED)

    set(_unit_tests_c ${CMAKE_CURRENT_BINARY_DIR}/unit_tests.c)

    # Which os backend's tests to scrape. WIN32 is the target, not the host, so
    # this stays right under a mingw cross build.
    if(WIN32)
        set(_unit_tests_platform windows)
    else()
        set(_unit_tests_platform posix)
    endif()

    add_custom_command(
        OUTPUT ${_unit_tests_c}
        COMMAND
            ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/gen_tests.py
            ${CMAKE_CURRENT_SOURCE_DIR}/unit_tests.c.in ${_unit_tests_c}
            ${_unit_tests_platform}
        DEPENDS
            ${CMAKE_CURRENT_SOURCE_DIR}/gen_tests.py
            ${CMAKE_CURRENT_SOURCE_DIR}/unit_tests.c.in
            $<TARGET_PROPERTY:numstore_core,SOURCES>
            $<TARGET_PROPERTY:numstore_page,SOURCES>
            $<TARGET_PROPERTY:numstore_nslang,SOURCES>
            $<TARGET_PROPERTY:numstore_disk_pager,SOURCES>
            $<TARGET_PROPERTY:numstore_disk_wal,SOURCES>
            $<TARGET_PROPERTY:numstore_nscore,SOURCES>
            $<TARGET_PROPERTY:numstore_algorithms,SOURCES>
            $<TARGET_PROPERTY:numstore_nsdb,SOURCES>
            $<TARGET_PROPERTY:numstore,SOURCES>
            $<TARGET_PROPERTY:numstore_core_cpp,SOURCES>
            $<TARGET_PROPERTY:numstore_disk_pager_cpp,SOURCES>
            $<TARGET_PROPERTY:numstore_disk_wal_cpp,SOURCES>
            $<TARGET_PROPERTY:numstore_cpp,SOURCES>
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        COMMENT "Generating unit_tests.c"
        VERBATIM
    )

    add_executable(unit_tests ${_unit_tests_c})
    # numstore_cpp links to numstore, which links to all the others, so this is
    # every library
    target_link_libraries(unit_tests PRIVATE numstore_cpp)
endif()
