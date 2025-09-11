// engine/main.cpp
#include "core/GE.h"
#include "core/entities/camera/Camera.h"
#include "entities/player/Player.h"

#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>

#include "glad/glad.h"
#include <GLFW/glfw3.h>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <sys/utsname.h>
    #include <unistd.h>
    #include <sys/sysinfo.h>
#endif

// Global game objects
struct Camera camera;
struct Player player;

void clearScreen() {
    try {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
    } catch (...) {
        for (int i = 0; i < 50; i++) {
            printf("\n");
        }
    }
}

void PrintSystemInfo() {
    printf("\n\n\nDebugging SYS:\n\n");
    printf("Game                : LVNX Engine\n");

    const GLubyte* ver = glGetString(GL_VERSION);
    if (ver)
        printf("OpenGL Version      : %s\n", ver);
    else
        printf("OpenGL Version      : (unknown - no context?)\n");

    printf("Game Version        : 0.1.18 internDEV\n");
    printf("----------------------------------\n");
}

int main() {
    clearScreen();
    printf("\n\nLVNX Engine Starting...\n");
    
    // Initialize the window + GL 
    init();
    PrintSystemInfo();
    printf("GE Initialized...\n");
    
    // Initialize camera and player
    initCamera(&camera, 1280.0f / 720.0f);
    initPlayer(&player);
    
    printf("[Main] Camera and Player initialized\n");
    printf("[Controls] WASD to move, SPACE to jump, ESC to exit\n");
    
    // Game loop
    loop();
    
    return 0;
}
