#include "InputManager.h"
#include <cstdio>
#include <cstring>
#include <cmath>

// Global input state
struct InputState g_inputState;

void initInputManager(GLFWwindow* window) {
    // Inicializar estado de input limpio
    memset(&g_inputState, 0, sizeof(g_inputState));
    
    // Configurar callbacks de entrada
    glfwSetKeyCallback(window, keyCallback);
    
    // Habilitar input repetitivo para movimiento suave
    glfwSetInputMode(window, GLFW_STICKY_KEYS, GLFW_TRUE);
    
    printf("[InputManager] Sistema de input inicializado:\n");
    printf("  - WASD: Movimiento del jugador\n");
    printf("  - SPACE: Salto\n");
    printf("  - SHIFT: Correr\n");
    printf("  - R: Respawn\n");
    printf("  - M: Modo top-down\n");
    printf("  - ESC: Salir\n");
    printf("  - F4: Alternar modo wireframe\n");
    printf("  - F11: Alternar día/noche\n");
}

void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    (void)scancode;  // Suprimir warning de parámetro no usado
    (void)mods;
    
    // Manejar teclas de acción única (press solamente)
    if (action == GLFW_PRESS) {
        switch (key) {
            case GLFW_KEY_ESCAPE:
                printf("[InputManager] Saliendo del juego...\n");
                glfwSetWindowShouldClose(window, GLFW_TRUE);
                break;
            case GLFW_KEY_F4:
                // Alternar wireframe
                g_inputState.wireframeMode = !g_inputState.wireframeMode;
                printf("[InputManager] Wireframe mode: %s\n", g_inputState.wireframeMode ? "ON" : "OFF");
                break;
            case GLFW_KEY_F7:
                // Alternar día/noche
                g_inputState.toggleDayNight = true;
                printf("[InputManager] Alternando día/noche\n");
                break;
        }
    }
    
    // Manejar teclas de movimiento (press/release)
    if (action == GLFW_PRESS || action == GLFW_REPEAT) {
        switch (key) {
            case GLFW_KEY_W: g_inputState.moveForward = true; break;
            case GLFW_KEY_A: g_inputState.moveLeft = true; break;
            case GLFW_KEY_S: g_inputState.moveBackward = true; break;
            case GLFW_KEY_D: g_inputState.moveRight = true; break;
            case GLFW_KEY_SPACE: g_inputState.jump = true; break;
            case GLFW_KEY_LEFT_SHIFT: 
            case GLFW_KEY_RIGHT_SHIFT: g_inputState.sprint = true; break;
        }
    } else if (action == GLFW_RELEASE) {
        switch (key) {
            case GLFW_KEY_W: g_inputState.moveForward = false; break;
            case GLFW_KEY_A: g_inputState.moveLeft = false; break;
            case GLFW_KEY_S: g_inputState.moveBackward = false; break;
            case GLFW_KEY_D: g_inputState.moveRight = false; break;
            case GLFW_KEY_SPACE: g_inputState.jump = false; break;
            case GLFW_KEY_LEFT_SHIFT: 
            case GLFW_KEY_RIGHT_SHIFT: g_inputState.sprint = false; break;
        }
    }
    
    // Manejar teclas de acción única (solo press)
    if (action == GLFW_PRESS) {
        switch (key) {
            case GLFW_KEY_R: g_inputState.respawn = true; break;
            case GLFW_KEY_M: g_inputState.topDownMode = !g_inputState.topDownMode; break;
        }
    }
}

void updateInputState(GLFWwindow* window) {
    glfwPollEvents();

    // Lectura directa (útil para movimiento continuo)
    g_inputState.moveForward  = (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS);
    g_inputState.moveLeft     = (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS);
    g_inputState.moveBackward = (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS);
    g_inputState.moveRight    = (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS);
    g_inputState.jump         = (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS);
    g_inputState.sprint       = (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS || 
                                glfwGetKey(window, GLFW_KEY_RIGHT_SHIFT) == GLFW_PRESS);
    
    // Respawn se resetea después de ser procesado
}

bool isKeyPressed(InputKey key) {
    switch (key) {
        case INPUT_KEY_W: return g_inputState.moveForward;
        case INPUT_KEY_A: return g_inputState.moveLeft;
        case INPUT_KEY_S: return g_inputState.moveBackward;
        case INPUT_KEY_D: return g_inputState.moveRight;
        case INPUT_KEY_SPACE: return g_inputState.jump;
        default: return false;
    }
}

void getMovementVector(float out[2], float cameraAngleDeg) {
    // Movimiento relativo a la cámara isométrica
    float forward = 0.0f, right = 0.0f;
    
    if (g_inputState.moveForward)  forward += 1.0f;  // W = hacia adelante
    if (g_inputState.moveBackward) forward -= 1.0f;  // S = hacia atrás  
    if (g_inputState.moveRight)    right += 1.0f;    // D = derecha
    if (g_inputState.moveLeft)     right -= 1.0f;    // A = izquierda
    
    // Convertir ángulo a radianes y rotar según perspectiva de cámara
    float rad = cameraAngleDeg * (3.14159265f / 180.0f);
    
    // Aplicar rotación para movimiento relativo a la cámara isométrica
    out[0] = forward * (-cosf(rad)) + right * (sinf(rad));   // X
    out[1] = forward * (-sinf(rad)) + right * (-cosf(rad));  // Z
    
    // Normalizar para movimiento diagonal consistente
    float length = sqrt(out[0] * out[0] + out[1] * out[1]);
    if (length > 0.001f) {  // Evitar división por cero
        out[0] /= length;
        out[1] /= length;
    }
}

bool shouldJump() {
    return g_inputState.jump;
}

bool shouldSprint() {
    return g_inputState.sprint;
}

bool shouldRespawn() {
    if (g_inputState.respawn) {
        g_inputState.respawn = false; // Reset after reading
        return true;
    }
    return false;
}

bool shouldToggleTopDown() {
    return g_inputState.topDownMode;
}

bool shouldToggleDayNight() {
    if (g_inputState.toggleDayNight) {
        g_inputState.toggleDayNight = false; // Reset after reading
        return true;
    }
    return false;
}

bool shouldToggleWireframe() {
    return g_inputState.wireframeMode;
}

void cleanupInputManager() {
    printf("[InputManager] Input system cleanup completed\n");
}
