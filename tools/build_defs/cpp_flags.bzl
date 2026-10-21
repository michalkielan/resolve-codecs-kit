"""Common C++ compiler flags used by Bazel targets."""

STD_VERSION = "20"

CPP_STD = select({
    "@platforms//os:linux": ["-std=c++" + STD_VERSION],
    "@platforms//os:macos": ["-std=c++" + STD_VERSION],
    "@platforms//os:windows": ["/std:c++" + STD_VERSION],
    "//conditions:default": [],
})
