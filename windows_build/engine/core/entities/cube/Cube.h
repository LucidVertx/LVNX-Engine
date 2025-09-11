#ifndef CUBE_H
#define CUBE_H

#include "cglm/cglm.h"
#include "glad/glad.h"
#include <GLFW/glfw3.h>

#ifdef __cplusplus
extern "C" {
#endif

struct Cube {
    unsigned int VAO, VBO;
    unsigned int textureID;
    mat4 modelMatrix;
    
    // Transform
    vec3 position;
    vec3 velocity;
    vec3 size;
    float speed;
    bool onGround;
    
    // Input states
    bool moveLeft;
    bool moveRight;
    bool moveUp;
    bool moveDown;
    bool jump;
};

// Cube functions
void initCube(struct Cube* cube);
void updateCube(struct Cube* cube, float deltaTime);
void renderCube(struct Cube* cube, unsigned int shaderProgram, mat4 view, mat4 projection);
void handleCubeInput(struct Cube* cube, GLFWwindow* window);
void cleanupCube(struct Cube* cube);
vec3* getCubePosition(struct Cube* cube);

#ifdef __cplusplus
}
#endif

#endif