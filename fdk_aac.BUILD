load("@rules_foreign_cc//foreign_cc:defs.bzl", "cmake")

filegroup(
    name = "srcs",
    srcs = glob(["**"]),
    visibility = ["//visibility:public"],
)

cmake(
    name = "fdk_aac",
    cache_entries = select({
        "@platforms//os:windows": {
            "BUILD_SHARED_LIBS": "ON",
            "CMAKE_POSITION_INDEPENDENT_CODE": "ON",
        },
        "//conditions:default": {
            "BUILD_SHARED_LIBS": "OFF",
            "CMAKE_POSITION_INDEPENDENT_CODE": "ON",
        },
    }),
    lib_source = ":srcs",
    out_interface_libs = select({
        "@platforms//os:windows": ["fdk-aac.lib"],
        "//conditions:default": [],
    }),
    out_shared_libs = select({
        "@platforms//os:windows": ["fdk-aac.dll"],
        "//conditions:default": [],
    }),
    out_static_libs = select({
        "@platforms//os:windows": [],
        "//conditions:default": ["libfdk-aac.a"],
    }),
    visibility = ["//visibility:public"],
)
