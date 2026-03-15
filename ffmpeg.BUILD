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
        "--enable-pic",
        "--disable-static",
        "--enable-shared",
        "--enable-nonfree",
        "--enable-libfdk-aac",
        "--enable-gpl",
        "--enable-libx264",
        "--disable-autodetect",
        "--disable-programs",
    ],
    out_shared_libs = [
        "libavcodec.so",
        "libavformat.so",
        "libavutil.so",
        "libswresample.so",
        "libswscale.so",
    ],
    args = [
        "-j16",
    ],
    deps = [
        "@fdk_aac",
        #"@opus",
        "@x264",
    ],
    visibility = ["//visibility:public"],
)

filegroup(
    name = "runtime_libs",
    srcs = [":ffmpeg"],
    visibility = ["//visibility:public"],
)
