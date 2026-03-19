load("@bazel_tools//tools/build_defs/repo:http.bzl", "http_archive")
load("@rules_cc//cc:cc_import.bzl", "cc_import")
load("@rules_cc//cc:defs.bzl", "cc_binary", "cc_library", "cc_test")

package(default_visibility = ["//visibility:public"])

CPP_STD_VERSION = "-std=c++23"
GEN_DVCP_BUNDLE_LINUX = """
set -e
TMP=$$(mktemp -d)

mkdir -p $$TMP/resolve_codecs_kit.dvcp.bundle/Contents/Linux-x86-64
cp $(location :resolve_codecs_kit) \
   $$TMP/resolve_codecs_kit.dvcp.bundle/Contents/Linux-x86-64/resolve_codecs_kit.dvcp

for f in $(locations @ffmpeg//:runtime_libs); do
case $$f in
    *.so|*.so.*)
        # copy real .so to bundle directory
        cp $$f $$TMP/resolve_codecs_kit.dvcp.bundle/Contents/Linux-x86-64/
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

GEN_DVCP_BUNDLE_MACOS = """
set -e
TMP=$$(mktemp -d)

mkdir -p $$TMP/resolve_codecs_kit.dvcp.bundle/Contents/MacOS
cp $(location :resolve_codecs_kit) \
   $$TMP/resolve_codecs_kit.dvcp.bundle/Contents/MacOS/resolve_codecs_kit.dvcp

chmod 755 $$TMP/resolve_codecs_kit.dvcp.bundle/Contents/MacOS/resolve_codecs_kit.dvcp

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

cc_binary(
    name = "resolve_codecs_kit",
    srcs = [
        "audio_encoder.cpp",
        "audio_encoder.h",
        "audio_encoders_registry.h",
        "audio_encoder_info.h",
        "dummy_container.cpp",
        "dummy_container.h",
        "include/IOPluginDefs.h",
        "include/IOPluginProps.h",
        "plugin.cpp",
        "plugin.h",
        "ring_buffer.h",
        "ring_buffer.cpp",
        "ui_audio_settings_controller.h",
        "ui_audio_settings_controller.cpp",
        "x264_encoder.cpp",
        "x264_encoder.h",
    ],
    copts = select({
        "@platforms//os:linux": [
            CPP_STD_VERSION,
            "-fPIC",
            "-Wno-unused-variable",
            "-Wno-unused-but-set-variable",
            "-Wno-multichar",
            "-Wno-sign-compare",
        ],
        "@platforms//os:macos": [
            CPP_STD_VERSION,
            "-fPIC",
            "-Wno-unused-variable",
            "-Wno-unused-but-set-variable",
            "-Wno-multichar",
            "-Wno-sign-compare",
        ],
        "@platforms//os:windows": [
            "/std:c++23",
            "/EHsc",
            "/EHsc",
            "/wd4101",
        ],
        "//conditions:default": [CPP_STD_VERSION,],
    }),
    includes = ["include"],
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
        "//conditions:default": [],
    }),
    linkstatic = False,
    visibility = ["//visibility:public"],
    deps = [
        "//common",
        "//wrapper",
        "@ffmpeg",
    ],
)

cc_test(
    name = "audio_encoder_test",
    srcs = ["audio_encoder_test.cpp"],
    deps = [
        ":resolve_codecs_kit",
        "//wrapper",
        "@googletest//:gtest",
        "@googletest//:gtest_main",
    ],
    copts = [CPP_STD_VERSION],
)

genrule(
    name = "resolve_codecs_kit_dvcp_bundle",
    srcs = [
        ":resolve_codecs_kit",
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
