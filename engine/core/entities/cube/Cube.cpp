#include "Cube.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

// vértices de un cubo (posiciones + coords UV)
static float vertices[] = {
    // posiciones        // UV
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
    0, 1, 2, 2, 3, 0, // cara trasera
    4, 5, 6, 6, 7, 4, // cara delantera
    0, 4, 7, 7, 3, 0, // izquierda
    1, 5, 6, 6, 2, 1, // derecha
    3, 2, 6, 6, 7, 3, // arriba
    0, 1, 5, 5, 4, 0  // abajo
};

Cube::Cube() : position{0.0f, 0.0f, 0.0f} {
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