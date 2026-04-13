load("@rules_foreign_cc//foreign_cc:defs.bzl", "configure_make")

filegroup(
    name = "sources",
    srcs = glob(["**/*"]),
)

configure_make(
    name = "ffmpeg",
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
            "--enable-videotoolbox",
            "--enable-encoder=aac_at",
            "--enable-encoder=h264_videotoolbox",
            "--enable-encoder=hevc_videotoolbox",
        ],
        "@platforms//os:linux": [
            "--enable-encoder=av1_vaapi",
            "--enable-encoder=h264_vaapi",
            "--enable-encoder=hevc_vaapi",
            "--enable-libdrm",
            "--enable-vaapi",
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
    lib_source = ":sources",
    out_shared_libs = select({
        "@platforms//os:macos": [
            "libavcodec.dylib",
            "libavcodec.61.dylib",
            "libavformat.dylib",
            "libavformat.61.dylib",
            "libavutil.dylib",
            "libavutil.59.dylib",
            "libswresample.dylib",
            "libswresample.5.dylib",
            "libswscale.dylib",
            "libswscale.8.dylib",
        ],
        "@platforms//os:linux": [
            "libavcodec.so",
            "libavcodec.so.61",
            "libavformat.so",
            "libavformat.so.61",
            "libavutil.so",
            "libavutil.so.59",
            "libswresample.so",
            "libswresample.so.5",
            "libswscale.so",
            "libswscale.so.8",
        ],
        "@platforms//os:windows": [
            "avcodec-61.dll",
            "avformat-61.dll",
            "avutil-59.dll",
            "swresample-5.dll",
            "swscale-8.dll",
        ]
    }),
    #postfix_script = """
    #    find $$INSTALLDIR/lib -name '*.dylib' | while read lib; do
    #        install_name_tool -id @loader_path/$$(basename $$lib) $$lib
    #    done
    #""",
    postfix_script = """
        for lib in $$INSTALLDIR/lib/*.dylib; do
            install_name_tool -id @rpath/$$(basename $$lib) $$lib 2>/dev/null || true
            for dep in $$(otool -L $$lib | awk 'NR>1 {print $$1}' | grep 'ffmpeg'); do
                newname=@rpath/$$(basename $$dep)
                install_name_tool -change $$dep $$newname $$lib 2>/dev/null || true
            done
        done
    """,
    visibility = ["//visibility:public"],
    deps = [
        "@fdk_aac",
        #"@opus",
        "@x264",
    ],
)

filegroup(
    name = "runtime_libs",
    srcs = [":ffmpeg"],
    visibility = ["//visibility:public"],
)
