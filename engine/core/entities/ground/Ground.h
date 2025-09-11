#ifndef GROUND_H
#define GROUND_H

#include "cglm/cglm.h"
#include "glad/glad.h"

#ifdef __cplusplus
extern "C" {
#endif

struct Ground {
    unsigned int VAO, VBO, EBO;
    unsigned int textureID;
    mat4 modelMatrix;
    vec3 position;
    vec3 scale;
};

// Ground functions
void initGround(struct Ground* ground);
void renderGround(struct Ground* ground, unsigned int shaderProgram, mat4 view, mat4 projection);
void cleanupGround(struct Ground* ground);

#ifdef __cplusplus
}
#endif

#endif