load("@rules_foreign_cc//foreign_cc:defs.bzl", "meson_with_requirements")

filegroup(
    name = "sources",
    srcs = glob(["**"]),
)

meson_with_requirements(
    name = "libva",
    requirements = [],
    lib_source = ":sources",
    options = {
        "enable_docs": "false",
        "libdir": "lib",
        "with_glx": "no",
        "with_wayland": "no",
        "with_win32": "no",
        "with_x11": "no",
    },
    out_data_files = [
        "lib/pkgconfig/libva-drm.pc",
        "lib/pkgconfig/libva.pc",
    ],
    out_include_dir = "include",
    out_shared_libs = [
        "libva-drm.so",
        "libva-drm.so.2",
        "libva-drm.so.2.2200.0",
        "libva.so",
        "libva.so.2",
        "libva.so.2.2200.0",
    ],
    target_compatible_with = ["@platforms//os:linux"],
    deps = ["@libdrm//:libdrm"],
    visibility = ["//visibility:public"],
)
