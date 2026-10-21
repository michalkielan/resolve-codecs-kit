load("@rules_cc//cc:defs.bzl", "cc_library")
load("//tools/build_defs:cpp_flags.bzl", "CPP_STD")

COMMON_COPTS = [
    "-fPIC",
    "-Wno-unused-variable",
]

cc_library(
    name = "wrapper",
    srcs = [
        "host_api.cpp",
        "plugin_api.cpp",
    ],
    hdrs = [
        "IOPluginDefs.h",
        "IOPluginProps.h",
        "host_api.h",
        "plugin_api.h",
    ],
    copts = CPP_STD + select({
        "@platforms//os:linux": COMMON_COPTS,
        "@platforms//os:macos": COMMON_COPTS,
        "@platforms//os:windows": [
            "/EHsc",
            "/wd4101",
        ],
        "//conditions:default": [],
    }),
    features = select({
        "@platforms//os:windows": ["-default_cpp_std"],
        "//conditions:default": [],
    }),
    includes = ["."],
    linkstatic = True,
    visibility = ["//visibility:public"],
)
