option(
    EXPERIMENTAL_HIERARCHIAL_TXNS
    "Build with hierarchial transactions - this is a WIP feature"
    OFF
)

option(
    BUILD_JAVA_BINDINGS
    "Build numstore_jni for jnumstore - needs a JDK and the header javac generates (run through gradle in libs/java)"
    ON
)

option(
    BUILD_PYNUMSTORE_BINDINGS
    "Build the pynumstore python extension (only when scikit-build drives the build)"
    ON
)

option(
    BUILD_RUST_BINDINGS
    "Build the rust crates (numstore-rs, common-rs, nslang-rs) through corrosion"
    ON
)
