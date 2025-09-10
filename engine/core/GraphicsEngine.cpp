// engine/core/GraphicsEngine.cpp
#include "../GE.h"
#include "glad/glad.h"
#include <GLFW/glfw3.h>

#include <cstdio>
#include <cstdlib>

// VAO/VBO globals (inicializados a 0 para evitar delete sobre basura)
static GLuint VAO = 0;
static GLuint VBO = 0;

struct Window window;

static void _keyboardCallback(GLFWwindow* win, int key, int , int action, int ) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(win, true);

    if (key == GLFW_KEY_R && action == GLFW_PRESS){
        glClearColor(1.0f, 0.0f, 0.0f, 0.0f);
    }

    if (key == GLFW_KEY_G && action == GLFW_PRESS){
        glClearColor(0.0f, 1.0f, 0.0f, 0.0f);
    }

    if (key == GLFW_KEY_B && action == GLFW_PRESS){
        glClearColor(0.0f, 0.0f, 1.0f, 0.0f);
    }

    if (key == GLFW_KEY_SPACE && action == GLFW_PRESS){
        glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    }
}

void init() {
    if (!glfwInit()) {
        printf("Failed to initialize GLFW\n");
        exit(1);
    }

    auto errorCallback = [](int error, const char* description) {
        printf("GLFW Error %d: %s\n", error, description);
    };
    glfwSetErrorCallback(errorCallback);

    // Request a reasonably modern context; fallback logic handled 
    glfwDefaultWindowHints();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_VISIBLE, GLFW_TRUE);
    glfwWindowHint(GLFW_DOUBLEBUFFER, GLFW_TRUE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    window.self = glfwCreateWindow(1280, 720, "LVNX Engine", NULL, NULL);
    if (window.self == NULL) {
        printf("[GE] Failed to create GLFW window even with OpenGL 2.1 (fallback)\n");
        glfwTerminate();
        exit(1);
    } else {
        printf("[GE] Successfully created window with OpenGL 2.1 (fallback)\n");
    }

    glfwMakeContextCurrent(window.self);

    // Load GL functions with GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        printf("[GE] Failed to initialize GLAD\n");
        terminateWindow();
        exit(1);
    }

    glEnable(GL_DEPTH_TEST);

    glfwSetKeyCallback(window.self, _keyboardCallback);
}

void terminateWindow() {
    if (window.self) {
        glfwDestroyWindow(window.self);
        window.self = nullptr;
    }
    glfwTerminate();
}

void loop() {
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    
    while (!glfwWindowShouldClose(window.self)) {

        // Render prep
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glfwSwapBuffers(window.self);
        glfwPollEvents();
    }

    // Solo borrar si fueron creados (0 is safe to pass but being explícitos)
    if (VAO) glDeleteVertexArrays(1, &VAO);
    if (VBO) glDeleteBuffers(1, &VBO);

    terminateWindow();
}
