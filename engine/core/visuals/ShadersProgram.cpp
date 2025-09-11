// engine/visuals/SHA.cpp
#include "SHA.h"
#include "glad/glad.h"
#include <GLFW/glfw3.h>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <string>

// -------------------------------------------------
// Helper para leer archivo shader
// -------------------------------------------------
static std::string readFile(const char* filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        printf("[Shader] Error: Could not open file: %s\n", filePath);
        return "";
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();
    return buffer.str();
}

// -------------------------------------------------
// Compilar shader (vertex o fragment)
// -------------------------------------------------
static unsigned int compileShader(const char* source, GLenum type) {
    unsigned int shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    int success;
    char infoLog[1024];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(shader, 1024, nullptr, infoLog);
        printf("[Shader] Compilation error (%s): %s\n", 
               (type == GL_VERTEX_SHADER) ? "VERTEX" : "FRAGMENT", infoLog);
    }

    return shader;
}

// -------------------------------------------------
// Crear programa de shaders
// -------------------------------------------------
unsigned int createShaderProgram(const char* vertexPath, const char* fragmentPath) {
    std::string vertexCode = readFile(vertexPath);
    std::string fragmentCode = readFile(fragmentPath);

    if (vertexCode.empty() || fragmentCode.empty()) {
        return 0;
    }

    const char* vertexSource = vertexCode.c_str();
    const char* fragmentSource = fragmentCode.c_str();

    unsigned int vertex = compileShader(vertexSource, GL_VERTEX_SHADER);
    unsigned int fragment = compileShader(fragmentSource, GL_FRAGMENT_SHADER);

    unsigned int program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    glLinkProgram(program);

    int success;
    char infoLog[1024];
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(program, 1024, nullptr, infoLog);
        printf("[Shader] Linking error: %s\n", infoLog);
    }

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    printf("[Shader] Created shader program from %s and %s\n", vertexPath, fragmentPath);
    return program;
}

void useShaderProgram(unsigned int program) {
    glUseProgram(program);
}

// -------------------------------------------------
// Uniform setters
// -------------------------------------------------
void setShaderMat4(unsigned int program, const char* name, mat4 matrix) {
    glUseProgram(program);
    glUniformMatrix4fv(glGetUniformLocation(program, name), 1, GL_FALSE, &matrix[0][0]);
}

void setShaderVec3(unsigned int program, const char* name, float* vector) {
    glUseProgram(program);
    glUniform3fv(glGetUniformLocation(program, name), 1, vector);
}

void setShaderFloat(unsigned int program, const char* name, float value) {
    glUseProgram(program);
    glUniform1f(glGetUniformLocation(program, name), value);
}

void setShaderInt(unsigned int program, const char* name, int value) {
    glUseProgram(program);
    glUniform1i(glGetUniformLocation(program, name), value);
}

void setShaderMat4Array(unsigned int program, const char* name, mat4* matrices, int count) {
    glUseProgram(program);
    glUniformMatrix4fv(glGetUniformLocation(program, name), count, GL_FALSE, &matrices[0][0][0]);
}

// -------------------------------------------------
// Advanced lighting system
// -------------------------------------------------
void setShaderLightingOrbs(unsigned int program, vec3 orb1Pos, vec3 orb1Color, float orb1Radius,
                          vec3 orb2Pos, vec3 orb2Color, float orb2Radius) {
    glUseProgram(program);
    glUniform3fv(glGetUniformLocation(program, "orb1Pos"), 1, orb1Pos);
    glUniform3fv(glGetUniformLocation(program, "orb1Color"), 1, orb1Color);
    glUniform1f(glGetUniformLocation(program, "orb1Radius"), orb1Radius);

    glUniform3fv(glGetUniformLocation(program, "orb2Pos"), 1, orb2Pos);
    glUniform3fv(glGetUniformLocation(program, "orb2Color"), 1, orb2Color);
    glUniform1f(glGetUniformLocation(program, "orb2Radius"), orb2Radius);
}

void setShaderPlayerHalo(unsigned int program, vec3 playerPos, float playerGlowRadius) {
    glUseProgram(program);
    glUniform3fv(glGetUniformLocation(program, "playerPos"), 1, playerPos);
    glUniform1f(glGetUniformLocation(program, "playerGlowRadius"), playerGlowRadius);
}

void setShaderFogColor(unsigned int program, vec3 fogColor) {
    glUseProgram(program);
    glUniform3fv(glGetUniformLocation(program, "fogColor"), 1, fogColor);
}

// -------------------------------------------------
// CRT & Retro effects
// -------------------------------------------------
void setShaderCRTEffects(unsigned int program, float screenResX, float screenResY, 
                        float scanlineStrength, float vignetteStrength) {
    glUseProgram(program);
    glUniform1f(glGetUniformLocation(program, "screenResolutionX"), screenResX);
    glUniform1f(glGetUniformLocation(program, "screenResolutionY"), screenResY);
    glUniform1f(glGetUniformLocation(program, "scanlineStrength"), scanlineStrength);
    glUniform1f(glGetUniformLocation(program, "vignetteStrength"), vignetteStrength);
}

void setShaderRetroEffects(unsigned int program, float time, float flickerStrength, 
                          float noiseStrength) {
    glUseProgram(program);
    glUniform1f(glGetUniformLocation(program, "time"), time);
    glUniform1f(glGetUniformLocation(program, "flickerStrength"), flickerStrength);
    glUniform1f(glGetUniformLocation(program, "noiseStrength"), noiseStrength);
}

// -------------------------------------------------
// Skeletal animation (placeholder para futuro uso)
// -------------------------------------------------
void setShaderBoneMatrices(unsigned int program, mat4* bones, int boneCount) {
    glUseProgram(program);
    glUniformMatrix4fv(glGetUniformLocation(program, "bones"), boneCount, GL_FALSE, &bones[0][0][0]);
}

// -------------------------------------------------
// Init avanzado de efectos gráficos
// -------------------------------------------------
void initAdvancedShaderEffects(unsigned int program, vec3 playerPos, float time) {
    glUseProgram(program);

    // Default orbs
    vec3 orb1Pos = {0.5f, 1.0f, 0.0f};
    vec3 orb1Color = {1.0f, 0.95f, 0.8f};
    float orb1Radius = 90.0f;

    vec3 orb2Pos = {250.0f, 2.0f, 0.0f};
    vec3 orb2Color = {0.8f, 0.9f, 1.0f};
    float orb2Radius = 75.0f;

    setShaderLightingOrbs(program, orb1Pos, orb1Color, orb1Radius, orb2Pos, orb2Color, orb2Radius);

    vec3 fogColor = {0.1f, 0.1f, 0.15f};
    setShaderFogColor(program, fogColor);

    setShaderPlayerHalo(program, playerPos, 10.0f);
    setShaderCRTEffects(program, 1920.0f, 1080.0f, 0.3f, 0.4f);
    setShaderRetroEffects(program, time, 0.2f, 0.1f);

    printf("[Shader] Advanced shader effects initialized\n");
}

// -------------------------------------------------
// Liberar programa
// -------------------------------------------------
void deleteShaderProgram(unsigned int program) {
    glDeleteProgram(program);
}
