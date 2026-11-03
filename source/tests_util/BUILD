load("@rules_cc//cc:defs.bzl", "cc_library")
load("//tools/build_defs:cpp_flags.bzl", "CPP_STD")

package(default_visibility = ["//visibility:public"])

COMMON_COPTS = [
    "-fPIC",
    "-Wno-unused-variable",
    "-Wno-unused-but-set-variable",
    "-Wno-multichar",
    "-Wno-sign-compare",
]

cc_library(
    name = "host_mock_api",
    testonly = True,
    srcs = ["mock_host_api.cpp"],
    hdrs = ["mock_host_api.h"],
    includes = [".."],
    deps = [
        "//source/wrapper",
        "@googletest//:gtest",
    ],
)

alias(
    name = "mock_host_api",
    actual = ":host_mock_api",
)

cc_library(
    name = "resolve_codecs_kit_test_lib",
    srcs = [
        "//:source/avutil/av_util.cpp",
        "//:source/avutil/av_util.h",
        "//:source/codecs/audio/aac.h",
        "//:source/codecs/audio/fdk_aac.h",
        "//:source/encoder/encoder_info.h",
        "//:source/plugin/plugin_utils.cpp",
        "//:source/plugin/plugin_utils.h",
        "//:source/plugin/scoped_buffer_lock.cpp",
        "//:source/plugin/scoped_buffer_lock.h",
        "//:source/ui/audio_settings_controller.cpp",
        "//:source/ui/audio_settings_controller.h",
        "//:source/ui/encoder_parameter.h",
        "//source/audio:audio_encoder.cpp",
        "//source/audio:audio_encoder.h",
        "//source/audio:pcm_frame_buffer.cpp",
        "//source/audio:pcm_frame_buffer.h",
    ] + select({
        "@platforms//os:macos": [
            "//:source/codecs/audio/macos/aac_at.h",
        ],
        "//conditions:default": [],
    }),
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
    includes = [".."],
    deps = [
        "//source/common",
        "//source/logger",
        "//source/wrapper",
        "@ffmpeg",
    ],
)

alias(
    name = "resolve_codecs_kit_lib",
    actual = ":resolve_codecs_kit_test_lib",
)
