{ pkgs ? import <nixpkgs> { } }:

pkgs.stdenv.mkDerivation {
  name = "first-triangle";
  src = ./example;
  nativeBuildInputs = [ pkgs.cmake ];
  buildInputs = [ pkgs.glfw pkgs.libGL ];
  meta.mainProgram = "triangle";
}
