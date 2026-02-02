package(default_visibility = ["//visibility:public"])

cc_binary(
    name = "hello",
    srcs = [
        "main.cpp",
        "//tools:build-info-h"
    ],
    deps = ["@zlib.dev//:zlib"],
    includes = ["../tools"],
)