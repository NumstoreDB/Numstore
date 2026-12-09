find_package(JNI REQUIRED)

add_library(numstore_jni SHARED ns_jni.c)

target_include_directories(
    numstore_jni
    PRIVATE
        ${JNI_INCLUDE_DIRS}
        "${CMAKE_CURRENT_SOURCE_DIR}/../../../build/generated/jni"
)

target_link_libraries(numstore_jni PRIVATE ns_nsdb)
