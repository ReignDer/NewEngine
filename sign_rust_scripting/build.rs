use std::env;
use std::path::PathBuf;

fn main()
{
    let manifest_dir = PathBuf::from(env::var("CARGO_MANIFEST_DIR").unwrap());
    let sign_src_dir = manifest_dir.join("../Sign/src");
    let header = sign_src_dir.join("Sign/Rust-ScriptCore/engine_api.h");
    println!("cargo::rerun-if-changed={}", header.display());

    let bindings = bindgen::Builder::default()
        .header(header.to_str().unwrap())
        .clang_args(["-x", "c++", "-std=c++23", &format!("-I{}", sign_src_dir.display())])
        .derive_copy(true)
        .derive_debug(true)
        .derive_default(true)
        .enable_cxx_namespaces()
        .opaque_type("std::.*")
        .allowlist_type("Sign::.*")
        .allowlist_function("sign_script_.*")
        .generate()
        .expect("Unable to generate bindings");

        let out_path = PathBuf::from(env::var("OUT_DIR").unwrap());
        bindings
            .write_to_file(out_path.join("bindings.rs"))
            .expect("Coundnt write bindings");
}