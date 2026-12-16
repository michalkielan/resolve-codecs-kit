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
    name = "mock_host_api",
    testonly = True,
    srcs = ["mock_host_api.cpp"],
    hdrs = ["mock_host_api.h"],
    includes = [".."],
    deps = [
        "//source/common",
        "//source/wrapper",
        "@googletest//:gtest",
    ],
)

cc_library(
    name = "resolve_codecs_kit_test_lib",
    srcs = [
        "//:source/avutil/av_util.cpp",
        "//:source/avutil/av_util.h",
        "//:source/codecs_info/audio/aac.h",
        "//:source/codecs_info/audio/fdk_aac.h",
        "//:source/encoder/encoder_info.h",
        "//:source/plugin/plugin_utils.cpp",
        "//:source/plugin/plugin_utils.h",
        "//:source/plugin/scoped_buffer_lock.cpp",
        "//:source/plugin/scoped_buffer_lock.h",
        "//:source/ui/audio_settings_controller.cpp",
        "//:source/ui/audio_settings_controller.h",
        "//:source/ui/encoder_parameter.h",
        "//:source/ui/video_settings_controller.cpp",
        "//:source/ui/video_settings_controller.h",
        "//source/audio:audio_encoder.cpp",
        "//source/audio:audio_encoder.h",
        "//source/audio:pcm_frame_buffer.cpp",
        "//source/audio:pcm_frame_buffer.h",
        "//source/video:backends/sw_encoder_backend.cpp",
        "//source/video:backends/sw_encoder_backend.h",
        "//source/video:video_encoder.cpp",
        "//source/video:video_encoder.h",
        "//source/video:video_encoder_backend.h",
        "//source/video:video_encoder_backend_factory.cpp",
        "//source/video:video_encoder_backend_factory.h",
    ] + select({
        "@platforms//os:linux": [
            "//source/video:backends/amf_encoder_backend.cpp",
            "//source/video:backends/amf_encoder_backend.h",
            "//source/video:backends/vaapi_encoder_backend.cpp",
            "//source/video:backends/vaapi_encoder_backend.h",
        ],
        "@platforms//os:macos": [
            "//:source/codecs_info/audio/macos/aac_at.h",
            "//source/video:backends/vt_encoder_backend.cpp",
            "//source/video:backends/vt_encoder_backend.h",
        ],
        "//conditions:default": [],
    }) + select({
        "@platforms//os:linux": [
            "//source/video:backends/nvenc_encoder_backend.cpp",
            "//source/video:backends/nvenc_encoder_backend.h",
        ],
        "@platforms//os:windows": [
            "//source/video:backends/nvenc_encoder_backend.cpp",
            "//source/video:backends/nvenc_encoder_backend.h",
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
