#ifndef CUBE_H
#define CUBE_H

#include "../../GE.h" // vec3, etc.
struct Ground; // forward declaration

class Cube {
public:
    vec3 position;
    unsigned int VAO, VBO, EBO;

    Cube();
    ~Cube();

    void initCube();
    void cleanupCube();
    void render();
    void initOnGround(Ground* ground);

    vec3* getPosition() { return &position; }
};

#endif
