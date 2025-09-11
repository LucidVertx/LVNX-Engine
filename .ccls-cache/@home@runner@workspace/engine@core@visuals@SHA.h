#ifndef SHA_H
#define SHA_H

#include "glad/glad.h"
#include <GLFW/glfw3.h>
#include "cglm/cglm.h"

#ifdef __cplusplus
extern "C" {
#endif

// Advanced Shader System for LVNX Engine
// Supports: CRT effects, lighting orbs, player halo, fog, scanlines, 
// skeletal animation, retro-toning, flicker effects, noise/grain

// Core shader functions
unsigned int createShaderProgram(const char* vertexPath, const char* fragmentPath);
void useShaderProgram(unsigned int program);
void deleteShaderProgram(unsigned int program);

// Basic uniform setters
void setShaderMat4(unsigned int program, const char* name, mat4 matrix);
void setShaderVec3(unsigned int program, const char* name, float* vector);
void setShaderFloat(unsigned int program, const char* name, float value);
void setShaderInt(unsigned int program, const char* name, int value);
void setShaderMat4Array(unsigned int program, const char* name, mat4* matrices, int count);

// Advanced lighting system uniforms
void setShaderLightingOrbs(unsigned int program, vec3 orb1Pos, vec3 orb1Color, float orb1Radius,
                          vec3 orb2Pos, vec3 orb2Color, float orb2Radius);
void setShaderPlayerHalo(unsigned int program, vec3 playerPos, float playerGlowRadius);
void setShaderFogColor(unsigned int program, vec3 fogColor);

// CRT and retro effects uniforms
void setShaderCRTEffects(unsigned int program, float screenResX, float screenResY, 
                        float scanlineStrength, float vignetteStrength);
void setShaderRetroEffects(unsigned int program, float time, float flickerStrength, 
                          float noiseStrength);

// Skeletal animation support (for future use)
void setShaderBoneMatrices(unsigned int program, mat4* bones, int boneCount);

// Advanced shader setup for LVNX Engine
void initAdvancedShaderEffects(unsigned int program, vec3 playerPos, float time);

#ifdef __cplusplus
}
#endif

#endif