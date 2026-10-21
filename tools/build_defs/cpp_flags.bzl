STD_VERSION = "23"

CPP_STD = select({
    "@platforms//os:linux": ["-std=c++" + STD_VERSION],
    "@platforms//os:macos": ["-std=c++2b"],
    "@platforms//os:windows": ["/std:c++" + STD_VERSION + "preview"],
    "//conditions:default": [],
})
