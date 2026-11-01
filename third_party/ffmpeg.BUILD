load("@rules_foreign_cc//foreign_cc:defs.bzl", "configure_make_variant")

filegroup(
    name = "sources",
    srcs = glob(["**/*"]),
)

configure_make_variant(
    name = "ffmpeg",
    configure_in_place = True,
    configure_options = [
        "--disable-autodetect",
        "--disable-debug",
        "--disable-doc",
        "--disable-programs",
        "--disable-static",
        "--enable-gpl",
        "--enable-libfdk-aac",
        "--enable-libopus",
        "--enable-libx264",
        "--enable-libx265",
        "--enable-nonfree",
        "--enable-pic",
        "--enable-shared",
    ] + select({
        "@platforms//os:macos": [
            "--enable-audiotoolbox",
            "--enable-encoder=aac_at",
            "--enable-encoder=h264_videotoolbox",
            "--enable-encoder=hevc_videotoolbox",
            "--enable-videotoolbox",
        ],
        "@platforms//os:linux": [
            "--enable-encoder=av1_vaapi",
            "--enable-encoder=h264_vaapi",
            "--enable-encoder=hevc_nvenc",
            "--enable-encoder=hevc_vaapi",
            "--enable-ffnvcodec",
            "--enable-libdrm",
            "--enable-nvenc",
            "--enable-vaapi",
        ],
        "@platforms//os:windows": [
            "--arch=x86_64",
            "--disable-avdevice",
            "--enable-encoder=h264_nvenc",
            "--enable-encoder=hevc_nvenc",
            "--enable-ffnvcodec",
            "--enable-nvenc",
            "--target-os=win64",
            "--toolchain=msvc",
        ],
        "//conditions:default": [],
    }),
    env = select({
        "@platforms//os:macos": {
            # PKG_CONFIG_PATH tells pkg-config where to find .pc files for dependencies
            # built by Bazel. $$EXT_BUILD_DEPS$$ is a rules_foreign_cc placeholder that
            # expands to the directory containing all built dependencies.
            "PKG_CONFIG_PATH": "$$EXT_BUILD_DEPS$$/x264/lib/pkgconfig:$$EXT_BUILD_DEPS$$/x265/lib/pkgconfig:$$EXT_BUILD_DEPS$$/fdk_aac/lib/pkgconfig:$$EXT_BUILD_DEPS$$/opus/lib/pkgconfig",
            # On macOS, Bazel's sandbox only includes /bin:/usr/bin:/usr/local/bin by
            # default. Homebrew installs pkg-config to /opt/homebrew/bin, need  to be
            # explicitly added to PATH.
            # TODO: replace with a hermetic pkg-config built from source via use_repo_rule
            # to remove the dependency on the host machine having pkg-config installed.
            "PATH": "/opt/homebrew/bin:/usr/local/bin:/usr/bin:/bin",
        },
        "@platforms//os:windows": {
            # rules_foreign_cc assigns this PATH inside the MSYS2 shell, so it
            # must use MSYS2's POSIX path format rather than Windows separators.
            # Preserve the MSVC/Windows SDK tools and add the host NASM install.
            "PATH": "/c/Program Files/NASM:$$PATH",
        },
        "//conditions:default": {},
    }),
    lib_source = ":sources",
    out_interface_libs = select({
        "@platforms//os:windows": [
            "avcodec.lib",
            "avformat.lib",
            "avutil.lib",
            "swresample.lib",
            "swscale.lib",
        ],
        "//conditions:default": [],
    }),
    out_shared_libs = select({
        "@platforms//os:macos": [
            "libavcodec.63.dylib",
            "libavcodec.dylib",
            "libavformat.63.dylib",
            "libavformat.dylib",
            "libavutil.61.dylib",
            "libavutil.dylib",
            "libswresample.7.dylib",
            "libswresample.dylib",
            "libswscale.10.dylib",
            "libswscale.dylib",
        ],
        "@platforms//os:linux": [
            "libavcodec.so",
            "libavcodec.so.63",
            "libavformat.so",
            "libavformat.so.63",
            "libavutil.so",
            "libavutil.so.61",
            "libswresample.so",
            "libswresample.so.7",
            "libswscale.so",
            "libswscale.so.10",
        ],
        "@platforms//os:windows": [
            "avcodec-63.dll",
            "avformat-63.dll",
            "avutil-61.dll",
            "swresample-7.dll",
            "swscale-10.dll",
        ],
    }),
    postfix_script = """
        mkdir -p $$INSTALLDIR/lib
        cp $$INSTALLDIR/bin/*.lib $$INSTALLDIR/lib/ 2>/dev/null || true
        for lib in $$INSTALLDIR/lib/*.dylib; do
            install_name_tool -id @rpath/$$(basename $$lib) $$lib 2>/dev/null || true
            for dep in $$(otool -L $$lib | awk 'NR>1 {print $$1}' | grep 'ffmpeg'); do
                newname=@rpath/$$(basename $$dep)
                install_name_tool -change $$dep $$newname $$lib 2>/dev/null || true
            done
        done
    """,
    toolchain = "@rules_foreign_cc//toolchains:preinstalled_make_toolchain",
    visibility = ["//visibility:public"],
    deps = select({
        "@platforms//os:macos": [
            "@fdk_aac",
            "@opus",
            "@x264",
            "@x265",
        ],
        "@platforms//os:linux": [
            "@fdk_aac",
            "@nv_codec_headers",
            "@opus",
            "@x264",
            "@x265",
        ],
        "@platforms//os:windows": [
            "@fdk_aac",
            "@nv_codec_headers",
            "@opus",
            "@x264",
            "@x265",
        ],
        "//conditions:default": [],
    }),
)

filegroup(
    name = "runtime_libs",
    srcs = [":ffmpeg"] + select({
        "@platforms//os:windows": [
            "@fdk_aac",
            "@x265",
        ],
        "//conditions:default": [],
    }),
    visibility = ["//visibility:public"],
)
