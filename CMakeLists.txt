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

# Add some feature flags
include(cmake/FeatureFlags.cmake)

# Rust always links the release CRT (/defaultlib:msvcrt), even in debug builds.
# A Debug C library built with /MDd references the debug CRT (_CrtDbgReport,
# _invalid_parameter) and fails to link into the Rust test binary, so use the
# release DLL CRT in every configuration.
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

# libs/cpp wraps the C libraries (std::expected needs C++23)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# For release remove all logs
add_compile_definitions($<$<CONFIG:Release>:NLOG>)

# I use this so often - probably should remove it for all
# users - it generates compile_commands.json which is useful
# for tools like clang-server
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Nice standard directory names
include(GNUInstallDirs)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

#####################################################################
### Rust setup
if(BUILD_RUST_BINDINGS)
    include(cmake/Rust.cmake)

    # Add the library directory for numstore
    # this is pulled in as an environment variable
    # for many rust modules - see build.rs in rust crates
    corrosion_set_env_vars(
        numstore_rs
        NUMSTORE_LIB_DIR=$<TARGET_FILE_DIR:numstore>
    )
    add_dependencies(_cargo-build_numstore_rs numstore)

    corrosion_set_env_vars(
        nslang_rs
        NUMSTORE_LIB_DIR=$<TARGET_FILE_DIR:numstore_core>
    )
    add_dependencies(_cargo-build_nslang_rs numstore_core)
endif()

#####################################################################
### The numstore libraries
add_subdirectory(libs)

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
