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
    
    printf("[Viewport] Updated to %dx%d (aspect: %.2f) - fullscreen ready\n", width, height, newAspectRatio);
}

static void _keysCallback(GLFWwindow* win, int key, int, int action, int)
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) glfwSetWindowShouldClose(win, true);
    if (key == GLFW_KEY_R && action == GLFW_PRESS){ glClearColor(1.0f, 0.0f, 0.0f, 0.0f); }
    if (key == GLFW_KEY_G && action == GLFW_PRESS){ glClearColor(0.0f, 1.0f, 0.0f, 0.0f); }
    if (key == GLFW_KEY_B && action == GLFW_PRESS){ glClearColor(0.0f, 0.0f, 1.0f, 0.0f); }
    if (key == GLFW_KEY_SPACE && action == GLFW_PRESS){ glClearColor(0.0f, 0.0f, 0.0f, 0.0f); }
    
    // Toggle fullscreen with F11
    if (key == GLFW_KEY_F11 && action == GLFW_PRESS) {
        static bool isFullscreen = false;
        if (!isFullscreen) {
            // Go fullscreen - get native monitor resolution
            GLFWmonitor* monitor = glfwGetPrimaryMonitor();
            const GLFWvidmode* mode = glfwGetVideoMode(monitor);
            glfwSetWindowMonitor(win, monitor, 0, 0, mode->width, mode->height, mode->refreshRate);
            
            // Manually ensure viewport covers fullscreen properly
            glViewport(0, 0, mode->width, mode->height);
            currentWindowWidth = mode->width;
            currentWindowHeight = mode->height;
            
            printf("[Window] Fullscreen: %dx%d@%dHz - viewport set\n", mode->width, mode->height, mode->refreshRate);
            isFullscreen = true;
        } else {
            // Go windowed
            glfwSetWindowMonitor(win, nullptr, 100, 100, 1280, 720, GLFW_DONT_CARE);
            
            // Ensure windowed viewport is correct
            glViewport(0, 0, 1280, 720);
            currentWindowWidth = 1280;
            currentWindowHeight = 720;
            
            printf("[Window] Windowed mode: 1280x720 - viewport set\n");
            isFullscreen = false;
        }
    }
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
    
    // Enable VSync (1=on, 0=off)
    glfwSwapInterval(1);
    printf("[GE] VSync enabled for smooth 60 FPS\n");

    // Load GL functions with GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        printf("[GE] Failed to initialize GLAD\n");
        terminateWindow();
        exit(1);
    }

    glEnable(GL_DEPTH_TEST);
    
    // Set up callbacks
    glfwSetKeyCallback(window.self, _keysCallback);
    glfwSetFramebufferSizeCallback(window.self, framebufferSizeCallback);
    
    // Set initial viewport
    glViewport(0, 0, currentWindowWidth, currentWindowHeight);
    
    printSystemInfo();
    printf("GE Initialized...\n");
    
    // Initialize camera and game objects (Project Zomboid style with 45° angle)
    initCamera(&camera, 45.0f);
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
    lastFPSUpdate = lastFrame;
    
    while (!glfwWindowShouldClose(window.self)) {
        // Calculate delta time
        float currentFrame = glfwGetTime();
        float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        
        // Clamp deltaTime to prevent large jumps (optimized for 144 FPS)
        if (deltaTime > 0.0069f) deltaTime = 0.0069f; // Max ~144 FPS for smoother gameplay
        
        // Update FPS counter
        frameCount++;
        if (currentFrame - lastFPSUpdate >= 1.0f) { // Update every second
            currentFPS = (int)(frameCount / (currentFrame - lastFPSUpdate));
            frameCount = 0;
            lastFPSUpdate = currentFrame;
            
            // Update window title with FPS
            char title[256];
            snprintf(title, sizeof(title), "LVNX Engine - FPS %d", currentFPS);
            glfwSetWindowTitle(window.self, title);
        }
        
        // Handle input
        handleCubeInput(&cube, window.self);
        
        // Update game objects
        updateCube(&cube, deltaTime);
        updateCamera(&camera, *getCubePosition(&cube));
        
        // Clear screen
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Get camera matrices (Project Zomboid style) - ensure correct aspect ratio for fullscreen
        mat4* view = getViewMatrix(&camera);
        float currentAspectRatio = (float)currentWindowWidth / (float)currentWindowHeight;
        mat4* projection = getProjectionMatrix(&camera, currentAspectRatio);
        
        // Set global shader uniforms
        useShaderProgram(shaderProgram);
        
        // Set lighting and effects uniforms
        setShaderVec3(shaderProgram, "fogColor", (vec3){0.1f, 0.1f, 0.15f});
        setShaderVec3(shaderProgram, "playerPos", *getCubePosition(&cube));
        setShaderFloat(shaderProgram, "playerGlowRadius", 15.0f);
        setShaderFloat(shaderProgram, "time", currentFrame);
        setShaderFloat(shaderProgram, "screenResolutionX", (float)currentWindowWidth);
        setShaderFloat(shaderProgram, "screenResolutionY", (float)currentWindowHeight);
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