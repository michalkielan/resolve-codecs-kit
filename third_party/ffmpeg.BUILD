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
        "--enable-libopus",
        "--enable-libx264",
        "--enable-libx265",
        "--enable-pic",
        "--enable-shared",
        "--enable-version3",
    ] + select({
        "@//:enable_gpl": [],
        "//conditions:default": [
            "--enable-libfdk-aac",
            "--enable-nonfree",
        ],
    }) + select({
        "@platforms//os:macos": [
            "--enable-audiotoolbox",
            "--enable-encoder=aac_at",
            "--enable-encoder=h264_videotoolbox",
            "--enable-encoder=hevc_videotoolbox",
            "--enable-videotoolbox",
        ],
        "@platforms//os:linux": [
            "--enable-amf",
            "--enable-encoder=av1_vaapi",
            "--enable-encoder=h264_amf",
            "--enable-encoder=h264_vaapi",
            "--enable-encoder=hevc_amf",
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
            "PKG_CONFIG_PATH": "$$EXT_BUILD_DEPS$$/" + ":$$EXT_BUILD_DEPS$$/".join([
                "x264/lib/pkgconfig",
                "x265/lib/pkgconfig",
                "fdk_aac/lib/pkgconfig",
                "opus/lib/pkgconfig",
            ]),
        },
        "@platforms//os:linux": {
            "PKG_CONFIG_PATH": "$$EXT_BUILD_DEPS$$/" + ":$$EXT_BUILD_DEPS$$/".join([
                "x264/lib/pkgconfig",
                "x265/lib/pkgconfig",
                "fdk_aac/lib/pkgconfig",
                "opus/lib/pkgconfig",
                "nv_codec_headers/lib/pkgconfig",
                "libdrm/lib/pkgconfig",
                "libva/lib/pkgconfig",
            ]),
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
            # On non-macOS platforms the glob matches nothing and expands to
            # the literal pattern; skip it so otool/install_name_tool never run.
            [ -f "$$lib" ] || continue
            install_name_tool -id @rpath/$$(basename $$lib) $$lib 2>/dev/null || true
            for dep in $$(otool -L $$lib | awk 'NR>1 {print $$1}' | grep 'ffmpeg'); do
                newname=@rpath/$$(basename $$dep)
                install_name_tool -change $$dep $$newname $$lib 2>/dev/null || true
            done
        done
    """,
    toolchain = "@rules_foreign_cc//toolchains:preinstalled_make_toolchain",
    visibility = ["//visibility:public"],
    deps = [
        "@opus",
        "@x264",
        "@x265",
    ] + select({
        "@//:enable_gpl": [],
        "//conditions:default": ["@fdk_aac"],
    }) + select({
        "@platforms//os:linux": [
            "@amf_headers",
            "@libva",
            "@nv_codec_headers",
        ],
        "@platforms//os:windows": [
            "@nv_codec_headers",
        ],
        "//conditions:default": [],
    }),
)

filegroup(
    name = "runtime_libs",
    srcs = [":ffmpeg"] + select({
        "@platforms//os:linux": [
            "@libdrm",
            "@libva",
        ],
        "@platforms//os:windows": ["@x265"],
        "//conditions:default": [],
    }) + select({
        "@//:windows_enable_gpl": [],
        "@platforms//os:windows": ["@fdk_aac"],
        "//conditions:default": [],
    }),
    visibility = ["//visibility:public"],
)
