// engine/core/GraphicsEngine.cpp
#include "GE.h"
#include "entities/camera/Camera.h"
#include "../entities/player/Player.h"
#include "../entities/ground/Ground.h"
#include "../entities/cube/Cube.h"
#include "visuals/SHA.h"
#include "glad/glad.h"
#include <GLFW/glfw3.h>

#include <cstdio>
#include <cstdlib>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <sys/utsname.h>
    #include <unistd.h>
    #include <sys/sysinfo.h>
#endif

struct Window window;  // Define the actual window variable

// Game objects
struct Camera camera;
struct Player player;
struct Ground ground;
struct Cube cube;
unsigned int shaderProgram;

static void _keysCallback(GLFWwindow* win, int key, int, int action, int)
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) glfwSetWindowShouldClose(win, true);
    if (key == GLFW_KEY_R && action == GLFW_PRESS){ glClearColor(1.0f, 0.0f, 0.0f, 0.0f); }
    if (key == GLFW_KEY_G && action == GLFW_PRESS){ glClearColor(0.0f, 1.0f, 0.0f, 0.0f); }
    if (key == GLFW_KEY_B && action == GLFW_PRESS){ glClearColor(0.0f, 0.0f, 1.0f, 0.0f); }
    if (key == GLFW_KEY_SPACE && action == GLFW_PRESS){ glClearColor(0.0f, 0.0f, 0.0f, 0.0f); }
}

void init() {
    if (!glfwInit()) {
        printf("Failed to initialize GLFW\n");
        exit(1);}

    auto errorCallback = [](int error, const char* description) {
        printf("GLFW Error %d: %s\n", error, description);
    };
    glfwSetErrorCallback(errorCallback);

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

    glfwSetKeyCallback(window.self, _keysCallback);
}

void loop() {
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    
    float lastFrame = 0.0f;
    
    while (!glfwWindowShouldClose(window.self)) {
        // Calculate delta time
        float currentFrame = glfwGetTime();
        float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        
        // Handle input
        handlePlayerInput(&player, window.self);
        
        // Update game objects
        updatePlayer(&player, deltaTime);
        updateCameraTarget(&camera, *getPlayerPosition(&player));
        
        // Render prep
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Here we would render the player and world using the camera matrices
        // For now just clear with a different color to show it's working
        
        glfwSwapBuffers(window.self);
        glfwPollEvents();
    }

    terminateWindow();
}

void terminateWindow() {
    if (window.self) {
        glfwDestroyWindow(window.self);
        window.self = nullptr;
    }
    glfwTerminate();
}