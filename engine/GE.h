// engine/GE.h
#ifndef GE_H
#define GE_H

#include "glad/glad.h"
#include <GLFW/glfw3.h>

#ifdef __cplusplus
extern "C" {
#endif

struct Window {
    GLFWwindow* self;
    const char* title;

};

extern struct Window window;

// Inicialización y loop
void init();
void loop();
void terminateWindow();

// Llamadas utilitarias
void updateWindow();

#ifdef __cplusplus
}
#endif

#endif
