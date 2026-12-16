load("@rules_cc//cc:defs.bzl", "cc_binary", "cc_library")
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

cc_binary(
    name = "resolve_codecs_kit",
    srcs = [
        "source/avutil/av_util.cpp",
        "source/avutil/av_util.h",
        "source/codecs_info/audio/aac.h",
        "source/codecs_info/audio/fdk_aac.h",
        "source/codecs_info/audio/opus.h",
        "source/codecs_info/video/x264.h",
        "source/codecs_info/video/x265.h",
        "source/container/container_info.h",
        "source/container/container_registry.h",
        "source/container/dummy_container.cpp",
        "source/container/dummy_container.h",
        "source/containers_info/dummy_container.h",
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
        "source/ui/plugin_version.cpp",
        "source/ui/plugin_version.h",
        "source/ui/video_settings_controller.cpp",
        "source/ui/video_settings_controller.h",
        "//source/audio:audio_encoder.cpp",
        "//source/audio:audio_encoder.h",
        "//source/audio:pcm_frame_buffer.cpp",
        "//source/audio:pcm_frame_buffer.h",
        "//source/video:backends/nvenc_encoder_backend.cpp",
        "//source/video:backends/nvenc_encoder_backend.h",
        "//source/video:backends/sw_encoder_backend.cpp",
        "//source/video:backends/sw_encoder_backend.h",
        "//source/video:video_encoder.cpp",
        "//source/video:video_encoder.h",
        "//source/video:video_encoder_backend.h",
        "//source/video:video_encoder_backend_factory.cpp",
        "//source/video:video_encoder_backend_factory.h",
    ] + select({
        "@platforms//os:linux": [
            "source/codecs_info/video/linux/h264_amf.h",
            "source/codecs_info/video/linux/h264_vaapi.h",
            "source/codecs_info/video/linux/hevc_amf.h",
            "source/codecs_info/video/linux/hevc_vaapi.h",
            "//source/video:backends/amf_encoder_backend.cpp",
            "//source/video:backends/amf_encoder_backend.h",
            "//source/video:backends/vaapi_encoder_backend.cpp",
            "//source/video:backends/vaapi_encoder_backend.h",
        ],
        "@platforms//os:macos": [
            "source/codecs_info/audio/macos/aac_at.h",
            "source/codecs_info/video/macos/h264_video_toolbox.h",
            "source/codecs_info/video/macos/hevc_video_toolbox.h",
            "//source/video:backends/vt_encoder_backend.cpp",
            "//source/video:backends/vt_encoder_backend.h",
        ],
        "//conditions:default": [],
    }) + select({
        "@platforms//cpu:x86_64": [
            "source/codecs_info/video/x86_64/h264_nvenc.h",
            "source/codecs_info/video/x86_64/h265_nvenc10_bit.h",
            "source/codecs_info/video/x86_64/h265_nvenc8_bit.h",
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
    defines = select({
        ":enable_gpl": ["ENABLE_GPL"],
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

exports_files(
    glob(["source/**"]),
    visibility = ["//visibility:public"],
)

config_setting(
    name = "enable_gpl",
    define_values = {
        "enable_gpl": "true",
    },
)

config_setting(
    name = "windows_enable_gpl",
    constraint_values = ["@platforms//os:windows"],
    define_values = {
        "enable_gpl": "true",
    },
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
        "scripts/gen_dvcp_bundle/linux/gen_dvcp_bundle.sh",
        "@ffmpeg//:runtime_libs",
    ],
    outs = ["resolve_codecs_kit-linux-x86_64.tar.gz"],
    cmd = "bash $(location scripts/gen_dvcp_bundle/linux/gen_dvcp_bundle.sh) $@ $(location :resolve_codecs_kit) $(locations @ffmpeg//:runtime_libs)",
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
        "scripts/gen_dvcp_bundle/macos/gen_dvcp_bundle.sh",
        "scripts/gen_dvcp_bundle/macos/fix_dylibs.sh",
        "@ffmpeg//:runtime_libs",
    ],
    outs = ["resolve_codecs_kit-macos-arm64.zip"],
    cmd = "bash $(location scripts/gen_dvcp_bundle/macos/gen_dvcp_bundle.sh) $@ $(location :resolve_codecs_kit) $(locations @ffmpeg//:runtime_libs)",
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
        "scripts/gen_dvcp_bundle/windows/gen_dvcp_bundle.sh",
        "@ffmpeg//:runtime_libs",
    ],
    outs = ["resolve_codecs_kit-windows-x86_64.zip"],
    cmd = "bash $(location scripts/gen_dvcp_bundle/windows/gen_dvcp_bundle.sh) $@ $(location :resolve_codecs_kit) $(locations @ffmpeg//:runtime_libs)",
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
