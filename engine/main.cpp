// engine/main.cpp
#include "GE.h"

#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>

#include "glad/glad.h"
#include <GLFW/glfw3.h>

void PrintSystemInfoAfterGL() {
    printf("\n\nDebugging SYS:\n");
    printf("Game                : OpenGL Window\n");

    // OpenGL Version (only valid AFTER context + glad)
    const GLubyte* ver = glGetString(GL_VERSION);
    if (ver)
        printf("OpenGL Version      : %s\n", ver);
    else
        printf("OpenGL Version      : (unknown - no context?)\n");

    printf("Game Version        : 0.1.0 internDEV\n");
    printf("----------------------------------\n");
    printf("GE Initialized...\n");
}

int main() {
    // Initialize the window + GL context
    init();

    // Now GL funcs are loaded (gladLoadGLLoader happens in init), so print info
    PrintSystemInfoAfterGL();

    printf("[GE] Window created.\n");

    // Enter main loop
    loop();

    return 0;
}
