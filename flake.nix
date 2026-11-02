{
  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-26.05";

  outputs =
    { nixpkgs, ... }:
    let
      forAllSystems = nixpkgs.lib.genAttrs [
        "aarch64-darwin"
        "aarch64-linux"
        "x86_64-linux"
      ];
    in
    {
      formatter = forAllSystems (system: nixpkgs.legacyPackages.${system}.nixfmt-tree);

      devShells = forAllSystems (
        system:
        let
          pkgs = nixpkgs.legacyPackages.${system};
        in
        {
          # LLVM 21's AddressSanitizer on macOS 27 hangs at startup.
          # Build the tests with LLVM 22 instead.
          default = pkgs.mkShell.override { stdenv = pkgs.llvmPackages_22.stdenv; } {
            packages = [
              pkgs.cmake
              pkgs.git
            ];
          };
        }
      );
    };
}
