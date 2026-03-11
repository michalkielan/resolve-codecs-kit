load("@rules_foreign_cc//foreign_cc:defs.bzl", "cmake")

filegroup(name = "srcs", srcs = glob(["**"]), visibility = ["//visibility:public"])

cmake(
    name = "fdk_aac",
    lib_source = ":srcs",
    cache_entries = {
        "BUILD_SHARED_LIBS": "OFF",
        "CMAKE_POSITION_INDEPENDENT_CODE": "ON",
    },
    out_static_libs = ["libfdk-aac.a"],
    visibility = ["//visibility:public"],
)
