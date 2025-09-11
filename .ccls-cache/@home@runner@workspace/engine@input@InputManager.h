#ifndef INPUT_MANAGER_H
#define INPUT_MANAGER_H

#include <GLFW/glfw3.h>
#include <cglm/cglm.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// Input keys
typedef enum {
    INPUT_KEY_W,
    INPUT_KEY_A,
    INPUT_KEY_S,
    INPUT_KEY_D,
    INPUT_KEY_SPACE
} InputKey;

// Estado de entradas
struct InputState {
    bool moveForward;   
    bool moveLeft;      
    bool moveBackward;  
    bool moveRight;     
    bool jump;
    bool sprint;        // SHIFT key for running
    bool respawn;       // R key for respawn
    bool topDownMode;   // M key for top-down camera mode
    bool toggleDayNight; // F11 key for day/night toggle
    bool wireframeMode;  // F4 key for wireframe mode toggle
};

// Estado global
extern struct InputState g_inputState;

// Funciones
void initInputManager(GLFWwindow* window);
void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
void updateInputState(GLFWwindow* window);
bool isKeyPressed(InputKey key);
void getMovementVector(float out[2], float cameraAngleDeg);
bool shouldJump();
bool shouldSprint();
bool shouldRespawn();
bool shouldToggleTopDown();
bool shouldToggleDayNight(); // F11 para alternar día/noche
bool shouldToggleWireframe(); // F4 para alternar modo wireframe
void cleanupInputManager();

#ifdef __cplusplus
}
#endif

#endif
