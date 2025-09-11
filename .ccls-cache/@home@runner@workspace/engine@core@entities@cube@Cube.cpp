#include <glad/glad.h>
#include "Cube.h"
#include <GLFW/glfw3.h>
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

Cube::Cube() : VAO(0), VBO(0), EBO(0) {
    // Inicializar posición del jugador
    position[0] = 0.0f;  // X
    position[1] = 0.0f;  // Y
    position[2] = 0.0f;  // Z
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

    // Position attribute (location 0)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    // Texture coordinates attribute (location 2 to match shader)
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 5*sizeof(float), (void*)(3*sizeof(float)));
    glEnableVertexAttribArray(2);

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
    // Parámetros de movimiento mejorados
    const float WALK_SPEED = 6.0f;
    // const float RUN_SPEED = 10.0f;  // Reservado para futura funcionalidad
    const float JUMP_FORCE = 12.0f;
    const float GRAVITY = 25.0f;
    const float GROUND_LEVEL = 0.0f;
    const float AIR_CONTROL = 0.3f;  // Control en el aire reducido
    
    // Variables estáticas para física
    static bool isGrounded = true;
    static float verticalVelocity = 0.0f;
    static bool wasJumpPressed = false;
    
    // Vector de movimiento horizontal relativo a la cámara (45° isométrico)
    float moveVec[2];
    getMovementVector(moveVec, 45.0f);  // Ángulo isométrico estándar
    
    // Velocidad actual (podría ser corriendo en el futuro)
    float currentSpeed = WALK_SPEED;
    
    // Control de movimiento horizontal
    float speedMultiplier = isGrounded ? 1.0f : AIR_CONTROL;
    position[0] += moveVec[0] * currentSpeed * speedMultiplier * deltaTime; // X
    position[2] += moveVec[1] * currentSpeed * speedMultiplier * deltaTime; // Z
    
    // Sistema de salto mejorado con buffer
    bool jumpPressed = shouldJump();
    bool jumpJustPressed = jumpPressed && !wasJumpPressed;
    wasJumpPressed = jumpPressed;
    
    // Salto solo si está en el suelo
    if (jumpJustPressed && isGrounded) {
        verticalVelocity = JUMP_FORCE;
        isGrounded = false;
    }
    
    // Aplicar gravedad
    verticalVelocity -= GRAVITY * deltaTime;
    position[1] += verticalVelocity * deltaTime;
    
    // Control de suelo con coyote time
    if (position[1] <= GROUND_LEVEL) {
        position[1] = GROUND_LEVEL;
        if (verticalVelocity < 0.0f) {
            verticalVelocity = 0.0f;
            isGrounded = true;
        }
    } else {
        // En el aire
        if (position[1] > GROUND_LEVEL + 0.1f) {
            isGrounded = false;
        }
    }
}
