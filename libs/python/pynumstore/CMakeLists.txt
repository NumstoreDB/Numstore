#####################################################################
### pynumstore
### scikit-build-core defines SKBUILD, and a wheel build wants nothing else.
if(SKBUILD)
    find_package(
        Python
        3.9
        REQUIRED
        COMPONENTS Interpreter Development.Module NumPy
    )

    python_add_library(_pynumstore MODULE WITH_SOABI ns_pynumstore.c)
    # pynumstore sits on the nsdb layer, not on the public ns_* api, so it
    # needs numstore_nsdb (and what that links to) and nothing of numstore
    target_link_libraries(_pynumstore PRIVATE numstore_nsdb Python::NumPy)
    set_target_properties(_pynumstore PROPERTIES C_VISIBILITY_PRESET hidden)

    install(TARGETS _pynumstore LIBRARY DESTINATION pynumstore COMPONENT python)

    return()
endif()
