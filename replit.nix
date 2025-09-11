{ pkgs }: {
    deps = [
      pkgs.openbox
      pkgs.novnc
      pkgs.xorg.xorgserver
      pkgs.x11vnc
      pkgs.xvfb-run
      pkgs.pkg-config
      pkgs.pacman
      pkgs.xorg.libXinerama
      pkgs.xorg.libXcursor
      pkgs.xorg.libXi
      pkgs.xorg.libXrandr
      pkgs.xorg.libX11
      pkgs.libglvnd
      pkgs.libGL
      pkgs.mesa
      pkgs.gcc_debug
      pkgs.glfw
    ];
}