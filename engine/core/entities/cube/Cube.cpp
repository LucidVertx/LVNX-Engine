#include "Cube.h"
#include "../../core/TextureLoader.h"
#include "../../core/visuals/SHA.h"
#include <cstdio>
#include <cmath>

void initCube(struct Cube* cube) {
    // Cube vertices with normals and texture coordinates
    float vertices[] = {
        // positions          // normals           // texture coords
        // Front face
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f, 1.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f, 0.0f,

        // Back face
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 0.0f,
         0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 1.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 0.0f,

        // Left face
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
        -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
        -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 1.0f,

        // Right face
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
         0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,

        // Bottom face
        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f,
         0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 1.0f,
         0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f,

        // Top face
        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 1.0f,
         0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 0.0f
    };
    
    // Generate buffers
    glGenVertexArrays(1, &cube->VAO);
    glGenBuffers(1, &cube->VBO);
    
    glBindVertexArray(cube->VAO);
    
    glBindBuffer(GL_ARRAY_BUFFER, cube->VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    
    // Position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // Normal attribute
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    // Texture coordinate attribute
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);
    
    glBindVertexArray(0);
    
    // Load cb.png texture
    cube->textureID = loadTexture("res/textures/cb.png");
    
    // Initialize player properties
    glm_vec3_copy((vec3){0.0f, 1.0f, 0.0f}, cube->position);
    glm_vec3_copy((vec3){0.0f, 0.0f, 0.0f}, cube->velocity);
    glm_vec3_copy((vec3){1.0f, 1.0f, 1.0f}, cube->size);
    
    cube->speed = 5.0f;
    cube->onGround = true;
    
    // Initialize input states
    cube->moveLeft = false;
    cube->moveRight = false;
    cube->moveUp = false;
    cube->moveDown = false;
    cube->jump = false;
    
    glm_mat4_identity(cube->modelMatrix);
    
    printf("[Cube] Initialized player cube with cb.png texture\n");
}

void handleCubeInput(struct Cube* cube, GLFWwindow* window) {
    // WASD movement
    cube->moveLeft = (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS);
    cube->moveRight = (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS);
    cube->moveUp = (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS);
    cube->moveDown = (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS);
    cube->jump = (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS);
}

void updateCube(struct Cube* cube, float deltaTime) {
    vec3 movement = {0.0f, 0.0f, 0.0f};
    
    // Calculate movement based on input (isometric-friendly)
    if (cube->moveLeft) {
        movement[0] -= 1.0f;
    }
    if (cube->moveRight) {
        movement[0] += 1.0f;
    }
    if (cube->moveUp) {
        movement[2] -= 1.0f; // Z-axis for forward/backward in isometric
    }
    if (cube->moveDown) {
        movement[2] += 1.0f;
    }
    
    // Normalize diagonal movement
    float length = sqrt(movement[0] * movement[0] + movement[2] * movement[2]);
    if (length > 0.0f) {
        movement[0] /= length;
        movement[2] /= length;
    }
    
    // Apply speed and delta time
    glm_vec3_scale(movement, cube->speed * deltaTime, movement);
    glm_vec3_add(cube->position, movement, cube->position);
    
    // Simple gravity/jumping
    if (cube->jump && cube->onGround) {
        cube->velocity[1] = 8.0f;
        cube->onGround = false;
    }
    
    // Apply gravity
    if (!cube->onGround) {
        cube->velocity[1] -= 20.0f * deltaTime; // gravity
        cube->position[1] += cube->velocity[1] * deltaTime;
        
        // Ground check (simple)
        if (cube->position[1] <= 1.0f) {
            cube->position[1] = 1.0f;
            cube->velocity[1] = 0.0f;
            cube->onGround = true;
        }
    }
}

void renderCube(struct Cube* cube, unsigned int shaderProgram, mat4 view, mat4 projection) {
    glUseProgram(shaderProgram);
    
    // Update model matrix
    glm_mat4_identity(cube->modelMatrix);
    glm_translate(cube->modelMatrix, cube->position);
    glm_scale(cube->modelMatrix, cube->size);
    
    // Set uniforms
    setShaderMat4(shaderProgram, "model", cube->modelMatrix);
    setShaderMat4(shaderProgram, "view", view);
    setShaderMat4(shaderProgram, "projection", projection);
    
    // Set player position for shader effects
    glUniform3fv(glGetUniformLocation(shaderProgram, "playerPos"), 1, cube->position);
    
    // Bind texture
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, cube->textureID);
    glUniform1i(glGetUniformLocation(shaderProgram, "textureSampler"), 0);
    
    // Render
    glBindVertexArray(cube->VAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glBindVertexArray(0);
}

void cleanupCube(struct Cube* cube) {
    glDeleteVertexArrays(1, &cube->VAO);
    glDeleteBuffers(1, &cube->VBO);
    deleteTexture(cube->textureID);
    printf("[Cube] Cleanup completed\n");
}

vec3* getCubePosition(struct Cube* cube) {
    return &cube->position;
}