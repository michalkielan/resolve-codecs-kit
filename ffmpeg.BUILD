# ffmpeg.BUILD
load("@rules_foreign_cc//foreign_cc:defs.bzl", "configure_make")

filegroup(
    name = "sources",
    srcs = glob(["**/*"]),
)

configure_make(
    name = "ffmpeg",
    lib_source = ":sources",
    configure_options = [
        "--disable-debug",
        "--disable-doc",
        "--enable-static",
        "--disable-shared",
        "--enable-libopus",
        "--enable-libfdk-aac",
        "--enable-lto",
        "--disable-autodetect",
        "--disable-programs",
    ],
    out_static_libs = [
        "libavcodec.a",
        "libavutil.a",
        "libswresample.a",
    ],
    deps = [
        "@fdk_aac//:fdk_aac",
        "@opus//:opus",
        "@x264//:x264",
    ],
    visibility = ["//visibility:public"],
)
