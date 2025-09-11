// engine/core/GraphicsEngine.cpp
#include "../../lib/glad/glad.h"      // MUST be first - before GLFW
#include <GLFW/glfw3.h>
#include "../../lib/cglm/cglm.h"      // For mat4, vec3 types
#include "GE.h"
#include "entities/camera/Camera.h"
#include "statics/Ground.h"
#include "entities/cube/Cube.h"
#include "visuals/SHA.h"
#include "systems/DayNightCycle.h"
#include "systems/ParticleSystem.h"
#include "systems/PowerUps.h"
#include "../input/InputManager.h"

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
struct DayNightCycle dayNightCycle;
struct ParticleSystem particleSystem;
struct PowerUpSystem powerUpSystem;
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

    if (width == 0 || height == 0) return;
    glViewport(0, 0, width, height);
    currentWindowWidth = width;
    currentWindowHeight = height;
    camera.aspectRatio = (float)width / (float)height;
}

static void _keysCallback(GLFWwindow* win, int key, int, int action, int){ 
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) glfwSetWindowShouldClose(win, true); 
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

    glfwDefaultWindowHints();
    bool created = false;
    auto tryCreate = [&](int api, int major, int minor, const char* label) {
        glfwDefaultWindowHints();
        glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_API);
        glfwWindowHint(GLFW_CONTEXT_CREATION_API, api);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_ANY_PROFILE);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, major);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, minor);
        glfwWindowHint(GLFW_VISIBLE, GLFW_TRUE); // visible for VNC
        glfwWindowHint(GLFW_DOUBLEBUFFER, GLFW_TRUE);
        window.self = glfwCreateWindow(currentWindowWidth, currentWindowHeight, "LVNX Engine", NULL, NULL);
        if (window.self) {
            printf("[GE] Created window with %s %d.%d\n", label, major, minor);
            return true;
        }
        printf("[GE] Failed to create %s %d.%d\n", label, major, minor);
        return false;
    };

    if (!(created = tryCreate(GLFW_EGL_CONTEXT_API, 3, 3, "EGL OpenGL")) &&
        !(created = tryCreate(GLFW_OSMESA_CONTEXT_API, 3, 3, "OSMesa OpenGL"))) {
        printf("[GE] Failed to create OpenGL 3.3 context (EGL/OSMesa).\n");
        printf("[GE] This engine requires OpenGL 3.3+ for modern features.\n");
        glfwTerminate();
        exit(1);
    }

    glfwMakeContextCurrent(window.self);
    glfwSwapInterval(1); // VSync

    // Defensive checks to prevent segfaults
    if (!glfwGetCurrentContext()) {
        printf("[GE] No current context after make current\n");
        terminateWindow();
        exit(1);
    }

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        printf("[GE] Failed to initialize GLAD\n");
        terminateWindow();
        exit(1);
    }

    if (!GLAD_GL_VERSION_1_1 || glad_glGetString == nullptr) {
        printf("[GE] glGetString unavailable; driver/context broken\n");
        terminateWindow();
        exit(1);
    }

    // Verify OpenGL 3.3+ is available for modern features
    if (!GLAD_GL_VERSION_3_3) {
        printf("[GE] OpenGL 3.3+ required but not available\n");
        printf("[GE] This engine uses VAOs, modern shaders, and other 3.3+ features\n");
        terminateWindow();
        exit(1);
    }

    const GLubyte* version = glGetString(GL_VERSION);
    const GLubyte* vendor = glGetString(GL_VENDOR);
    const GLubyte* renderer = glGetString(GL_RENDERER);
    printf("OpenGL Version      : %s\n", version ? (char*)version : "Unknown");
    printf("OpenGL Vendor       : %s\n", vendor ? (char*)vendor : "Unknown");
    printf("OpenGL Renderer     : %s\n", renderer ? (char*)renderer : "Unknown");

    glEnable(GL_DEPTH_TEST);

    // Callbacks
    glfwSetKeyCallback(window.self, _keysCallback);
    glfwSetFramebufferSizeCallback(window.self, framebufferSizeCallback);
    glViewport(0, 0, currentWindowWidth, currentWindowHeight);

    // Init game objects
    initCamera(&camera, 45.0f);
    initGround(&ground);
    cube.initGL();
    initDayNightCycle(&dayNightCycle);
    initParticleSystem(&particleSystem);
    initPowerUpSystem(&powerUpSystem); // Initialize OpenGL resources for cube

    // Init InputManager
    initInputManager(window.self);

    // Load shaders
    shaderProgram = createShaderProgram("res/shaders/shaders.vertx", "res/shaders/shaders.frag");
    if (!shaderProgram) {
        printf("[GE] Failed to load shaders\n");
        terminateWindow();
        exit(1);
    }
}

void loop() {

    float lastFrame = glfwGetTime();
    lastFPSUpdate = lastFrame;

    while (!glfwWindowShouldClose(window.self)) {
        float currentFrame = glfwGetTime();
        float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        if (deltaTime > 0.016f) deltaTime = 0.016f; // cap a ~60fps

        // FPS counter
        frameCount++;
        if (currentFrame - lastFPSUpdate >= 1.0f) {
            currentFPS = (int)(frameCount / (currentFrame - lastFPSUpdate));
            frameCount = 0;
            lastFPSUpdate = currentFrame;
            char title[256];
            snprintf(title, sizeof(title), "LVNX Engine - FPS %d", currentFPS);
            glfwSetWindowTitle(window.self, title);
        }

        // Input
        updateInputState(window.self);
        
        // Check for wireframe toggle (F4)
        static bool lastWireframeState = false;
        bool currentWireframeState = shouldToggleWireframe();
        if (currentWireframeState != lastWireframeState) {
            if (currentWireframeState) {
                glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
                printf("[GE] Wireframe mode activated\n");
            } else {
                glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
                printf("[GE] Wireframe mode deactivated\n");
            }
            lastWireframeState = currentWireframeState;
        }
        
        // Check for day/night toggle (F11)
        if (shouldToggleDayNight()) {
            toggleDayNight(&dayNightCycle);
        }

        // Update cube/player
        cube.update(deltaTime);

        // Update camera
        updateCamera(&camera, cube.getPosition(), deltaTime);
        
        // Update day/night cycle
        updateDayNightCycle(&dayNightCycle, deltaTime);
        
        // Update particle system
        updateParticleSystem(&particleSystem, deltaTime);
        
        // Update power-up system
        updatePowerUpSystem(&powerUpSystem, deltaTime, cube.getPosition());
        
        // Check power-up collision
        checkPowerUpCollision(&powerUpSystem, cube.getPosition(), 2.0f);

        // Dynamic background color based on day/night cycle
        if (dayNightCycle.isNight) {
            // Night: Deep dark blue
            glClearColor(0.05f, 0.05f, 0.15f, 1.0f);
        } else {
            // Day: Light sky blue
            glClearColor(0.5f, 0.7f, 0.9f, 1.0f);
        }

        // Clear screen
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Get matrices
        mat4* view = getViewMatrix(&camera);
        float currentAspectRatio = (float)currentWindowWidth / (float)currentWindowHeight;
        mat4* projection = getProjectionMatrix(&camera, currentAspectRatio);

        // Shader uniforms
        useShaderProgram(shaderProgram);
        
        // Upload view and projection matrices to shader - CRITICAL for camera following
        setShaderMat4(shaderProgram, "view", *view);
        setShaderMat4(shaderProgram, "projection", *projection);
        
        // Get dynamic colors from day/night cycle
        vec3 currentFogColor, currentSkyColor;
        getAtmosphereColors(&dayNightCycle, currentSkyColor, currentFogColor);
        float lightFactor = getAmbientLightFactor(&dayNightCycle);
        
        setShaderVec3(shaderProgram, "fogColor", currentFogColor);
        setShaderVec3(shaderProgram, "playerPos", cube.getPosition());
        setShaderFloat(shaderProgram, "playerGlowRadius", getPowerUpGlowRadius(&powerUpSystem));
        setShaderFloat(shaderProgram, "time", currentFrame);
        setShaderFloat(shaderProgram, "screenResolutionX", (float)currentWindowWidth);
        setShaderFloat(shaderProgram, "screenResolutionY", (float)currentWindowHeight);
        setShaderFloat(shaderProgram, "scanlineStrength", 0.3f);
        setShaderFloat(shaderProgram, "vignetteStrength", 0.4f);
        setShaderFloat(shaderProgram, "flickerStrength", dayNightCycle.isNight ? 0.15f : 0.1f);
        setShaderFloat(shaderProgram, "noiseStrength", dayNightCycle.isNight ? 0.08f : 0.05f);
        setShaderFloat(shaderProgram, "ambientFactor", lightFactor);

        // Render
        renderGround(&ground, shaderProgram, *view, *projection);
        
        // Set cube model matrix (translate to cube position)
        mat4 cubeModel;
        glm_mat4_identity(cubeModel);
        glm_translate(cubeModel, (vec3){cube.getPosition()[0], cube.getPosition()[1], cube.getPosition()[2]});
        setShaderMat4(shaderProgram, "model", cubeModel);
        
        cube.render();
        
        // Render particle system (after main geometry)
        renderParticleSystem(&particleSystem, *view, *projection);

        glfwSwapBuffers(window.self);
        glfwPollEvents();
    }

    // Cleanup
    cleanupGround(&ground);
    deleteShaderProgram(shaderProgram);
    cleanupInputManager();
    terminateWindow();
}

void terminateWindow() {
    if (window.self) {
        glfwDestroyWindow(window.self);
        window.self = nullptr;
    }
    glfwTerminate();
}
