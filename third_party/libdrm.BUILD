load("@rules_foreign_cc//foreign_cc:defs.bzl", "meson_with_requirements")

filegroup(
    name = "sources",
    srcs = glob(["**"]),
)

meson_with_requirements(
    name = "libdrm",
    requirements = [],
    lib_source = ":sources",
    options = {
        "amdgpu": "disabled",
        "cairo-tests": "disabled",
        "etnaviv": "disabled",
        "freedreno": "disabled",
        "freedreno-kgsl": "false",
        "intel": "disabled",
        "install-test-programs": "false",
        "libdir": "lib",
        "man-pages": "disabled",
        "nouveau": "disabled",
        "omap": "disabled",
        "radeon": "disabled",
        "tests": "false",
        "tegra": "disabled",
        "valgrind": "disabled",
        "vc4": "disabled",
        "vmwgfx": "disabled",
    },
    out_data_files = ["lib/pkgconfig/libdrm.pc"],
    out_include_dir = "include",
    out_shared_libs = [
        "libdrm.so",
        "libdrm.so.2",
        "libdrm.so.2.124.0",
    ],
    target_compatible_with = ["@platforms//os:linux"],
    visibility = ["//visibility:public"],
)
