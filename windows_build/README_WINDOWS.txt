LVNX Engine - Windows Compilation Guide
=======================================

REQUIREMENTS:
1. MinGW-w64 compiler
2. GLFW library (NOT included in this package)

INSTALLATION STEPS:

1. Install MinGW-w64:
   - Download from: https://www.mingw-w64.org/downloads/
   - Add to Windows PATH

2. Download GLFW:
   - Go to: https://www.glfw.org/download
   - Download "Windows pre-compiled binaries"
   - Extract to C:\glfw\ (recommended)
   
3. Directory structure should be:
   C:\glfw\include\GLFW\glfw3.h
   C:\glfw\lib-mingw-w64\libglfw3.a

QUICK START:
1. Complete installation steps above
2. Double-click compile_windows.bat
3. Run release\LVNX_Engine.exe

ALTERNATIVE METHODS:

Method 1 - Using Makefile.win:
> make -f Makefile.win compile

Method 2 - Manual compilation:
> x86_64-w64-mingw32-g++ engine/main.cpp engine/input/InputManager.cpp engine/core/GraphicsEngine.cpp engine/core/entities/camera/Camera.cpp engine/core/statics/Ground.cpp engine/core/entities/cube/Cube.cpp engine/core/visuals/ShadersProgram.cpp engine/core/visuals/TextureLoader.cpp lib/src/glad.cpp -Ilib -Iengine -IC:/glfw/include -LC:/glfw/lib-mingw-w64 -Wall -Wextra -std=c++11 -O3 -lglfw3 -luser32 -lshell32 -lwinmm -lgdi32 -lopengl32 -lm -static-libgcc -static-libstdc++ -o LVNX_Engine.exe

TROUBLESHOOTING:
If linking fails with unresolved symbols, ensure Windows system libraries
(user32, shell32, winmm) are included in the link command.

GAME CONTROLS:
- WASD: Movement (Project Zomboid style)
- SPACE: Jump
- F11: Toggle fullscreen
- ESC: Exit

REQUIREMENTS:
- Windows 10/11 (64-bit)
- OpenGL 3.3+ compatible GPU
- MinGW-w64 toolchain (for compilation)
- GLFW 3.x library

FILES INCLUDED:
- engine/          Source code
- lib/             Libraries (cglm, glad, stb_image)
- res/             Game resources (textures, shaders)
- Makefile.win     Windows Makefile
- compile_windows.bat    Easy compilation script
- COMPILATION.md   Detailed instructions

NOTE: GLFW is NOT included. Download from https://www.glfw.org/download