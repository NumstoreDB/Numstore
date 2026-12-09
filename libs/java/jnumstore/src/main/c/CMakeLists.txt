find_package(JNI REQUIRED)

# javac -h writes com_numstore_Native.h. gradle (libs/java) passes its folder;
# the default is where gradle's compileJava puts it
set(NUMSTORE_JNI_HEADER_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../build/generated/jni"
    CACHE PATH
    "Folder that holds the javac generated com_numstore_Native.h"
)

add_library(numstore_jni SHARED ns_jni.c)

target_include_directories(
    numstore_jni
    PRIVATE ${JNI_INCLUDE_DIRS} "${NUMSTORE_JNI_HEADER_DIR}"
)

target_link_libraries(numstore_jni PRIVATE ns_nsdb)
