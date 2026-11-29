load("@rules_cc//cc:defs.bzl", "cc_test")
load("//tools/build_defs:cpp_flags.bzl", "CPP_STD")

package(default_visibility = ["//visibility:public"])

exports_files(glob([
    "*.cpp",
    "*.h",
    "backends/*",
]))

cc_test(
    name = "video_encoder_test",
    srcs = ["video_encoder_test.cpp"],
    copts = CPP_STD,
    includes = [".."],
    deps = [
        "//source/tests_util:mock_host_api",
        "//source/tests_util:resolve_codecs_kit_test_lib",
        "//source/wrapper",
        "@ffmpeg",
        "@googletest//:gtest",
        "@googletest//:gtest_main",
    ],
)
