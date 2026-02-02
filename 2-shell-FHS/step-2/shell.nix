{
  pkgs ? import <nixpkgs> { },
}:

(pkgs.buildFHSEnv {
  name = "bazel-gcc-env";
  targetPkgs =
    ps: with ps; [
      bazel_7
      gcc
      zlib
      zlib.dev
    ];
}).env
