#ifndef CUBE_H
#define CUBE_H

#include "../../GE.h" // vec3, etc.
#include "../../../input/InputManager.h" // tu InputManager
struct Ground; // forward declaration

class Cube {
public:
    float position[3];  // Posición del jugador [X, Y, Z]
    unsigned int VAO, VBO, EBO;

    Cube();
    ~Cube();
    
    void initGL(); // Initialize OpenGL resources - call after context is ready
    void render();
    void initOnGround(Ground* ground);

    void update(float deltaTime); // actualización de movimiento

    float* getPosition() { return position; }
};

#endif
