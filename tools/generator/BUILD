load("@rules_python//python:defs.bzl", "py_binary")

py_binary(
    name = "generate_codec_info",
    srcs = ["generate_codec_info.py"],
    deps = [
        "@pip//jinja2",
        "@pip//pyyaml",
    ],
)
