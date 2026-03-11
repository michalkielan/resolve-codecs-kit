load("@rules_foreign_cc//foreign_cc:defs.bzl", "configure_make")

filegroup(
    name = "srcs",
    srcs = glob(["**"]), 
    visibility = ["//visibility:public"]
)

configure_make(
    name = "opus",
    lib_source = ":srcs",
    out_static_libs = ["libopus.a"],
    visibility = ["//visibility:public"],
)
