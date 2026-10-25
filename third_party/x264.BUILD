load("@rules_foreign_cc//foreign_cc:defs.bzl", "configure_make")

filegroup(
    name = "srcs",
    srcs = glob(["**"]),
    visibility = ["//visibility:public"],
)

configure_make(
    name = "x264",
    configure_options = [
        "--disable-cli",
        "--disable-opencl",
        "--enable-pic",
        "--enable-static",
    ] + select({
        "@platforms//os:macos": ["--host=aarch64-apple-darwin"],
        "//conditions:default": [],
    }),
    configure_prefix = select({
        # Prevent Bazel C++ compiler flags from being passed to NASM.
        "@platforms//cpu:x86_64": "env -u ASFLAGS ",
        "//conditions:default": "",
    }),
    env = select({
        "@platforms//os:windows": {
            "AR": "lib.exe",
            "CC": "cl.exe",
            # rules_foreign_cc runs the build in MSYS2 and does not inherit the
            # host PATH where NASM is installed.
            "PATH": "/c/Program Files/NASM:/usr/bin:/c/Windows/System32:/c/Windows",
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
