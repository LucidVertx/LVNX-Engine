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

// Current window dimensions
int currentWindowWidth = 1280;
int currentWindowHeight = 720;

// FPS tracking
static float frameCount = 0;
static float lastFPSUpdate = 0;
static int currentFPS = 0;

// Viewport and camera update when window resizes
static void framebufferSizeCallback(GLFWwindow* window_ptr, int width, int height) {
    (void)window_ptr;  // Unused parameter
    
    // Prevent division by zero
    if (width == 0 || height == 0) return;
    
    // Update viewport to cover entire screen - crucial for fullscreen
    glViewport(0, 0, width, height);
    
    // Update window dimensions
    currentWindowWidth = width;
    currentWindowHeight = height;
    
    // Calculate and update aspect ratio immediately
    float newAspectRatio = (float)width / (float)height;
    camera.aspectRatio = newAspectRatio;
}

static void _keysCallback(GLFWwindow* win, int key, int, int action, int){ 
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) glfwSetWindowShouldClose(win, true); }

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
    
    // Enable VSync (1=on, 0=off)
    glfwSwapInterval(1);

    // Load GL functions with GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        printf("[GE] Failed to initialize GLAD\n");
        terminateWindow();
        exit(1);
    }

    // Print OpenGL version after GLAD is loaded
    const GLubyte* version = glGetString(GL_VERSION);
    printf("OpenGL Version      : %s\n", version ? (char*)version : "Unknown");

    glEnable(GL_DEPTH_TEST);
    
    // Set up callbacks
    glfwSetKeyCallback(window.self, _keysCallback);
    glfwSetFramebufferSizeCallback(window.self, framebufferSizeCallback);
    glViewport(0, 0, currentWindowWidth, currentWindowHeight);
    
    initCamera(&camera, 45.0f);
    initGround(&ground);
    cube.initCube();
    
    // Load shaders
    shaderProgram = createShaderProgram("res/shaders/shaders.vertx", "res/shaders/shaders.frag");
    if (shaderProgram == 0) {
        printf("[GE] Failed to load shaders\n");
        terminateWindow();
        exit(1);
    }
}

void loop() {
    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
    
    float lastFrame = glfwGetTime();
    lastFPSUpdate = lastFrame;
    
    while (!glfwWindowShouldClose(window.self)) {
        float currentFrame = glfwGetTime();
        float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        if (deltaTime > 0.0069f) deltaTime = 0.0069f;
        
        // Update FPS counter
        frameCount++;
        if (currentFrame - lastFPSUpdate >= 1.0f) {
            currentFPS = (int)(frameCount / (currentFrame - lastFPSUpdate));
            frameCount = 0;
            lastFPSUpdate = currentFrame;
            
            char title[256];
            snprintf(title, sizeof(title), "LVNX Engine - FPS %d", currentFPS);
            glfwSetWindowTitle(window.self, title);
        }

        updateCamera(&camera, *cube.getPosition());

        // Clear screen
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Get camera matrices (Project Zomboid style) - ensure correct aspect ratio for fullscreen
        mat4* view = getViewMatrix(&camera);
        float currentAspectRatio = (float)currentWindowWidth / (float)currentWindowHeight;
        mat4* projection = getProjectionMatrix(&camera, currentAspectRatio);
        
        // Set global shader uniforms
        useShaderProgram(shaderProgram);
        setShaderVec3(shaderProgram, "fogColor", (vec3){0.1f, 0.1f, 0.15f});
        setShaderVec3(shaderProgram, "playerPos", *cube.getPosition());
        setShaderFloat(shaderProgram, "playerGlowRadius", 15.0f);
        setShaderFloat(shaderProgram, "time", currentFrame);
        setShaderFloat(shaderProgram, "screenResolutionX", (float)currentWindowWidth);
        setShaderFloat(shaderProgram, "screenResolutionY", (float)currentWindowHeight);
        setShaderFloat(shaderProgram, "scanlineStrength", 0.3f);
        setShaderFloat(shaderProgram, "vignetteStrength", 0.4f);
        setShaderFloat(shaderProgram, "flickerStrength", 0.1f);
        setShaderFloat(shaderProgram, "noiseStrength", 0.05f);
        
        // Render
        renderGround(&ground, shaderProgram, *view, *projection);
        cube.render();
        
        glfwSwapBuffers(window.self);
        glfwPollEvents();
    }

    // Cleanup
    cleanupGround(&ground);
    cube.cleanupCube();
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