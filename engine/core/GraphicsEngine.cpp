// engine/core/GraphicsEngine.cpp
#include "GE.h"
#include "entities/camera/Camera.h"
#include "statics/Ground.h"
#include "entities/cube/Cube.h"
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

void printSystemInfo() {
    printf("\n\nDebugging SYS:\n");
    printf("Game                : LVNX Engine\n");
    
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
    const GLubyte* ver = glGetString(GL_VERSION);
    if (ver)
        printf("OpenGL Version      : %s\n", ver);
    else
        printf("OpenGL Version      : (unknown - no context?)\n");
        
    printf("GLFW Version        : %d.%d.%d\n", GLFW_VERSION_MAJOR, GLFW_VERSION_MINOR, GLFW_VERSION_REVISION);
    printf("Game Version        : 0.1.18 internDEV\n");
    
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
        printf("[GE] Failed to create GLFW window with OpenGL 3.3. Trying fallback...\n");
        
        glfwDefaultWindowHints();
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
        glfwWindowHint(GLFW_DOUBLEBUFFER, GLFW_TRUE);
        glfwWindowHint(GLFW_VISIBLE, GLFW_TRUE);
        
        window.self = glfwCreateWindow(1280, 720, "LVNX Engine", NULL, NULL);
        
        if (window.self == NULL) {
            printf("[GE] Failed to create GLFW window even with OpenGL 2.1 fallback\n");
            glfwTerminate();
            exit(1);
        } else {
            printf("[GE] Successfully created window with OpenGL 2.1 fallback\n");
        }
    } else {
        printf("[GE] Successfully created window with OpenGL 3.3\n");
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
    
    printSystemInfo();
    printf("GE Initialized...\n");
    
    // Initialize camera and game objects
    initCamera(&camera, 1280.0f / 720.0f);
    initGround(&ground);
    initCube(&cube);
    
    // Load shaders
    shaderProgram = createShaderProgram("res/shaders/shaders.vertx", "res/shaders/shaders.frag");
    if (shaderProgram == 0) {
        printf("[GE] Failed to load shaders\n");
        terminateWindow();
        exit(1);
    }
    
    printf("[Main] Camera, Ground, and Player Cube initialized\n");
    printf("[Controls] WASD to move, SPACE to jump, ESC to exit\n");
}

void loop() {
    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
    
    float lastFrame = glfwGetTime(); // Initialize to current time
    
    while (!glfwWindowShouldClose(window.self)) {
        // Calculate delta time
        float currentFrame = glfwGetTime();
        float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        
        // Clamp deltaTime to prevent large jumps
        if (deltaTime > 0.033f) deltaTime = 0.033f; // Max ~30 FPS
        
        // Handle input
        handleCubeInput(&cube, window.self);
        
        // Update game objects
        updateCube(&cube, deltaTime);
        updateCameraTarget(&camera, *getCubePosition(&cube));
        
        // Clear screen
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Get camera matrices
        mat4* view = getCameraViewMatrix(&camera);
        mat4* projection = getCameraProjectionMatrix(&camera);
        
        // Set global shader uniforms
        useShaderProgram(shaderProgram);
        
        // Set lighting and effects uniforms
        setShaderVec3(shaderProgram, "fogColor", (vec3){0.1f, 0.1f, 0.15f});
        setShaderVec3(shaderProgram, "playerPos", *getCubePosition(&cube));
        setShaderFloat(shaderProgram, "playerGlowRadius", 15.0f);
        setShaderFloat(shaderProgram, "time", currentFrame);
        setShaderFloat(shaderProgram, "screenResolutionX", 1280.0f);
        setShaderFloat(shaderProgram, "screenResolutionY", 720.0f);
        setShaderFloat(shaderProgram, "scanlineStrength", 0.3f);
        setShaderFloat(shaderProgram, "vignetteStrength", 0.4f);
        setShaderFloat(shaderProgram, "flickerStrength", 0.1f);
        setShaderFloat(shaderProgram, "noiseStrength", 0.05f);
        
        // Render ground
        renderGround(&ground, shaderProgram, *view, *projection);
        
        // Render player cube
        renderCube(&cube, shaderProgram, *view, *projection);
        
        glfwSwapBuffers(window.self);
        glfwPollEvents();
    }

    // Cleanup
    cleanupGround(&ground);
    cleanupCube(&cube);
    deleteShaderProgram(shaderProgram);
    terminateWindow();
}

void terminateWindow() {
    if (window.self) {
        glfwDestroyWindow(window.self);
        window.self = nullptr;
    }
    glfwTerminate();
}