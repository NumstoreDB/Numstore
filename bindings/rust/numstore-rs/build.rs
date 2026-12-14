use std::env;

// bindings/rust/numstore-rs/build.rs
fn main() {
    // Where numstore is defined
    let numstore = std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join("../../../include");

    // This is set from CMake - it's the directory of the numstore static library
    let lib = std::env::var("NUMSTORE_LIB_DIR").unwrap();

    // Link with the numstore library
    println!("cargo:rustc-link-search=native={}", lib);
    println!("cargo:rustc-link-lib=static=numstore");

    // libnumstore has C++ objects in it, so it needs the C++ runtime
    match std::env::var("CARGO_CFG_TARGET_OS").as_deref() {
        Ok("macos") | Ok("ios") => println!("cargo:rustc-link-lib=dylib=c++"),
        Ok("windows") => {}
        _ => println!("cargo:rustc-link-lib=dylib=stdc++"),
    }

    // Re generate on changed
    println!("cargo:rerun-if-changed=../../../include/numstore.h");
    println!("cargo:rerun-if-env-changed=NUMSTORE_LIB_DIR");

    bindgen::Builder::default()
        .header(numstore.join("numstore.h").to_str().unwrap())
        .generate()
        .unwrap()
        .write_to_file(std::path::Path::new(&std::env::var("OUT_DIR").unwrap()).join("bindings.rs"))
        .unwrap();
}
