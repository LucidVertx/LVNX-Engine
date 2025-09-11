#include "SHA.h"
#include "glad/glad.h"
#include <GLFW/glfw3.h>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <string>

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

unsigned int createShaderProgram(const char* vertexPath, const char* fragmentPath) {
    // Read shader files
    std::string vertexCode = readFile(vertexPath);
    std::string fragmentCode = readFile(fragmentPath);
    
    if (vertexCode.empty() || fragmentCode.empty()) {
        return 0;
    }
    
    const char* vertexSource = vertexCode.c_str();
    const char* fragmentSource = fragmentCode.c_str();
    
    // Compile shaders
    unsigned int vertex = compileShader(vertexSource, GL_VERTEX_SHADER);
    unsigned int fragment = compileShader(fragmentSource, GL_FRAGMENT_SHADER);
    
    // Link program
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

void setShaderMat4(unsigned int program, const char* name, mat4 matrix) {
    glUseProgram(program);
    glUniformMatrix4fv(glGetUniformLocation(program, name), 1, GL_FALSE, &matrix[0][0]);
}

void setShaderVec3(unsigned int program, const char* name, vec3 vector) {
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

void deleteShaderProgram(unsigned int program) {
    glDeleteProgram(program);
}