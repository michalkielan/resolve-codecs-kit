load("@rules_foreign_cc//foreign_cc:defs.bzl", "cmake")

filegroup(
    name = "srcs",
    srcs = glob(["**"]),
    visibility = ["//visibility:public"],
)

cmake(
    name = "x265",
    cache_entries = select({
        "@platforms//os:windows": {
            "CMAKE_POSITION_INDEPENDENT_CODE": "ON",
            "ENABLE_ASSEMBLY": "OFF",
            "ENABLE_CLI": "OFF",
            "ENABLE_LIBNUMA": "OFF",
            "ENABLE_SHARED": "ON",
        },
        "//conditions:default": {
            "CMAKE_POSITION_INDEPENDENT_CODE": "ON",
            "ENABLE_ASSEMBLY": "OFF",
            "ENABLE_CLI": "OFF",
            "ENABLE_LIBNUMA": "OFF",
            "ENABLE_SHARED": "OFF",
        },
    }),
    lib_source = ":srcs",
    out_interface_libs = select({
        "@platforms//os:windows": ["x265.lib"],
        "//conditions:default": [],
    }),
    out_shared_libs = select({
        "@platforms//os:windows": ["libx265.dll"],
        "//conditions:default": [],
    }),
    out_static_libs = select({
        "@platforms//os:windows": [],
        "//conditions:default": ["libx265.a"],
    }),
    postfix_script = select({
        "@platforms//os:windows": """
cp "$$INSTALLDIR/lib/libx265.lib" "$$INSTALLDIR/lib/x265.lib"
""",
        "//conditions:default": "",
    }),
    visibility = ["//visibility:public"],
    working_directory = "source",
)
