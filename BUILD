load("@rules_cc//cc:defs.bzl", "cc_binary", "cc_library", "cc_test")
load("@rules_python//python:pip.bzl", "compile_pip_requirements")
load("//tools/build_defs:cpp_flags.bzl", "CPP_STD")

package(default_visibility = ["//visibility:public"])

COMMON_COPTS = [
    "-fPIC",
    "-Wno-unused-variable",
    "-Wno-unused-but-set-variable",
    "-Wno-multichar",
    "-Wno-sign-compare",
]

compile_pip_requirements(
    name = "requirements",
    src = "requirements.in",
    requirements_txt = "requirements.txt",
)

# Script that packages the Linux plugin bundle.
# Copies the plugin library and ffmpeg shared libraries into the bundle
# directory structure expected by DaVinci Resolve, creates SONAME symlinks
# for versioned .so files, and produces a .tar.gz archive.
GEN_DVCP_BUNDLE_LINUX = """
set -e
TMP=$$(mktemp -d)

mkdir -p $$TMP/resolve_codecs_kit.dvcp.bundle/Contents/Linux-x86-64
cp $(location :resolve_codecs_kit) \\
   $$TMP/resolve_codecs_kit.dvcp.bundle/Contents/Linux-x86-64/resolve_codecs_kit.dvcp

for f in $(locations @ffmpeg//:runtime_libs); do
case $$f in
    *.so|*.so.*)
        # copy real .so to bundle directory
        cp -Lf $$f $$TMP/resolve_codecs_kit.dvcp.bundle/Contents/Linux-x86-64/
        # create local symlink ex. libavcodec.so -> libavcodec.so.61
        if [[ $$f == *.so ]]; then
            BASENAME=$$(basename $$f)
            SONAME=$$(readelf -d $$f | awk '/SONAME/ {print $$5}' | tr -d '[]')
            if [ -n "$$SONAME" ]; then
                ln -sf $$BASENAME $$TMP/resolve_codecs_kit.dvcp.bundle/Contents/Linux-x86-64/$$SONAME
            fi
        fi
        ;;
    esac
done
chmod 755 $$TMP/resolve_codecs_kit.dvcp.bundle/Contents/Linux-x86-64/resolve_codecs_kit.dvcp

tar -czf $@ -C $$TMP resolve_codecs_kit.dvcp.bundle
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
        "source/audio/audio_encoder.cpp",
        "source/audio/audio_encoder.h",
        "source/audio/pcm_frame_buffer.cpp",
        "source/audio/pcm_frame_buffer.h",
        "source/avutil/av_util.cpp",
        "source/avutil/av_util.h",
        "source/codecs/audio/aac.h",
        "source/codecs/audio/fdk_aac.h",
        "source/codecs/audio/opus.h",
        "source/codecs/video/x264.h",
        "source/codecs/video/x265.h",
        "source/encoder/encoder_info.h",
        "source/encoder/encoder_registry.h",
        "source/plugin/plugin.cpp",
        "source/plugin/plugin.h",
        "source/plugin/plugin_utils.cpp",
        "source/plugin/plugin_utils.h",
        "source/plugin/scoped_buffer_lock.cpp",
        "source/plugin/scoped_buffer_lock.h",
        "source/ui/audio_settings_controller.cpp",
        "source/ui/audio_settings_controller.h",
        "source/ui/encoder_parameter.h",
        "source/ui/video_settings_controller.cpp",
        "source/ui/video_settings_controller.h",
        "source/video/backends/nvenc_encoder_backend.cpp",
        "source/video/backends/nvenc_encoder_backend.h",
        "source/video/backends/sw_encoder_backend.cpp",
        "source/video/backends/sw_encoder_backend.h",
        "source/video/video_encoder.cpp",
        "source/video/video_encoder.h",
        "source/video/video_encoder_backend.h",
        "source/video/video_encoder_backend_factory.cpp",
        "source/video/video_encoder_backend_factory.h",
    ] + select({
        "@platforms//os:linux": [
            "source/codecs/video/linux/h264_vaapi.h",
            "source/codecs/video/linux/hevc_vaapi.h",
            "source/video/backends/vaapi_encoder_backend.cpp",
            "source/video/backends/vaapi_encoder_backend.h",
        ],
        "@platforms//os:macos": [
            "source/codecs/audio/macos/aac_at.h",
            "source/codecs/video/macos/h264_video_toolbox.h",
            "source/codecs/video/macos/hevc_video_toolbox.h",
            "source/video/backends/vt_encoder_backend.cpp",
            "source/video/backends/vt_encoder_backend.h",
        ],
        "//conditions:default": [],
    }) + select({
        "@platforms//cpu:x86_64": [
            "source/codecs/video/x86_64/h264_nvenc.h",
            "source/codecs/video/x86_64/h265_nvenc10_bit.h",
            "source/codecs/video/x86_64/h265_nvenc8_bit.h",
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
    includes = ["source"],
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
        "//source/common",
        "//source/logger",
        "//source/wrapper",
        "@ffmpeg",
    ],
)

cc_library(
    name = "resolve_codecs_kit_lib",
    srcs = [
        "source/audio/audio_encoder.cpp",
        "source/audio/audio_encoder.h",
        "source/audio/pcm_frame_buffer.cpp",
        "source/audio/pcm_frame_buffer.h",
        "source/avutil/av_util.cpp",
        "source/avutil/av_util.h",
        "source/codecs/audio/aac.h",
        "source/codecs/audio/fdk_aac.h",
        "source/encoder/encoder_info.h",
        "source/plugin/plugin_utils.cpp",
        "source/plugin/plugin_utils.h",
        "source/plugin/scoped_buffer_lock.cpp",
        "source/plugin/scoped_buffer_lock.h",
        "source/ui/audio_settings_controller.cpp",
        "source/ui/audio_settings_controller.h",
        "source/ui/encoder_parameter.h",
    ] + select({
        "@platforms//os:macos": [
            "source/codecs/audio/macos/aac_at.h",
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
    includes = ["source"],
    deps = [
        "//source/common",
        "//source/logger",
        "//source/wrapper",
        "@ffmpeg",
    ],
)

cc_library(
    name = "mock_host_api",
    testonly = True,
    srcs = ["source/tests_util/mock_host_api.cpp"],
    hdrs = ["source/tests_util/mock_host_api.h"],
    includes = ["source"],
    deps = [
        "//source/wrapper",
        "@googletest//:gtest",
    ],
)

cc_test(
    name = "audio_encoder_test",
    srcs = ["source/audio/audio_encoder_test.cpp"],
    copts = CPP_STD,
    deps = [
        ":mock_host_api",
        ":resolve_codecs_kit_lib",
        "//source/wrapper",
        "@ffmpeg",
        "@googletest//:gtest",
        "@googletest//:gtest_main",
    ],
)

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
