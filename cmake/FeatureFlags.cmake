option(
    EXPERIMENTAL_HIERARCHIAL_TXNS
    "Build with hierarchial transactions - this is a WIP feature"
    OFF
)

# Apps and samples are for working on numstore itself, so a parent project
# that pulls numstore in with add_subdirectory does not get them by default
option(BUILD_APPS "Build the apps and unit tests in apps/" ${NS_TOP_LEVEL})

option(BUILD_SAMPLES "Build the C samples in samples/" ${NS_TOP_LEVEL})
