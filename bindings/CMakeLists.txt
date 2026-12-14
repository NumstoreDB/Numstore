# Python
if(BUILD_PYNUMSTORE_BINDINGS)
    add_subdirectory(python/pynumstore)
endif()

# Java
if(BUILD_JAVA_BINDINGS)
    add_subdirectory(java/jnumstore/src/main/c)
endif()
