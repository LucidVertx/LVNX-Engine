#include "Ground.h"
#include "../../core/TextureLoader.h"
#include "../../core/visuals/SHA.h"
#include <cstdio>

void initGround(struct Ground* ground) {
    // Ground vertices (large plane)
    float vertices[] = {
        // positions          // normals           // texture coords
        -50.0f, 0.0f, -50.0f,  0.0f, 1.0f, 0.0f,   0.0f,  0.0f,
         50.0f, 0.0f, -50.0f,  0.0f, 1.0f, 0.0f,  10.0f,  0.0f,
         50.0f, 0.0f,  50.0f,  0.0f, 1.0f, 0.0f,  10.0f, 10.0f,
        -50.0f, 0.0f,  50.0f,  0.0f, 1.0f, 0.0f,   0.0f, 10.0f
    };
    
    unsigned int indices[] = {
        0, 1, 2,
        2, 3, 0
    };
    
    // Generate buffers
    glGenVertexArrays(1, &ground->VAO);
    glGenBuffers(1, &ground->VBO);
    glGenBuffers(1, &ground->EBO);
    
    glBindVertexArray(ground->VAO);
    
    glBindBuffer(GL_ARRAY_BUFFER, ground->VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ground->EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
    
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
    
    // Load fl0.png texture
    ground->textureID = loadTexture("res/textures/fl0.png");
    
    // Initialize transform
    glm_vec3_copy((vec3){0.0f, 0.0f, 0.0f}, ground->position);
    glm_vec3_copy((vec3){1.0f, 1.0f, 1.0f}, ground->scale);
    glm_mat4_identity(ground->modelMatrix);
    
    printf("[Ground] Initialized with fl0.png texture\n");
}

void renderGround(struct Ground* ground, unsigned int shaderProgram, mat4 view, mat4 projection) {
    glUseProgram(shaderProgram);
    
    // Update model matrix
    glm_mat4_identity(ground->modelMatrix);
    glm_translate(ground->modelMatrix, ground->position);
    glm_scale(ground->modelMatrix, ground->scale);
    
    // Set uniforms
    setShaderMat4(shaderProgram, "model", ground->modelMatrix);
    setShaderMat4(shaderProgram, "view", view);
    setShaderMat4(shaderProgram, "projection", projection);
    
    // Bind texture
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, ground->textureID);
    glUniform1i(glGetUniformLocation(shaderProgram, "textureSampler"), 0);
    
    // Render
    glBindVertexArray(ground->VAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void cleanupGround(struct Ground* ground) {
    glDeleteVertexArrays(1, &ground->VAO);
    glDeleteBuffers(1, &ground->VBO);
    glDeleteBuffers(1, &ground->EBO);
    deleteTexture(ground->textureID);
    printf("[Ground] Cleanup completed\n");
}