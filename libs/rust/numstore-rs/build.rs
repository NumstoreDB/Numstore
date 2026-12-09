use std::env;

// libs/c/numstore-sys/build.rs
fn main() {
    // Where numstore is defined
    let numstore = std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join("../../c/numstore");

    // This is set from CMake - it's the directory of the numstore static library
    let lib = std::env::var("NUMSTORE_LIB_DIR").unwrap();

    // Link with the numstore libraries. A static library comes before the
    // ones it depends on
    println!("cargo:rustc-link-search=native={}", lib);
    for name in [
        "numstore",
        "numstore_nsdb",
        "numstore_algorithms",
        "numstore_nscore",
        "numstore_disk_wal",
        "numstore_disk_pager",
        "numstore_nslang",
        "numstore_page",
        "numstore_core",
    ] {
        println!("cargo:rustc-link-lib=static={}", name);
    }

    // Re generate on changed
    println!("cargo:rerun-if-changed=../../c/numstore/include/numstore.h");
    println!("cargo:rerun-if-env-changed=NUMSTORE_LIB_DIR");

    bindgen::Builder::default()
        .header(numstore.join("include/numstore.h").to_str().unwrap())
        .generate()
        .unwrap()
        .write_to_file(std::path::Path::new(&std::env::var("OUT_DIR").unwrap()).join("bindings.rs"))
        .unwrap();
}
