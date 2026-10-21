load("@rules_foreign_cc//foreign_cc:defs.bzl", "configure_make")

filegroup(
    name = "srcs",
    srcs = glob(["**"]),
    visibility = ["//visibility:public"],
)

configure_make(
    name = "x264",
    configure_options = [
        "--disable-asm",  # TODO: build nasm from source to fix wrong version
        "--disable-cli",
        "--disable-opencl",
        "--enable-pic",
        "--enable-static",
    ] + select({
        "@platforms//os:macos": ["--host=aarch64-apple-darwin"],
        "//conditions:default": [],
    }),
    env = select({
        "@platforms//os:windows": {
            "AR": "lib.exe",
            "CC": "cl.exe",
        },
        "@platforms//os:macos": {
            # On macOS, Bazel defaults AR to /usr/bin/libtool which uses a different
            # calling convention than GNU ar. x264's Makefile invokes AR with GNU-style
            # syntax (e.g. `ar rc libx264.a ...`), which macOS libtool does not support.
            # Explicitly setting AR to /usr/bin/ar ensures the correct archiver is used.
            "AR": "/usr/bin/ar",
        },
        "//conditions:default": {},
    }),
    lib_source = ":srcs",
    out_static_libs = select({
        "@platforms//os:windows": ["libx264.lib"],
        "//conditions:default": ["libx264.a"],
    }),
    visibility = ["//visibility:public"],
)
