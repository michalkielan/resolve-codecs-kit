load("@rules_cc//cc:defs.bzl", "cc_library")
load("//tools/build_defs:cpp_flags.bzl", "CPP_STD")

package(default_visibility = ["//visibility:public"])

cc_library(
    name = "logger",
    srcs = [
        "logger.h",
    ],
    copts = CPP_STD,
    includes = [".."],
    linkstatic = True,
    visibility = ["//visibility:public"],
    deps = [
        "//source/common",
        "//source/wrapper",
    ],
)
