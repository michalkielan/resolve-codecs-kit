load("@rules_cc//cc:defs.bzl", "cc_library")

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
    copts = select({
        "@platforms//os:linux": [
            "-std=c++14",
            "-fPIC",
            "-Wno-unused-variable",
        ],
        "@platforms//os:macos": [
            "-std=c++14",
            "-fPIC",
            "-Wno-unused-variable",
        ],
        "@platforms//os:windows": [
            "/std:c++14",
            "/EHsc",
            "/wd4101",
        ],
        "//conditions:default": ["-std=c++14"],
    }),
    includes = ["."],
    linkstatic = True,
    visibility = ["//visibility:public"],
)
