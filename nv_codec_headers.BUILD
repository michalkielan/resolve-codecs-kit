load("@rules_foreign_cc//foreign_cc:defs.bzl", "make")

filegroup(
    name = "sources",
    srcs = glob(["**"]),
)

make(
    name = "nv_codec_headers",
    lib_source = ":sources",
    out_headers_only = True,
    out_include_dir = "include",
    out_data_files = [
        "lib/pkgconfig/ffnvcodec.pc",
    ],
    visibility = ["//visibility:public"],
)

