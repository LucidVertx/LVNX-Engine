#ifndef INPUT_MANAGER_H
#define INPUT_MANAGER_H

#include <GLFW/glfw3.h>
#include "cglm/cglm.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// Input keys enumeration
typedef enum {
    INPUT_KEY_W,
    INPUT_KEY_A,
    INPUT_KEY_S,
    INPUT_KEY_D,
    INPUT_KEY_SPACE
} InputKey;

// Input state structure
struct InputState {
    bool moveForward;   // W key
    bool moveLeft;      // A key
    bool moveBackward;  // S key
    bool moveRight;     // D key
    bool jump;          // SPACE key
};

// Global input state
extern struct InputState g_inputState;

// Input manager functions
void initInputManager(GLFWwindow* window);
void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
void updateInputState(GLFWwindow* window);
bool isKeyPressed(InputKey key);
vec2 getMovementVector(); // Returns normalized movement vector for isometric movement
bool shouldJump();
void cleanupInputManager();

#ifdef __cplusplus
}
#endif

#endif