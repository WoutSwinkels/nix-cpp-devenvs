{
  pkgs ? import <nixpkgs> { },
}:
let
  inherit (pkgs) lib stdenv;
in
pkgs.mkShell {
  buildInputs = [
    pkgs.bazel
  ];

  NIX_LD_LIBRARY_PATH = lib.makeLibraryPath [
    pkgs.bazel_7
  ];

  NIX_LD = builtins.readFile "${stdenv.cc}/nix-support/dynamic-linker";
}
