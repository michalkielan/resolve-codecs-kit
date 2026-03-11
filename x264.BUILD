load("@rules_foreign_cc//foreign_cc:defs.bzl", "configure_make")

filegroup(name = "srcs", srcs = glob(["**"]), visibility = ["//visibility:public"])

configure_make(
    name = "x264",
    lib_source = ":srcs",
    configure_options = [
        "--enable-static",
        "--disable-shared",
        "--disable-opencl",
        "--disable-cli",
        "--enable-pic",
        "--disable-asm", # TODO: build nasm from source to fix wrong version
    ],
    out_static_libs = ["libx264.a"],
    visibility = ["//visibility:public"],
)
