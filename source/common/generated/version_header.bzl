"""Rules for generating C++ version headers from Bazel workspace status."""

def _version_header_impl(ctx):
    output = ctx.actions.declare_file(ctx.label.name + ".h")
    inputs = []
    if ctx.attr.stamp:
        inputs.append(ctx.info_file)

    ctx.actions.run_shell(
        inputs = inputs,
        outputs = [output],
        arguments = [ctx.info_file.path, output.path],
        command = """
version=$(awk '$1 == "STABLE_GIT_VERSION" { print $2; exit }' "$1")
if [ -z "$version" ]; then
    echo "STABLE_GIT_VERSION is missing from Bazel's status file" >&2
    exit 1
fi
printf '#pragma once\\n#include <string_view>\\nconstexpr const std::string_view kVersion = "%s";\\n' "$version" > "$2"
""",
    )
    return [DefaultInfo(files = depset([output]))]

version_header = rule(
    implementation = _version_header_impl,
    attrs = {
        "stamp": attr.bool(default = True),
    },
)
