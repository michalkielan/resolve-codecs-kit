load("@rules_cc//cc:defs.bzl", "cc_library")
load("//tools/build_defs:cpp_flags.bzl", "CPP_STD")

cc_library(
    name = "common",
    srcs = [
        "util.cpp",
    ],
    hdrs = [
        "constants.h",
        "platform.h",
        "scope_exit.h",
        "util.h",
        "//source/common/generated:version",
    ],
    copts = CPP_STD,
    features = select({
        "@platforms//os:windows": ["-default_cpp_std"],
        "//conditions:default": [],
    }),
    includes = [".."],
    linkstatic = True,
    visibility = ["//visibility:public"],
)
