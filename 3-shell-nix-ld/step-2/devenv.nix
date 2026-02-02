{
  pkgs,
  lib,
  config,
  ...
}:

{
  packages = [
    pkgs.bazel_7
  ];

  env.NIX_LD_LIBRARY_PATH = lib.makeLibraryPath [
    pkgs.bazel_7
  ];

  env.NIX_LD = lib.fileContents "${pkgs.stdenv.cc}/nix-support/dynamic-linker";

  enterShell = ''
    echo "Development environment ready!"
    echo "Bazel: $(bazel version 2>&1 | head -1)"
  '';
}
