load("@rules_cc//cc:defs.bzl", "cc_binary", "cc_library", "cc_test")
load("//tools/build_defs:cpp_flags.bzl", "CPP_STD")

package(default_visibility = ["//visibility:public"])

COMMON_COPTS = [
    "-fPIC",
    "-Wno-unused-variable",
    "-Wno-unused-but-set-variable",
    "-Wno-multichar",
    "-Wno-sign-compare",
]

# Script that packages the Linux plugin bundle.
# Copies the plugin library and ffmpeg shared libraries into the bundle
# directory structure expected by DaVinci Resolve, creates SONAME symlinks
# for versioned .so files, and produces a .tar.gz archive.
GEN_DVCP_BUNDLE_LINUX = """\r
set -e\r
TMP=$$(mktemp -d)\r
\r
mkdir -p $$TMP/resolve_codecs_kit.dvcp.bundle/Contents/Linux-x86-64\r
cp $(location :resolve_codecs_kit) \\\r
   $$TMP/resolve_codecs_kit.dvcp.bundle/Contents/Linux-x86-64/resolve_codecs_kit.dvcp\r
\r
for f in $(locations @ffmpeg//:runtime_libs); do\r
case $$f in\r
    *.so|*.so.*)\r
        # copy real .so to bundle directory\r
        cp -Lf $$f $$TMP/resolve_codecs_kit.dvcp.bundle/Contents/Linux-x86-64/\r
        # create local symlink ex. libavcodec.so -> libavcodec.so.61\r
        if [[ $$f == *.so ]]; then\r
            BASENAME=$$(basename $$f)\r
            SONAME=$$(readelf -d $$f | awk '/SONAME/ {print $$5}' | tr -d '[]')\r
            if [ -n "$$SONAME" ]; then\r
                ln -sf $$BASENAME $$TMP/resolve_codecs_kit.dvcp.bundle/Contents/Linux-x86-64/$$SONAME\r
            fi\r
        fi\r
        ;;\r
    esac\r
done\r
chmod 755 $$TMP/resolve_codecs_kit.dvcp.bundle/Contents/Linux-x86-64/resolve_codecs_kit.dvcp\r
\r
tar -czf $@ -C $$TMP resolve_codecs_kit.dvcp.bundle\r
"""

# Script that fixes dynamic library references in the macOS plugin bundle.
# On macOS, dylibs built by Bazel contain absolute sandbox paths as their
# install names and dependency references. These paths are ephemeral and
# disappear after the build. This script rewrites all references to use
# @loader_path-relative paths so the bundle is self-contained and portable.
GEN_DVCP_BUNDLE_MACOS = """
set -e
TMP=$$(mktemp -d)
BUNDLE=$$TMP/resolve_codecs_kit.dvcp.bundle/Contents/MacOS
PLUGIN=$$BUNDLE/resolve_codecs_kit.dvcp

mkdir -p $$BUNDLE
cp $(location :resolve_codecs_kit) $$PLUGIN

for f in $(locations @ffmpeg//:runtime_libs); do
case $$f in
    *.dylib) cp $$f $$BUNDLE/ ;;
    esac
done

bash $(location scripts/gen_dvcp_bundle/macos/fix_dylibs.sh) $$BUNDLE

chmod 755 $$PLUGIN
OUT="$$(pwd)/$@"
cd $$TMP
zip -qr "$$OUT" resolve_codecs_kit.dvcp.bundle
"""

GEN_DVCP_BUNDLE_WINDOWS = """
set -e
BUNDLE=bundle/resolve_codecs_kit.dvcp.bundle/Contents/Win64
mkdir -p $$BUNDLE
cp $(location :resolve_codecs_kit) $$BUNDLE/resolve_codecs_kit.dvcp
for f in $(locations @ffmpeg//:runtime_libs); do
    case $$f in
        *.dll) cp $$f $$BUNDLE/ ;;
    esac
done
powershell -NoProfile -Command "Compress-Archive -Path 'bundle\\resolve_codecs_kit.dvcp.bundle' -DestinationPath '$@' -Force"
"""

cc_binary(
    name = "resolve_codecs_kit",
    srcs = [
        "audio_encoder.cpp",
        "audio_encoder.h",
        "av_util.cpp",
        "av_util.h",
        "codecs/audio/aac.h",
        "codecs/audio/fdk_aac.h",
        "codecs/video/x264.h",
        "encoder_info.h",
        "encoder_registry.h",
        "nvenc_encoder_backend.cpp",
        "nvenc_encoder_backend.h",
        "pcm_frame_buffer.cpp",
        "pcm_frame_buffer.h",
        "plugin.cpp",
        "plugin.h",
        "plugin_utils.cpp",
        "plugin_utils.h",
        "scoped_buffer_lock.cpp",
        "scoped_buffer_lock.h",
        "sw_encoder_backend.cpp",
        "sw_encoder_backend.h",
        "ui_audio_settings_controller.cpp",
        "ui_audio_settings_controller.h",
        "ui_video_settings_controller.cpp",
        "ui_video_settings_controller.h",
        "video_encoder.cpp",
        "video_encoder.h",
        "video_encoder_backend.h",
        "video_encoder_backend_factory.cpp",
        "video_encoder_backend_factory.h",
    ] + select({
        "@platforms//os:linux": [
            "codecs/video/linux/h264_vaapi.h",
            "codecs/video/linux/hevc_vaapi.h",
            "vaapi_encoder_backend.cpp",
            "vaapi_encoder_backend.h",
        ],
        "@platforms//os:macos": [
            "codecs/audio/macos/aac_at.h",
            "codecs/video/macos/h264_video_toolbox.h",
            "codecs/video/macos/hevc_video_toolbox.h",
            "vt_encoder_backend.cpp",
            "vt_encoder_backend.h",
        ],
        "//conditions:default": [],
    }) + select({
        "@platforms//cpu:x86_64": [
            "codecs/video/x86_64/h264_nvenc.h",
            "codecs/video/x86_64/h265_nvenc10_bit.h",
            "codecs/video/x86_64/h265_nvenc8_bit.h",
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
    linkopts = select({
        "@platforms//os:linux": [
            "-shared",
            "-Wl,-rpath,$$ORIGIN",
            "-Wl,-Bsymbolic",
            "-Wl,-z,origin",
            "-lpthread",
            "-lz",
        ],
        "@platforms//os:macos": [
            "-dynamiclib",
            "-lz",
        ],
        "@platforms//os:windows": [
            "/DLL",
        ],
        "//conditions:default": [],
    }),
    linkstatic = False,
    visibility = ["//visibility:public"],
    deps = [
        "//common",
        "//logger",
        "//wrapper",
        "@ffmpeg",
    ],
)

cc_library(
    name = "mock_host_api",
    testonly = True,
    srcs = ["mock_host_api.cpp"],
    hdrs = ["mock_host_api.h"],
    deps = [
        "//wrapper",
        "@googletest//:gtest",
    ],
)

# cc_test(
#     name = "audio_encoder_test",
#     srcs = ["audio_encoder_test.cpp"],
#     copts = CPP_STD,
#     deps = [
#         ":mock_host_api",
#         ":resolve_codecs_kit_lib",
#         "//wrapper",
#         "@ffmpeg",
#         "@googletest//:gtest",
#         "@googletest//:gtest_main",
#     ],
# )

config_setting(
    name = "linux_x86_64",
    constraint_values = [
        "@platforms//os:linux",
        "@platforms//cpu:x86_64",
    ],
)

config_setting(
    name = "macos_arm64",
    constraint_values = [
        "@platforms//os:macos",
        "@platforms//cpu:aarch64",
    ],
)

config_setting(
    name = "windows_x86_64",
    constraint_values = [
        "@platforms//os:windows",
        "@platforms//cpu:x86_64",
    ],
)

genrule(
    name = "resolve_codecs_kit_dvcp_bundle_linux_x86_64",
    srcs = [
        ":resolve_codecs_kit",
        "scripts/gen_dvcp_bundle/macos/fix_dylibs.sh",
        "@ffmpeg//:runtime_libs",
    ],
    outs = ["resolve_codecs_kit-linux-x86_64.tar.gz"],
    cmd = GEN_DVCP_BUNDLE_LINUX,
    target_compatible_with = [
        "@platforms//os:linux",
        "@platforms//cpu:x86_64",
    ],
    visibility = ["//visibility:public"],
)

genrule(
    name = "resolve_codecs_kit_dvcp_bundle_macos_arm64",
    srcs = [
        ":resolve_codecs_kit",
        "scripts/gen_dvcp_bundle/macos/fix_dylibs.sh",
        "@ffmpeg//:runtime_libs",
    ],
    outs = ["resolve_codecs_kit-macos-arm64.zip"],
    cmd = GEN_DVCP_BUNDLE_MACOS,
    target_compatible_with = [
        "@platforms//os:macos",
        "@platforms//cpu:aarch64",
    ],
    visibility = ["//visibility:public"],
)

genrule(
    name = "resolve_codecs_kit_dvcp_bundle_windows_x86_64",
    srcs = [
        ":resolve_codecs_kit",
        "scripts/gen_dvcp_bundle/macos/fix_dylibs.sh",
        "@ffmpeg//:runtime_libs",
    ],
    outs = ["resolve_codecs_kit-windows-x86_64.zip"],
    cmd = GEN_DVCP_BUNDLE_WINDOWS,
    target_compatible_with = [
        "@platforms//os:windows",
        "@platforms//cpu:x86_64",
    ],
    visibility = ["//visibility:public"],
)

alias(
    name = "resolve_codecs_kit_dvcp_bundle",
    actual = select({
        ":linux_x86_64": ":resolve_codecs_kit_dvcp_bundle_linux_x86_64",
        ":macos_arm64": ":resolve_codecs_kit_dvcp_bundle_macos_arm64",
        ":windows_x86_64": ":resolve_codecs_kit_dvcp_bundle_windows_x86_64",
    }),
    visibility = ["//visibility:public"],
)
