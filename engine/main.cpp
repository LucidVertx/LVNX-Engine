#include "glad/glad.h"
#include <GLFW/glfw3.h>

#include "core/window.h"
#include "core/shaprogram.h"

#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <sys/utsname.h>
    #include <unistd.h>
    #include <sys/sysinfo.h>
#endif

void clearScreen() {
    try {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
    } catch (...) {
        // Fallback visual if we can't clear (IDE, strange console, etc.)
        for (int i = 0; i < 50; i++) {
            printf("\n");
        }
    }
}

void printSystemInfo() {
    printf("\n\nDebugging SYS:\n");
    printf("Game                : OpenGL Window\n");
    
    // OS Information
#ifdef _WIN32
    printf("OS                  : Windows\n");
#else
    struct utsname unameData;
    if (uname(&unameData) == 0) {
        printf("OS                  : %s %s\n", unameData.sysname, unameData.release);
    } else {
        printf("OS                  : Linux/Unix\n");
    }
#endif

    // OpenGL Version
    printf("OpenGL Version      : %s\n", glGetString(GL_VERSION));
    printf("GLFW Version        : %d.%d.%d\n", GLFW_VERSION_MAJOR, GLFW_VERSION_MINOR, GLFW_VERSION_REVISION);
    printf("Game Version        : 0.8.0 internDEV\n");
    
    // Memory Information
#ifdef _WIN32
    MEMORYSTATUSEX memInfo;
    memInfo.dwLength = sizeof(MEMORYSTATUSEX);
    GlobalMemoryStatusEx(&memInfo);
    printf("Total RAM           : %lld MB\n", memInfo.ullTotalPhys / (1024 * 1024));
#else
    struct sysinfo memInfo;
    if (sysinfo(&memInfo) == 0) {
        printf("Total RAM           : %ld MB\n", memInfo.totalram / (1024 * 1024));
    }
#endif

    printf("----------------------------------\n");
    printf("GE Initialized...\n");
    printf("IM Initialized...\n");
}

int main() {
    clearScreen();
    
    createWindow();
    printSystemInfo();
    printf("Window created.\n");

    struct Shader shader = createShader("res/shaders/main.vertx", "res/shaders/main.frag");

    float vertices[] = {
        // positions         // colors
         0.5f, -0.5f, 0.0f,  1.0f, 0.0f, 0.0f,  // bottom right
        -0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,  // bottom left
         0.0f,  0.5f, 0.0f,  0.0f, 0.0f, 1.0f   // top
    };

    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Color attribute
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    useShader(shader);

    while (!glfwWindowShouldClose(window.self)) {
        updateWindow();

        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glfwSwapBuffers(window.self);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    terminateWindow();
     
    return 0;
}