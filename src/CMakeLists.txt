#####################################################################
### libnumstore
### Every directory appends its C and C++ sources to NS_SRCS, and all
### of them compile into the one library.
set(NS_SRCS "")

add_subdirectory(core)
add_subdirectory(page)
add_subdirectory(nslang)
add_subdirectory(disk_pager)
add_subdirectory(disk_wal)
add_subdirectory(nscore)
add_subdirectory(algorithms)
add_subdirectory(nsdb)
add_subdirectory(numstore)

add_library(numstore STATIC ${NS_SRCS})
add_library(numstore::numstore ALIAS numstore)

set_target_properties(
    numstore
    PROPERTIES POSITION_INDEPENDENT_CODE ON EXPORT_NAME numstore
)

# include/numstore.h is the public api. Everything in include/numstore/ is
# internal
target_include_directories(
    numstore
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

if(EXPERIMENTAL_HIERARCHIAL_TXNS)
    target_compile_definitions(numstore PRIVATE EXPERIMENTAL_HIERARCHIAL_TXNS)
endif()

# MSVC needs experimental for c11 atomics
if(MSVC)
    target_compile_options(numstore PUBLIC /experimental:c11atomics)
endif()

# Prefer using -pthread instead of -lpthread
set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)
target_link_libraries(numstore PUBLIC Threads::Threads)

# long double / complex helpers are in libm on glibc.
if(UNIX AND NOT APPLE)
    target_link_libraries(numstore PUBLIC m)
endif()

install(
    TARGETS numstore
    EXPORT numstoreTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

# The one public header
install(
    FILES ${PROJECT_SOURCE_DIR}/include/numstore.h
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

# The installed package carries the version from version.txt, so a consumer can
# pin it with find_package(numstore 1.5).
include(CMakePackageConfigHelpers)

configure_package_config_file(
    ${PROJECT_SOURCE_DIR}/cmake/numstoreConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/numstoreConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/numstore
)
write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/numstoreConfigVersion.cmake
    COMPATIBILITY SameMajorVersion
)

install(
    EXPORT numstoreTargets
    FILE numstoreTargets.cmake
    NAMESPACE numstore::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/numstore
)
install(
    FILES
        ${CMAKE_CURRENT_BINARY_DIR}/numstoreConfig.cmake
        ${CMAKE_CURRENT_BINARY_DIR}/numstoreConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/numstore
)

# pkg-config: cc main.c $(pkg-config --cflags --libs numstore)
# libnumstore has C++ objects in it, so a C consumer also links the C++
# runtime
if(APPLE)
    set(NS_PC_SYSTEM_LIBS "-lc++")
elseif(UNIX)
    set(NS_PC_SYSTEM_LIBS "-lstdc++ -pthread -lm")
endif()
configure_file(
    ${PROJECT_SOURCE_DIR}/cmake/numstore.pc.in
    ${CMAKE_CURRENT_BINARY_DIR}/numstore.pc
    @ONLY
)
install(
    FILES ${CMAKE_CURRENT_BINARY_DIR}/numstore.pc
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)
