{
  description = "OpenGL triangle and AsciiDoc guide";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-26.05";

  outputs = { nixpkgs, ... }:
    let
      forLinux = f: nixpkgs.lib.genAttrs [ "x86_64-linux" "aarch64-linux" ]
        (system: f nixpkgs.legacyPackages.${system});
    in
    {
      packages = forLinux (pkgs: {
        default = import ./default.nix { inherit pkgs; };
        paper = pkgs.runCommand "opengl-paper" {
          nativeBuildInputs = [ pkgs.asciidoctor ];
        } ''
          mkdir -p "$out"
          doc=${./paper/src/main}/asciidoc/opengl.adoc
          flags=(--failure-level WARN -a reproducible
                 -a example-source=${./example/main.cpp} -a raii-dir=${./example/raii})
          asciidoctor-pdf "''${flags[@]}" -o "$out/SJ2627.5EHIF.Mueller.Timon.OpenGL.pdf" "$doc"
        '';
      });

      devShells = forLinux (pkgs: {
        default = import ./shell.nix { inherit pkgs; };
      });
    };
}
