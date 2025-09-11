#include "InputManager.h"
#include <cstdio>
#include <cstring>

// Global input state
struct InputState g_inputState;

void initInputManager(GLFWwindow* window) {
    // Initialize input state to all false
    memset(&g_inputState, 0, sizeof(g_inputState));
    
    // Set up GLFW callbacks for input
    glfwSetKeyCallback(window, keyCallback);
    printf("[InputManager] Initialized input system - WASD movement, SPACE jump, ESC exit\n");
}

void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    (void)scancode;
    (void)mods;
    
    if (action == GLFW_PRESS || action == GLFW_REPEAT) {
        switch (key) {
            case GLFW_KEY_W:
                g_inputState.moveForward = true;
                break;
            case GLFW_KEY_A:
                g_inputState.moveLeft = true;
                break;
            case GLFW_KEY_S:
                g_inputState.moveBackward = true;
                break;
            case GLFW_KEY_D:
                g_inputState.moveRight = true;
                break;
            case GLFW_KEY_SPACE:
                g_inputState.jump = true;
                break;
            case GLFW_KEY_ESCAPE:
                glfwSetWindowShouldClose(window, GLFW_TRUE);
                break;
        }
    } else if (action == GLFW_RELEASE) {
        switch (key) {
            case GLFW_KEY_W:
                g_inputState.moveForward = false;
                break;
            case GLFW_KEY_A:
                g_inputState.moveLeft = false;
                break;
            case GLFW_KEY_S:
                g_inputState.moveBackward = false;
                break;
            case GLFW_KEY_D:
                g_inputState.moveRight = false;
                break;
            case GLFW_KEY_SPACE:
                g_inputState.jump = false;
                break;
        }
    }
}

void updateInputState(GLFWwindow* window) {
    // Poll for events
    glfwPollEvents();
    
    // Direct key polling for continuous movement
    g_inputState.moveForward = (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS);
    g_inputState.moveLeft = (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS);
    g_inputState.moveBackward = (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS);
    g_inputState.moveRight = (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS);
    g_inputState.jump = (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS);
}

bool isKeyPressed(InputKey key) {
    switch (key) {
        case INPUT_KEY_W:
            return g_inputState.moveForward;
        case INPUT_KEY_A:
            return g_inputState.moveLeft;
        case INPUT_KEY_S:
            return g_inputState.moveBackward;
        case INPUT_KEY_D:
            return g_inputState.moveRight;
        case INPUT_KEY_SPACE:
            return g_inputState.jump;
        default:
            return false;
    }
}

void getMovementVector(vec2 out) {
    out[0] = 0.0f;
    out[1] = 0.0f;
    
    // Calculate movement vector for isometric style (like Project Zomboid)
    if (g_inputState.moveForward) {
        out[1] -= 1.0f; // Move up in world space (forward)
    }
    if (g_inputState.moveBackward) {
        out[1] += 1.0f; // Move down in world space (backward)
    }
    if (g_inputState.moveLeft) {
        out[0] -= 1.0f; // Move left in world space
    }
    if (g_inputState.moveRight) {
        out[0] += 1.0f; // Move right in world space
    }
    
    // Normalize diagonal movement for consistent speed
    float length = sqrt(out[0] * out[0] + out[1] * out[1]);
    if (length > 0.0f) {
        out[0] /= length;
        out[1] /= length;
    }
}

bool shouldJump() {
    return g_inputState.jump;
}

void cleanupInputManager() {
    printf("[InputManager] Input system cleanup completed\n");
}