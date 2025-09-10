// engine/main.cpp
#include "GE.h"

#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>

#include "glad/glad.h"
#include <GLFW/glfw3.h>

void PrintSystemInfo() {
    printf("\n\n\nDebugging SYS:\n\n");
    printf("Game                : LVNX Engine\n");

    // OpenGL Version (only valid AFTER context + glad)
    const GLubyte* ver = glGetString(GL_VERSION);
    if (ver)
        printf("OpenGL Version      : %s\n", ver);
    else
        printf("OpenGL Version      : (unknown - no context?)\n");

    printf("Game Version        : 0.1.10 internDEV\n");
    printf("----------------------------------\n");
    printf("GE Initialized...\n");
}

int main() {
    // Initialize the window + GL context
    init();
    // Now GL funcs are loaded (gladLoadGLLoader happens in init), so print info
    PrintSystemInfo();
    printf("[GE] Window created.\n");
    // Enter main loop
    loop();
}
