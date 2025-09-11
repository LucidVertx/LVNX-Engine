@echo off
echo ========================================
echo LVNX Engine - Windows Compilation
echo ========================================

:: Check if MinGW-w64 is available
x86_64-w64-mingw32-g++ --version >nul 2>&1
if %errorlevel% neq 0 (
    echo ERROR: MinGW-w64 not found!
    echo Please install MinGW-w64 and add it to PATH
    echo Download from: https://www.mingw-w64.org/downloads/
    pause
    exit /b 1
)

:: Check for GLFW - try common locations
set GLFW_FOUND=0
set GLFW_PATH=
set GLFW_LIB_PATH=

if exist "C:\glfw\include\GLFW\glfw3.h" (
    set GLFW_PATH=C:\glfw
    set GLFW_LIB_PATH=C:\glfw\lib-mingw-w64
    set GLFW_FOUND=1
)

if exist "C:\MinGW\include\GLFW\glfw3.h" (
    set GLFW_PATH=C:\MinGW
    set GLFW_LIB_PATH=C:\MinGW\lib
    set GLFW_FOUND=1
)

if exist "C:\msys64\mingw64\include\GLFW\glfw3.h" (
    set GLFW_PATH=C:\msys64\mingw64
    set GLFW_LIB_PATH=C:\msys64\mingw64\lib
    set GLFW_FOUND=1
)

if exist "glfw\include\GLFW\glfw3.h" (
    set GLFW_PATH=glfw
    set GLFW_LIB_PATH=glfw\lib-mingw-w64
    set GLFW_FOUND=1
)

if %GLFW_FOUND%==0 (
    echo ERROR: GLFW not found!
    echo Please download GLFW from: https://www.glfw.org/download
    echo Extract to C:\glfw\ or current directory as 'glfw\'
    echo Expected: GLFW_PATH\include\GLFW\glfw3.h
    echo           GLFW_PATH\lib-mingw-w64\libglfw3.a
    pause
    exit /b 1
)

echo Found GLFW at: %GLFW_PATH%
echo Using lib path: %GLFW_LIB_PATH%

:: Create directories
if not exist bin mkdir bin
if not exist release mkdir release

echo Compiling LVNX Engine...

:: Compile the executable
x86_64-w64-mingw32-g++ ^
    engine/main.cpp ^
    engine/input/InputManager.cpp ^
    engine/core/GraphicsEngine.cpp ^
    engine/core/entities/camera/Camera.cpp ^
    engine/core/statics/Ground.cpp ^
    engine/core/entities/cube/Cube.cpp ^
    engine/core/visuals/ShadersProgram.cpp ^
    engine/core/visuals/TextureLoader.cpp ^
    lib/src/glad.cpp ^
    -Ilib -Iengine -I"%GLFW_PATH%/include" ^
    -L"%GLFW_LIB_PATH%" ^
    -Wall -Wextra -std=c++11 -O3 -DNDEBUG ^
    -lglfw3 -luser32 -lshell32 -lwinmm -lgdi32 -lopengl32 -lm ^
    -static-libgcc -static-libstdc++ ^
    -o bin/LVNX_Engine.exe

if %errorlevel% neq 0 (
    echo ERROR: Compilation failed!
    pause
    exit /b 1
)

:: Copy to release folder
copy bin\LVNX_Engine.exe release\
xcopy /E /I res release\res

echo.
echo ========================================
echo SUCCESS: LVNX Engine compiled!
echo ========================================
echo Executable: release\LVNX_Engine.exe
echo Resources: release\res\
echo.
echo Run the game: release\LVNX_Engine.exe
echo Controls: WASD + Space + F11 (fullscreen)
echo.
pause