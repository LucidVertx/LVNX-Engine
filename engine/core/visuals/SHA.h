#ifndef SHA_H
#define SHA_H

#include "glad/glad.h"
#include <GLFW/glfw3.h>
#include "cglm/cglm.h"

#ifdef __cplusplus
extern "C" {
#endif

// Shader functions
unsigned int createShaderProgram(const char* vertexPath, const char* fragmentPath);
void useShaderProgram(unsigned int program);
void setShaderMat4(unsigned int program, const char* name, mat4 matrix);
void setShaderVec3(unsigned int program, const char* name, vec3 vector);
void setShaderFloat(unsigned int program, const char* name, float value);
void setShaderInt(unsigned int program, const char* name, int value);
void deleteShaderProgram(unsigned int program);

#ifdef __cplusplus
}
#endif

#endif