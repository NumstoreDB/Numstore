cmake_minimum_required(VERSION 3.20)

# Project version parsing
file(READ "${CMAKE_CURRENT_SOURCE_DIR}/version.txt" NUMSTORE_VERSION)
string(STRIP "${NUMSTORE_VERSION}" NUMSTORE_VERSION)
string(REGEX REPLACE "^v" "" NUMSTORE_VERSION "${NUMSTORE_VERSION}")
string(
    REGEX MATCH "^[0-9]+(\\.[0-9]+)*"
    NUMSTORE_CMAKE_VERSION
    "${NUMSTORE_VERSION}"
)
project(numstore VERSION ${NUMSTORE_CMAKE_VERSION} LANGUAGES C CXX)

# True when numstore is built on its own, false when a parent project
# (pynumstore, jnumstore) pulls it in with add_subdirectory. Settings that
# change the whole build only apply when it is true. (PROJECT_IS_TOP_LEVEL
# needs cmake 3.21)
if(CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
    set(NS_TOP_LEVEL ON)
else()
    set(NS_TOP_LEVEL OFF)
endif()

# Add some feature flags
include(cmake/FeatureFlags.cmake)

# Rust always links the release CRT (/defaultlib:msvcrt), even in debug builds.
# A Debug C library built with /MDd references the debug CRT (_CrtDbgReport,
# _invalid_parameter) and fails to link into numstore-rs, so use the release
# DLL CRT in every configuration.
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreadedDLL")
endif()

# MSVC uses its old preprocessor for C++ unless told otherwise (C11 already
# turns on the new one). The old one breaks `, ##__VA_ARGS__` in TEST_CASE
# (ns_testing.h), so C++ tests fail with "'_tc_prev': undeclared identifier".
add_compile_options(
    $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/Zc:preprocessor>
)

# C standard is 11 (it uses atomics)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# The C++ sources wrap the C sources
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# For release remove all logs
add_compile_definitions($<$<CONFIG:Release>:NLOG>)

include(GNUInstallDirs)

if(NS_TOP_LEVEL)
    # compile_commands.json for clangd and friends
    set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

    # Nice standard directory names
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
endif()

#####################################################################
### The numstore library
add_subdirectory(src)

#####################################################################
### Any type of executable app
if(BUILD_APPS)
    add_subdirectory(apps)
endif()

#####################################################################
### Sample programs
if(BUILD_SAMPLES)
    add_subdirectory(samples)
endif()
