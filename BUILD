load("@rules_cc//cc:defs.bzl", "cc_binary", "cc_library")
load("@rules_cc//cc:cc_import.bzl", "cc_import")

package(default_visibility = ["//visibility:public"])

cc_binary(
    name = "x264_encoder_plugin_shared",
    srcs = [
        "plugin.cpp",
        "plugin.h",
        "x264_encoder.cpp",
        "x264_encoder.h",
        "dummy_container.cpp",
        "dummy_container.h",
        "audio_encoder.cpp",
        "audio_encoder.h",
        "include/IOPluginDefs.h",
        "include/IOPluginProps.h",
    ],
    includes = ["include"],
    copts = select({
        "@platforms//os:linux": [
            "-std=c++14",
            "-fPIC",
            "-isystem external/x264/include",
            "-Wno-unused-variable",
            "-Wno-unused-but-set-variable",
            "-Wno-multichar",
            "-Wno-sign-compare",
        ],
        "@platforms//os:macos": [
            "-std=c++14",
            "-fPIC",
            "-isystem external/x264/include",
            "-Wno-unused-variable",
            "-Wno-unused-but-set-variable",
            "-Wno-multichar",
            "-Wno-sign-compare",
        ],
        "@platforms//os:windows": [
            "/std:c++14",
            "/EHsc",
            "/I external/x264/include",
            "/EHsc", "/wd4101"
        ],
        "//conditions:default": ["-std=c++14"],
    }),
    linkopts = select({
        "@platforms//os:linux": [
            "-shared",
            "-Wl,-rpath,$$ORIGIN",
            "-Wl,-z,origin",
            "-lpthread",
            #"-stdlib=libc++",
            "-lz",
        ],
        "@platforms//os:macos": [
            "-dynamiclib",
            "-lz",
        ],
        "//conditions:default": [],
    }),
    linkshared = True,
    deps = [
        "//wrapper",
    ],
    visibility = ["//visibility:public"],
)

genrule(
    name = "x264_encoder_plugin",
    srcs = [":x264_encoder_plugin_shared"],
    outs = ["x264_encoder_plugin.dvcp"],
    cmd = "cp $< $@",
    visibility = ["//visibility:public"],
)

