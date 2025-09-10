#ifndef WINDOW_H
#define WINDOW_H

#include "glad/glad.h"
#include <GLFW/glfw3.h>

#ifdef __cplusplus
extern "C" {
#endif

struct Window {
    GLFWwindow* self;
    const char* title;
    int width;
    int height;

    float dt; // Delta Time
    float lastFrame; 
};

extern struct Window window;

void createWindow();
void terminateWindow();
void updateWindow();

#ifdef __cplusplus
}
#endif

#endif