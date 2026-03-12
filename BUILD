load("@bazel_tools//tools/build_defs/repo:http.bzl", "http_archive")
load("@rules_cc//cc:cc_import.bzl", "cc_import")
load("@rules_cc//cc:defs.bzl", "cc_binary", "cc_library")

package(default_visibility = ["//visibility:public"])

cc_binary(
    name = "resolve_codecs_kit",
    srcs = [
        "audio_encoder.cpp",
        "audio_encoder.h",
        "dummy_container.cpp",
        "dummy_container.h",
        "include/IOPluginDefs.h",
        "include/IOPluginProps.h",
        "plugin.cpp",
        "plugin.h",
        "x264_encoder.cpp",
        "x264_encoder.h",
    ],
    copts = select({
        "@platforms//os:linux": [
            "-std=c++14",
            "-fPIC",
            "-Wno-unused-variable",
            "-Wno-unused-but-set-variable",
            "-Wno-multichar",
            "-Wno-sign-compare",
        ],
        "@platforms//os:macos": [
            "-std=c++14",
            "-fPIC",
            "-Wno-unused-variable",
            "-Wno-unused-but-set-variable",
            "-Wno-multichar",
            "-Wno-sign-compare",
        ],
        "@platforms//os:windows": [
            "/std:c++14",
            "/EHsc",
            "/EHsc",
            "/wd4101",
        ],
        "//conditions:default": ["-std=c++14"],
    }),
    includes = ["include"],
    linkopts = select({
        "@platforms//os:linux": [
            "-shared",
            "-Wl,-rpath,$$ORIGIN",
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
    linkshared = True,
    visibility = ["//visibility:public"],
    deps = [
        "//wrapper",
        "@x264",
    ],
)

genrule(
    name = "resolve_codecs_kit_dvcp_bundle",
    srcs = [":resolve_codecs_kit"],
    outs = ["resolve_codecs_kit.dvcp.bundle.tar.gz"],
    cmd = select({
        "@platforms//os:linux": """
            set -e
            TMP=$$(mktemp -d)

            mkdir -p $$TMP/resolve_codecs_kit.dvcp.bundle/Contents/Linux-x86-64
            cp $(location :resolve_codecs_kit) \
               $$TMP/resolve_codecs_kit.dvcp.bundle/Contents/Linux-x86-64/resolve_codecs_kit.dvcp

            chmod 755 $$TMP/resolve_codecs_kit.dvcp.bundle/Contents/Linux-x86-64/resolve_codecs_kit.dvcp

            tar -czf $@ -C $$TMP resolve_codecs_kit.dvcp.bundle
        """,
        "@platforms//os:macos": """
            set -e
            TMP=$$(mktemp -d)

            mkdir -p $$TMP/resolve_codecs_kit.dvcp.bundle/Contents/MacOS
            cp $(location :resolve_codecs_kit) \
               $$TMP/resolve_codecs_kit.dvcp.bundle/Contents/MacOS/resolve_codecs_kit.dvcp

            chmod 755 $$TMP/resolve_codecs_kit.dvcp.bundle/Contents/MacOS/resolve_codecs_kit.dvcp

            tar -czf $@ -C $$TMP resolve_codecs_kit.dvcp.bundle
        """,
        "@platforms//os:windows": """
            mkdir bundle
            mkdir bundle/resolve_codecs_kit.dvcp.bundle
            mkdir bundle/resolve_codecs_kit.dvcp.bundle/Contents
            mkdir bundle/resolve_codecs_kit.dvcp.bundle/Contents/Win64
            copy $(location :resolve_codecs_kit) bundle/resolve_codecs_kit.dvcp.bundle/Contents/Win64/resolve_codecs_kit.dvcp
            tar -czf $@ -C bundle resolve_codecs_kit.dvcp.bundle
        """,
    }),
    visibility = ["//visibility:public"],
)
