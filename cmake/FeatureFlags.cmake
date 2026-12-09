option(
    EXPERIMENTAL_HIERARCHIAL_TXNS
    "Build with hierarchial transactions - this is a WIP feature"
    OFF
)

option(
    BUILD_JAVA_BINDINGS
    "Build numstore_jni for jnumstore - needs a JDK (skipped with a warning when there is none)"
    OFF
)

option(
    BUILD_PYNUMSTORE_BINDINGS
    "Build the pynumstore python extension (only when scikit-build drives the build)"
    OFF
)

option(
    BUILD_RUST_BINDINGS
    "Build the rust crates (numstore-rs, core-rs, nslang-rs) through corrosion"
    OFF
)

option(BUILD_APPS "Build all apps in apps directory" ON)

option(BUILD_SAMPLES "Build all apps in apps directory" ON)
