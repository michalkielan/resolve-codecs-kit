load("@rules_cc//cc:defs.bzl", "cc_library")

cc_library(
    name = "common",
    hdrs = [
        "constants.h",
        "platform.h",
        "scope_exit.h",
        "util.h",
        "//source/common/generated:version",
    ],
    includes = [".."],
    linkstatic = True,
    visibility = ["//visibility:public"],
)
