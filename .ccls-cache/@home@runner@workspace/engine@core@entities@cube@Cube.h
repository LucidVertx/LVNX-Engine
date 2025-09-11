#ifndef CUBE_H
#define CUBE_H

#include "../../GE.h" // vec3, etc.
#include "../../../input/InputManager.h" // tu InputManager
struct Ground; // forward declaration

class Cube {
public:
    vec3 position;
    unsigned int VAO, VBO, EBO;

    Cube();
    ~Cube();

    void render();
    void initOnGround(Ground* ground);

    void update(float deltaTime); // actualización de movimiento

    vec3* getPosition() { return &position; }
};

#endif
