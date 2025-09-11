#ifndef PLAYER_H
#define PLAYER_H

#include "cglm/cglm.h"
#include <GLFW/glfw3.h>

#ifdef __cplusplus
extern "C" {
#endif

struct Player {
    vec3 position;
    vec3 velocity;
    vec3 size;
    float speed;
    bool onGround;
    
    // Input states
    bool moveLeft;
    bool moveRight;
    bool moveUp;
    bool moveDown;
    bool jump;
};

// Player functions
void initPlayer(struct Player* player);
void updatePlayer(struct Player* player, float deltaTime);
void handlePlayerInput(struct Player* player, GLFWwindow* window);
void movePlayer(struct Player* player, float deltaTime);
vec3* getPlayerPosition(struct Player* player);

#ifdef __cplusplus
}
#endif

#endif