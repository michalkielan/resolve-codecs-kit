load("@bazel_tools//tools/build_defs/repo:http.bzl", "http_archive")
load("@rules_cc//cc:cc_import.bzl", "cc_import")
load("@rules_cc//cc:defs.bzl", "cc_binary", "cc_library", "cc_shared_library", "cc_test")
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
GEN_DVCP_BUNDLE_LINUX = """
set -e
TMP=$$(mktemp -d)
BUNDLE=$$TMP/resolve_codecs_kit.dvcp.bundle/Contents/Linux-x86-64
OUT=$$(pwd)/$@

mkdir -p $$BUNDLE
cp -L $(location :resolve_codecs_kit) $$BUNDLE/resolve_codecs_kit.dvcp
chmod 755 $$BUNDLE/resolve_codecs_kit.dvcp

for f in $(locations @ffmpeg//:runtime_libs); do
case $$f in
    *.so|*.so.*)
        cp -Lf $$f $$BUNDLE/
        ;;
    esac
done

cd $$BUNDLE
chmod 755 *.so* 2>/dev/null || true
for versioned in *.so.[0-9]*; do
    [ -f "$$versioned" ] || continue
    base=$$(echo "$$versioned" | sed 's/\\.so\\.[0-9].*/\\.so/')
    ln -sf "$$versioned" "$$base"
done

patchelf --set-rpath '$$ORIGIN' $$BUNDLE/resolve_codecs_kit.dvcp
tar -czf $$OUT -C $$TMP resolve_codecs_kit.dvcp.bundle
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
tar -czf $@ -C $$TMP resolve_codecs_kit.dvcp.bundle
"""

GEN_DVCP_BUNDLE_WINDOWS = """
mkdir bundle
mkdir bundle/resolve_codecs_kit.dvcp.bundle
mkdir bundle/resolve_codecs_kit.dvcp.bundle/Contents
mkdir bundle/resolve_codecs_kit.dvcp.bundle/Contents/Win64
copy $(location :resolve_codecs_kit) bundle/resolve_codecs_kit.dvcp.bundle/Contents/Win64/resolve_codecs_kit.dvcp
tar -czf $@ -C bundle resolve_codecs_kit.dvcp.bundle
"""

cc_library(
    name = "resolve_codecs_kit_lib",
    srcs = [
        "audio_encoder.cpp",
        "audio_encoder.h",
        "audio_encoders_registry.h",
        "av_util.cpp",
        "av_util.h",
        "encoder_info.h",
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
        "video_encoders_registry.h",
    ] + select({
        "@platforms//os:linux": [
            "vaapi_encoder_backend.cpp",
            "vaapi_encoder_backend.h",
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
    includes = ["include"],
    visibility = ["//visibility:public"],
    deps = [
        "//common",
        "//logger",
        "//wrapper",
        "@ffmpeg",
        "@scope_guard",
    ],
)

cc_shared_library(
    name = "resolve_codecs_kit",
    # TODO: Rename here instead of genrule script
    #shared_lib_name = "resolve_codecs_kit.dvcp",
    user_link_flags = select({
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
        "//conditions:default": [],
    }),
    visibility = ["//visibility:public"],
    deps = [":resolve_codecs_kit_lib"],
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

cc_test(
    name = "audio_encoder_test",
    srcs = ["audio_encoder_test.cpp"],
    copts = CPP_STD,
    deps = [
        ":mock_host_api",
        ":resolve_codecs_kit_lib",
        "//wrapper",
        "@ffmpeg",
        "@googletest//:gtest",
        "@googletest//:gtest_main",
    ],
)

genrule(
    name = "resolve_codecs_kit_dvcp_bundle",
    srcs = [
        ":resolve_codecs_kit",
        "scripts/gen_dvcp_bundle/macos/fix_dylibs.sh",
        "@ffmpeg//:runtime_libs",
    ],
    outs = ["resolve_codecs_kit.dvcp.bundle.tar.gz"],
    cmd = select({
        "@platforms//os:linux": GEN_DVCP_BUNDLE_LINUX,
        "@platforms//os:macos": GEN_DVCP_BUNDLE_MACOS,
        "@platforms//os:windows": GEN_DVCP_BUNDLE_WINDOWS,
    }),
    visibility = ["//visibility:public"],
)
