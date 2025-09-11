// engine/GE.h
#ifndef GE_H
#define GE_H

#include "glad/glad.h"
#include <GLFW/glfw3.h>
#include "cglm/cglm.h"
#include "entities/cube/Cube.h"
#include "statics/Ground.h"
#include "entities/camera/Camera.h"
#include "visuals/SHA.h"

// ----------------------
// Window wrapper
// ----------------------
struct Window {
    GLFWwindow* self;
};

// Extern para acceso global (definido en GraphicsEngine.cpp)
extern struct Window window;

// ----------------------
// Funciones del motor
// ----------------------

void init();
void loop();
void terminateWindow();

#endif // GE_H
