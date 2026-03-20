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
    ] + select({
    "@platforms//os:macos": [
        "--enable-audiotoolbox",
        "--enable-encoder=aac_at",
    ],
    "//conditions:default": [],
}),
    env = select({
        "@platforms//os:macos": {
            # PKG_CONFIG_PATH tells pkg-config where to find .pc files for dependencies
            # built by Bazel. $$EXT_BUILD_DEPS$$ is a rules_foreign_cc placeholder that
            # expands to the directory containing all built dependencies.
            "PKG_CONFIG_PATH": "$$EXT_BUILD_DEPS$$/x264/lib/pkgconfig:$$EXT_BUILD_DEPS$$/fdk_aac/lib/pkgconfig",
            # On macOS, Bazel's sandbox only includes /bin:/usr/bin:/usr/local/bin by
            # default. Homebrew installs pkg-config to /opt/homebrew/bin, need  to be
            # explicitly added to PATH.
            # TODO: replace with a hermetic pkg-config built from source via use_repo_rule
            # to remove the dependency on the host machine having pkg-config installed.
            "PATH": "/opt/homebrew/bin:/usr/local/bin:/usr/bin:/bin",
        },
        "//conditions:default": {},
    }),
    out_shared_libs = select({
        "@platforms//os:macos": [
            "libavcodec.dylib",
            "libavformat.dylib",
            "libavutil.dylib",
            "libswresample.dylib",
            "libswscale.dylib",
        ],
        "@platforms//os:linux": [
            "libavcodec.so",
            "libavformat.so",
            "libavutil.so",
            "libswresample.so",
            "libswscale.so",
        ],
    }),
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
