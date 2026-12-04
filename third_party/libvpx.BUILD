load("@rules_foreign_cc//foreign_cc:defs.bzl", "configure_make")

filegroup(
    name = "srcs",
    srcs = glob(["**"]),
    visibility = ["//visibility:public"],
)

configure_make(
    name = "libvpx",
    configure_options = [
        "--target=generic-gnu",
        "--enable-pic",
        "--disable-examples",
        "--disable-tools",
        "--disable-docs",
        "--enable-vp9-highbitdepth",
    ],
    env = select({
        "@platforms//os:macos": {
            # On macOS, Bazel defaults AR to /usr/bin/libtool which uses a different
            # calling convention than GNU ar. libvpx's Makefile invokes AR with GNU-style
            # syntax (e.g. `$(AR) $(ARFLAGS) $@ $^`), which macOS libtool does not support.
            # Explicitly setting AR to /usr/bin/ar ensures the correct archiver is used.
            "AR": "/usr/bin/ar",
        },
        "//conditions:default": {},
    }),
    lib_source = ":srcs",
    out_static_libs = ["libvpx.a"],
    visibility = ["//visibility:public"],
)
