#ifndef GROUND_H
#define GROUND_H

#include "../GE.h"
struct Cube;

struct Ground {
    vec3 position;
    vec3 scale;
    mat4 modelMatrix;
    unsigned int VAO, VBO, EBO;
    unsigned int textureID;

    Cube* playerCube;
};

void initGround(Ground* ground);
void renderGround(Ground* ground, unsigned int shaderProgram, mat4 view, mat4 projection);
void cleanupGround(Ground* ground);

#endif
