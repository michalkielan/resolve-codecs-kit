load("@rules_foreign_cc//foreign_cc:defs.bzl", "cmake")

filegroup(
    name = "srcs",
    srcs = glob(["**"]),
    visibility = ["//visibility:public"],
)

cmake(
    name = "opus",
    cache_entries = {
        "CMAKE_POSITION_INDEPENDENT_CODE": "ON",
        "CMAKE_INSTALL_LIBDIR": "lib",
        "OPUS_BUILD_PROGRAMS": "OFF",
        "OPUS_BUILD_SHARED_LIBRARY": "OFF",
        "OPUS_BUILD_STATIC_LIBRARY": "ON",
        "OPUS_BUILD_TESTING": "OFF",
    },
    lib_source = ":srcs",
    out_static_libs = select({
        "@platforms//os:windows": ["opus.lib"],
        "//conditions:default": ["libopus.a"],
    }),
    visibility = ["//visibility:public"],
)
