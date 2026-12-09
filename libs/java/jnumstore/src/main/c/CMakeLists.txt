find_package(Java COMPONENTS Development QUIET)
find_package(JNI QUIET)

if(NOT Java_JAVAC_EXECUTABLE OR NOT JAVA_INCLUDE_PATH OR NOT JAVA_INCLUDE_PATH2)
    message(
        WARNING
        "BUILD_JAVA_BINDINGS is ON but no JDK was found - skipping numstore_jni (set JAVA_HOME)"
    )
    return()
endif()

file(
    GLOB NS_JAVA_SRCS
    CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/../java/com/numstore/*.java
)

set(NS_JNI_HEADER_DIR ${CMAKE_CURRENT_BINARY_DIR}/include)
add_custom_command(
    OUTPUT ${NS_JNI_HEADER_DIR}/com_numstore_Native.h
    COMMAND
        ${Java_JAVAC_EXECUTABLE} -h ${NS_JNI_HEADER_DIR} -d
        ${CMAKE_CURRENT_BINARY_DIR}/classes ${NS_JAVA_SRCS}
    DEPENDS ${NS_JAVA_SRCS}
    COMMENT "Generating com_numstore_Native.h with javac -h"
    VERBATIM
)

add_library(
    numstore_jni
    SHARED
    ns_jni.c
    ${NS_JNI_HEADER_DIR}/com_numstore_Native.h
)

target_include_directories(
    numstore_jni
    PRIVATE ${JAVA_INCLUDE_PATH} ${JAVA_INCLUDE_PATH2} ${NS_JNI_HEADER_DIR}
)

target_link_libraries(numstore_jni PRIVATE numstore_nsdb)
