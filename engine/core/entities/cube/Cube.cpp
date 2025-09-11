#include <glad/glad.h>
#include "Cube.h"
#include <GLFW/glfw3.h>
#include <cglm/cglm.h>
#include <cmath>

// vértices de un cubo (posiciones + coords UV)
static float vertices[] = {
    -0.5f, -2.0f, -0.5f, 0.0f, 0.0f,
     0.5f, -2.0f, -0.5f, 1.0f, 0.0f,
     0.5f,  2.0f, -0.5f, 1.0f, 1.0f,
    -0.5f,  2.0f, -0.5f, 0.0f, 1.0f,

    -0.5f, -2.0f,  0.5f, 0.0f, 0.0f,
     0.5f, -2.0f,  0.5f, 1.0f, 0.0f,
     0.5f,  2.0f,  0.5f, 1.0f, 1.0f,
    -0.5f,  2.0f,  0.5f, 0.0f, 1.0f,
};

static unsigned int indices[] = {
    0, 1, 2, 2, 3, 0,
    4, 5, 6, 6, 7, 4,
    0, 4, 7, 7, 3, 0,
    1, 5, 6, 6, 2, 1,
    3, 2, 6, 6, 7, 3,
    0, 1, 5, 5, 4, 0
};

Cube::Cube() : position{0.0f, 0.0f, 0.0f}, VAO(0), VBO(0), EBO(0) {
    // Do NOT make OpenGL calls in constructor - called during static initialization
    // OpenGL calls moved to initGL() method
}

void Cube::initGL() {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5*sizeof(float), (void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

Cube::~Cube() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
}

void Cube::render() {
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void Cube::update(float deltaTime) {
    // velocidad de movimiento
    float speed = 5.0f;

    // vector de movimiento 2D
    vec2 moveVec;
    getMovementVector(moveVec);

    // mover en X y Z (horizontal)
    position[0] += moveVec[0] * speed * deltaTime; // X
    position[2] += moveVec[1] * speed * deltaTime; // Z

    // salto simple
    static bool isJumping = false;
    static float verticalSpeed = 0.0f;

    if (shouldJump() && !isJumping) {
        verticalSpeed = 5.0f; // impulso de salto
        isJumping = true;
    }

    // aplicar gravedad
    verticalSpeed -= 9.8f * deltaTime;
    position[1] += verticalSpeed * deltaTime;

    // suelo
    if (position[1] < 0.0f) {
        position[1] = 0.0f;
        verticalSpeed = 0.0f;
        isJumping = false;
    }
}
