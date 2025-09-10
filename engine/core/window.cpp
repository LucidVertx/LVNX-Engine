#include "window.h"

#include "glad/glad.h"
#include <GLFW/glfw3.h>

#include <cstdio>
#include <cstdlib>


struct Window window;

static void _sizeCallback(GLFWwindow* /* win */, int width, int height) {
    window.width = width;
    window.height = height;
    glViewport(0, 0, width, height);
}

static void _keyboardCallback(GLFWwindow* win, int key, int /* scancode */, int action, int /* mods */) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(win, true);
}

void createWindow() {
    window.title = "OpenGL Window";
    window.width = 800;
    window.height = 400;

    window.dt = 0.0f;
    window.lastFrame = 0.0f;
  
    if (!glfwInit()) {
        printf("Failed to initialize GLFW\n");
        exit(1);
    }
    
    // Set error callback to get more detailed error information
    auto errorCallback = [](int error, const char* description) {
        printf("GLFW Error %d: %s\n", error, description);
    };
    glfwSetErrorCallback(errorCallback);
    
    // VNC compatibility hints - use software rendering if needed
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    // Enable software rendering for VNC compatibility
    glfwWindowHint(GLFW_DOUBLEBUFFER, GLFW_TRUE);
    glfwWindowHint(GLFW_VISIBLE, GLFW_TRUE);
    
    // Fallback to older OpenGL if needed
    glfwWindowHint(GLFW_CONTEXT_CREATION_API, GLFW_NATIVE_CONTEXT_API);

    //Apple users :)
    #ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    #endif

    window.self = glfwCreateWindow(window.width, window.height, window.title, NULL, NULL);
    if (window.self == NULL) {
        printf("Failed to create GLFW window with OpenGL 3.3. Trying fallback to OpenGL 2.1...\n");
        
        // Reset window hints and try with OpenGL 2.1 for better VNC compatibility
        glfwDefaultWindowHints();
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
        glfwWindowHint(GLFW_DOUBLEBUFFER, GLFW_TRUE);
        glfwWindowHint(GLFW_VISIBLE, GLFW_TRUE);
        
        window.self = glfwCreateWindow(window.width, window.height, window.title, NULL, NULL);
        
        if (window.self == NULL) {
            printf("Failed to create GLFW window even with OpenGL 2.1 fallback\n");
            printf("This might be due to missing graphics drivers or VNC display issues\n");
            glfwTerminate();
            exit(1);
        } else {
            printf("Successfully created window with OpenGL 2.1 fallback\n");
        }
    } else {
        printf("Successfully created window with OpenGL 3.3\n");
    }

    glfwMakeContextCurrent(window.self);

    //Load all OpenGL function pointers with Glad
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        printf("Failed to initialize GLAD");
        exit(1);
    }

    glEnable(GL_DEPTH_TEST);

    glfwSetFramebufferSizeCallback(window.self, _sizeCallback);
    glfwSetKeyCallback(window.self, _keyboardCallback);
}

void terminateWindow() {
    glfwDestroyWindow(window.self);
    glfwTerminate();
}

void updateWindow() {    

    float currentFrame = glfwGetTime();
    window.dt = currentFrame - window.lastFrame;
    window.lastFrame = currentFrame;

    // Render
    glClearColor(0.4f, 0.9f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}